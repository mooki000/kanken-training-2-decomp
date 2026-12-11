"""v23 (proposed gates v1.25): R1-C, U2 and the v23 refinements of T3.

Authored A32 words and synthetic ELF objects exercise every rule without armcc or any game byte; the T3 fixture is
`tests.test_linker_v22.twig`, linked with the v23 model. `CompiledAnnotationFormsTest` compiles made-up classes with the
frozen profiles to pin the table annotation forms the compilers emit; it reads no original byte.
"""
from __future__ import annotations

import io
import json
import struct
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import patch

from elftools.elf.elffile import ELFFile
from tests import test_inplace as base
from tests import test_linker_v22 as v22
from tests.elf_fixture import serialize_object
from tests.test_linker_v21 import decode, parsed
import accept
import build
import inplace
import toolchain
import vfe

MODEL = 'armlink5-inline-branchnop-v23'
PREVIOUS = 'armlink5-inline-branchnop-v22'
ROOT = Path(__file__).resolve().parents[1]
RULES = ('vtable_chain_annotations', 'receiver_copies', 'alias_destructor_cells', 'typed_call_records',
         'record_only_type_references', 'conditional_arguments', 'unreferenced_functions')
R0, R1 = inplace.cs_arm.ARM_REG_R0, inplace.cs_arm.ARM_REG_R1
CC = {name: getattr(inplace.cs_arm, 'ARM_CC_' + name.upper()) for name in ('al', 'eq', 'ls', 'hi', 'vs')}
word, RET, TBL, FN, B_RELOC, BL_RELOC = v22.word, v22.RET, v22.TBL, v22.FN, v22.B_RELOC, v22.BL_RELOC
STR = 0xe5801000  # str r1, [r0]
LDR = 0xe59f1004  # ldr r1, [pc, #4]


class V23PolicyTest(unittest.TestCase):
    def test_v23_is_v22_plus_exactly_the_seven_rules(self):
        self.assertEqual(vars(inplace.linker_model(MODEL)),
                         vars(inplace.linker_model(PREVIOUS)) | {'name': MODEL} | dict.fromkeys(RULES, True))
        for name, policy in inplace.LINKER_MODELS.items():
            if name != MODEL:
                self.assertFalse(any(getattr(policy, rule) for rule in RULES), name)
        self.assertNotEqual(inplace.DEFAULT_LINKER_MODEL, MODEL)


# -- R1-C: an argument defined under the call's own condition ------------------------------------------------------

CMP, MOV_R1, ADDLS, ADDHI, ADDSLS = 0xe3520003, 0xe1a01005, 0x92840098, 0x82840098, 0x92940098
STRLS, STRVS, ADDVS, MOVS, TST = 0x95801000, 0x65801000, 0x62840098, 0xe1b05001, 0xe3120001
NOP = 0xe1a02002  # mov r2, r2


def walk(words, site, condition='ls', model=MODEL, arguments=(R0, R1)):
    policy = inplace.linker_model(model)
    return inplace.arm_call_abi_context(
        decode(words), base.BASE + site, set(arguments), CC[condition], None, None, {},
        bounded_switches=policy.bounded_switches, indirect_tail_calls=policy.indirect_tail_calls,
        switch_index_extensions=policy.switch_index_extensions, arithmetic_nzcv=policy.arithmetic_nzcv,
        conditional_arguments=policy.conditional_arguments, call_condition=CC[condition])


class ConditionalArgumentWalkTest(unittest.TestCase):
    """`if (x <= 3) p->SetSustain(v)`: r0 is set by ADDLS right before the BLLS whose callee armlink inlined."""

    def test_a_definition_under_the_calls_condition_materialises_the_argument(self):
        words = [CMP, MOV_R1, ADDLS, STRLS, RET]
        self.assertEqual(walk(words, 12), 'consistent')
        for name, policy in inplace.LINKER_MODELS.items():
            if policy.removed_inline and name != MODEL:
                with self.subTest(name):
                    self.assertEqual(walk(words, 12, model=name), 'arguments_not_materialised')
        # A flag write between the two that the condition does not test changes nothing: VS reads V, MOVS writes N, Z.
        self.assertEqual(walk([CMP, MOV_R1, ADDVS, MOVS, STRVS, RET], 16, 'vs'), 'consistent')

    def test_the_condition_and_its_flags_must_be_the_same_at_the_definition_and_the_call(self):
        refused = 'arguments_not_materialised'
        for label, words, site, condition in (
                ('another condition', [CMP, MOV_R1, ADDHI, STRLS, RET], 12, 'ls'),
                ('a definition that itself sets the flags', [CMP, MOV_R1, ADDSLS, STRLS, RET], 12, 'ls'),
                ('a tested flag written between them', [CMP, MOV_R1, ADDLS, TST, STRLS, RET], 16, 'ls'),
                ('Z written between them for EQ', [CMP, MOV_R1, 0x02840098, MOVS, 0x05801000, RET], 16, 'eq'),
                ('an unconditional call', [CMP, MOV_R1, ADDLS, STR, RET], 12, 'al'),
                ('outside the four-word window', [CMP, ADDLS, NOP, NOP, NOP, MOV_R1, STRLS, RET], 24, 'ls'),
                # Taken, BEQ reaches the site past the definition: that path defines nothing.
                ('a path that skips the definition', [CMP, MOV_R1, 0x0a000000, ADDLS, STRLS, RET], 16, 'ls'),
        ):
            with self.subTest(label):
                self.assertEqual(walk(words, site, condition), refused)
        # `msr cpsr_f, r1` may write any flag; like every instruction outside the modelled classes, it refuses the
        # caller's CFG before any argument is looked at.
        self.assertEqual(walk([CMP, MOV_R1, ADDLS, 0xe128f001, STRLS, RET], 16), 'unresolved_control_flow')

    def test_the_definition_may_be_anywhere_in_the_window(self):
        self.assertEqual(walk([CMP, ADDLS, NOP, NOP, MOV_R1, STRLS, RET], 20), 'consistent')
        self.assertEqual(walk([CMP, MOV_R1, ADDLS, NOP, STRLS, RET], 16), 'consistent')
        # The window is straight-line as in v22: a definition on the far side of a branch is outside it.
        self.assertEqual(walk([CMP, MOV_R1, ADDLS, 0xea000000, NOP, STRLS, RET], 20), 'arguments_not_materialised')

    def test_after_the_site_nothing_changes(self):
        # The clobber walk is v22's: r1 is a caller-saved register the call may have changed.
        self.assertEqual(walk([CMP, MOV_R1, ADDLS, STRLS, 0xe1a00001, RET], 12), 'reads_arguments')
        self.assertEqual(walk([CMP, MOV_R1, ADDLS, STRLS, 0xe1a00001, RET], 12, model=PREVIOUS), 'arguments_not_materialised')


class ConditionalArgumentLinkTest(unittest.TestCase):
    """R1-C through the public linker: a BLLS to a removed `str r1, [r0]; bx lr` setter."""

    def link(self, tail, model, original_word=STRLS, call=0x9bfffffe):
        words = [*tail, original_word, RET]
        site = 4 * len(tail)
        original = struct.pack(f'<{len(words)}I', *words)
        candidate = bytearray(original)
        struct.pack_into('<I', candidate, site, call)
        body = word(STR, RET)
        caller = inplace.Symbol('func_00100000', 0, len(original), 'STT_FUNC', 'STB_GLOBAL', 1)
        setter = inplace.Symbol('setter', 0, len(body), 'STT_FUNC', 'STB_GLOBAL', 2)
        obj = inplace.ObjectFile.__new__(inplace.ObjectFile)
        obj.symbols = [caller, setter]
        obj.sections = {
            1: inplace.Section(1, 'i.caller', bytes(candidate), len(candidate), False, True, False,
                               [inplace.Reloc(site, inplace.R_ARM_CALL, setter)], [(0, '$a')], align=4),
            2: inplace.Section(2, 'i.setter', body, len(body), False, True, False, mapping=[(0, '$a')], align=4),
        }
        catalogue = {base.BASE: {'address': base.BASE, 'size': len(original), 'isa': 'arm',
                                 'code_ranges': [[base.BASE, base.BASE + len(original)]], 'pools': []}}
        memory = base.Memory()
        memory.write(base.BASE, original)
        linker = inplace.InPlaceLinker(memory, catalogue, inplace.Resolver(catalogue), (0x200000, 0x201000), model)
        linked = linker.link(parsed(obj))
        self.assertEqual(linked[1][1], original)
        return linker

    def test_only_v23_inlines_a_conditional_call_whose_argument_is_set_under_its_condition(self):
        linker = self.link([CMP, MOV_R1, ADDLS], MODEL)
        self.assertEqual([(row.rule, row.word) for row in linker.rewrites], [('inline_insn', STRLS)])
        for name, policy in inplace.LINKER_MODELS.items():
            if policy.removed_inline and name != MODEL:
                with self.subTest(name), self.assertRaisesRegex(inplace.LinkError, 'still referenced'):
                    self.link([CMP, MOV_R1, ADDLS], name)

    def test_v23_still_refuses_another_condition_or_a_flag_change(self):
        for label, tail in {'ADDHI before BLLS': [CMP, MOV_R1, ADDHI], 'TST between': [CMP, MOV_R1, ADDLS, TST]}.items():
            with self.subTest(label), self.assertRaisesRegex(inplace.LinkError, 'still referenced'):
                self.link(tail, MODEL)
        # An unconditional BL whose callee armlink copied: the conditional ADDLS is not its argument setup.
        with self.assertRaisesRegex(inplace.LinkError, 'still referenced'):
            self.link([CMP, MOV_R1, ADDLS], MODEL, original_word=STR, call=0xebfffffe)


# -- U2: an unbound function nothing that stays references, absent from the image -----------------------------------

HELPER = (0xe2800e12, 0xe2200055, 0xe0800001, RET)  # add r0, r0, #0x120; eor r0, r0, #0x55; add r0, r0, r1; bx lr
KEPT = (0xe3a00001, RET)  # mov r0, #1; bx lr
HELPER_AT = base.BASE + 0x100


def unit(*, helper=HELPER, kept=KEPT, kept_calls=False, helper_calls=False, pointer=False, local=False, roots=None,
         exidx=False, nonalloc=None, fde=None, group=False, image_helper=False, bind=None, second=False, tweak=None):
    """One direct object: `kept` (bound at FN, in the image) and the unbound `helper` that nothing needs."""
    sections, symbols, headers = {}, [], {}

    def section(name, data, executable=False, comdat=None, **fields):
        i = len(sections) + 1
        sections[i] = inplace.Section(i, name, data, len(data), False, executable, False, align=4, comdat=comdat, **fields)
        return sections[i]

    def symbol(name, size, kind, index, bind='STB_GLOBAL', value=0):
        symbols.append(inplace.Symbol(name, value, size, kind, bind, index))
        return symbols[-1]

    groups = []
    help_sec = section('i.helper', word(*helper), True, comdat='helper' if group else None)
    help_sec.mapping = [(0, '$a')]
    help_fn = symbol('helper', len(help_sec.data), 'STT_FUNC', help_sec.index, 'STB_LOCAL' if local else 'STB_GLOBAL')
    kept_sec = section('i.kept', word(*((BL_RELOC, RET) if kept_calls else kept)), True,
                       comdat='helper' if group == 'mixed' else None)
    kept_sec.mapping = [(0, '$a')]
    kept_fn = symbol('kept', len(kept_sec.data), 'STT_FUNC', kept_sec.index)
    if kept_calls:
        kept_sec.relocs.append(inplace.Reloc(0, inplace.R_ARM_CALL, help_fn))
    if helper_calls:  # the helper's last word becomes a tail call of the kept function
        help_sec.data = word(*helper[:-1], B_RELOC)
        help_sec.relocs.append(inplace.Reloc(4 * (len(helper) - 1), inplace.R_ARM_JUMP24, kept_fn))
    if second:  # another unbound function that only the helper calls
        other = section('i.other', word(0xe2400003, RET), True)
        other.mapping = [(0, '$a')]
        other_fn = symbol('other', 8, 'STT_FUNC', other.index)
        help_sec.data = word(BL_RELOC, *helper[1:])
        help_sec.relocs.append(inplace.Reloc(0, inplace.R_ARM_CALL, other_fn))
    if pointer:
        table = section('.constdata', word(0))
        table.relocs.append(inplace.Reloc(0, inplace.R_ARM_ABS32, help_fn))
        symbol('pointer_table', 4, 'STT_OBJECT', table.index)
    if exidx:  # a compact inline entry (personality routine 0) with its R_ARM_NONE dependency
        index = section('.ARM.exidx', word(0, 0x80b0b0b0), elf_type='SHT_ARM_EXIDX', link_order=True,
                        linked_section=help_sec.index)
        index.relocs.append(inplace.Reloc(0, inplace.R_ARM_PREL31, symbol(help_sec.name, 0, 'STT_SECTION', help_sec.index, 'STB_LOCAL')))
        index.relocs.append(inplace.Reloc(0, inplace.R_ARM_NONE, symbol('__aeabi_unwind_cpp_pr0', 0, 'STT_NOTYPE', 'SHN_UNDEF')))
    if nonalloc:
        note = section('.debug_info', word(0, 0, 0))
        headers[note.index] = {'flags': 0}
        note.relocs.append(inplace.Reloc(4, inplace.R_ARM_ABS32, help_fn if nonalloc == 'name' else
                                         symbol(help_sec.name, 0, 'STT_SECTION', help_sec.index, 'STB_LOCAL')))
    if fde is not None:  # a CIE, then one FDE whose initial location is the helper's entry and whose range is `fde`
        frame = section('.debug_frame', word(8, 0xffffffff, 0, 12, 0, 0, fde))
        headers[frame.index] = {'flags': 0}
        frame.relocs.append(inplace.Reloc(20, inplace.R_ARM_ABS32, symbol(help_sec.name, 0, 'STT_SECTION', help_sec.index, 'STB_LOCAL')))
    parts = SimpleNamespace(section=section, symbol=symbol, sections=sections, symbols=symbols, headers=headers,
                            helper=help_sec, helper_fn=help_fn, kept=kept_sec, kept_fn=kept_fn, groups=groups)
    if tweak:
        tweak(parts)
    raw = SimpleNamespace(sections=sections, symbols=symbols)
    if group:
        grp = section('.group.helper', b'')  # before serializing: the symbol table's index must not move after
        elf = ELFFile(io.BytesIO(serialize_object(raw, headers=headers)))
        names = {s.name: i for i, s in enumerate(elf.get_section_by_name('.symtab').iter_symbols())}
        data = word(1, help_sec.index, *(() if group is True else (kept_sec.index,)))
        headers[grp.index] = {'type': 17, 'flags': 0, 'entsize': 4, 'size': len(data), 'data': data,
                              'link': elf.get_section_index('.symtab'), 'info': names['helper']}
    payload = serialize_object(raw, headers=headers)
    obj = inplace.ObjectFile(Path('unit.o'), data=payload, input_kind='object', vfe_annotations=True)
    mem = base.Memory()
    mem.code, mem.bss = mem.mem, (0x200000, 0x201000)
    mem.layout = SimpleNamespace(text=SimpleNamespace(address=base.BASE, size=0x200, mapped_size=0x200),
                                 rodata=SimpleNamespace(address=TBL, size=0x100), file_offset=lambda a: a - base.BASE)
    mem.write(FN, word(*kept))
    if image_helper:
        mem.write(HELPER_AT, word(*helper))
    funcs = {FN: {'address': FN, 'kind': 'function', 'isa': 'arm', 'size': 4 * len(kept), 'code_ranges': [(FN, FN + 4 * len(kept))]}}
    resolver = inplace.Resolver(funcs, {'kept': {'address': FN}} | (bind or {}))
    linker = inplace.InPlaceLinker(mem, funcs, resolver, mem.bss, MODEL, retention_roots=roots or {})
    return SimpleNamespace(obj=obj, linker=linker, mem=mem, funcs=funcs, parts=parts)


class UnreferencedFunctionTest(unittest.TestCase):
    def accepts(self, **options):
        fx = unit(**options)
        linked = fx.linker.link(fx.obj)
        self.assertEqual([row['section'] for row in fx.linker.u2_members], sorted(
            ['i.helper', *(['i.other'] if options.get('second') else [])]))
        self.assertEqual(linked[fx.parts.kept.index][1], fx.mem.read(FN, 4 * len(KEPT)))
        return fx, fx.linker.u2_members

    def refuses(self, regex, **options):
        fx = unit(**options)
        with self.assertRaisesRegex(inplace.LinkError, regex):
            fx.linker.link(fx.obj)
        self.assertEqual(fx.linker.u2_members, [])

    def test_an_unreferenced_unbound_function_absent_from_the_image_is_dropped(self):
        fx, (action,) = self.accepts()
        self.assertEqual({k: action[k] for k in ('action', 'section', 'size', 'symbols')},
                         {'action': 'U2_unreferenced', 'section': 'i.helper', 'size': 16, 'symbols': ['helper']})
        self.assertEqual(action['absence'], {'text_address': base.BASE, 'text_size': 0x200, 'alignment': 4,
                                             'instruction_prefix': 16, 'fixed_words': 3, 'bound_tail_fields': 0,
                                             'possible_placements': 0})
        self.assertEqual([r.record()['rule'] for r in fx.linker.rewrites], ['U2_unreferenced'])
        for name, policy in inplace.LINKER_MODELS.items():
            if name != MODEL:
                fx = unit()
                fx.linker.model = policy
                with self.subTest(name), self.assertRaisesRegex(inplace.LinkError, 'unresolved symbol|no address binding'):
                    fx.linker.link(fx.obj)

    def test_the_forms_u2_accepts(self):
        self.accepts(local=True)  # a static function needs no binding either
        _, (action,) = self.accepts(exidx=True)  # its own unwind entry goes with it
        self.assertEqual([row['kind'] for row in action['unwind_sections']], ['exidx'])
        self.accepts(helper_calls=True)  # a dead function may reach a live one
        self.accepts(second=True)  # and another dead one: both go
        self.accepts(group=True)  # its own COMDAT group goes whole
        self.accepts(fde=16)  # its own debug frame entry may name it
        fx, _ = self.accepts()
        self.assertEqual(fx.linker.t3_members, [])

    def test_a_function_something_that_stays_reaches_keeps_its_ordinary_error(self):
        def ordered(p):  # an allocated section ordered after the helper (SHF_LINK_ORDER) keeps it
            p.section('.helper_order', word(0), link_order=True, linked_section=p.helper.index)

        def unwinds(p):  # the kept function's own unwind entry names the helper
            index = p.section('.ARM.exidx', word(0, 0x80b0b0b0), elf_type='SHT_ARM_EXIDX', link_order=True,
                              linked_section=p.kept.index)
            index.relocs.append(inplace.Reloc(0, inplace.R_ARM_PREL31, p.symbol(p.kept.name, 0, 'STT_SECTION', p.kept.index, 'STB_LOCAL')))
            index.relocs.append(inplace.Reloc(0, inplace.R_ARM_NONE, p.helper_fn))
        for label, options in {'called by the kept function': dict(kept_calls=True),
                               'its address in a data section': dict(pointer=True),
                               'a section ordered after it': dict(tweak=ordered),
                               'the unwind entry of the kept function': dict(tweak=unwinds)}.items():
            with self.subTest(label):
                fx = unit(**options)
                with self.assertRaises(inplace.LinkError) as caught:
                    fx.linker.link(fx.obj)
                self.assertRegex(str(caught.exception), "^(?!U2).*('helper'|no address binding|unresolved)")
                self.assertEqual(fx.linker.u2_members, [])

    def test_an_absence_proof_is_required(self):
        self.refuses('U2: i.helper has a possible retained placement', image_helper=True)
        # Calls are wildcards: a body that is only a tail call could be anywhere.
        self.refuses('U2: i.helper has a possible retained placement', helper=(B_RELOC,),
                     tweak=lambda p: p.helper.relocs.append(inplace.Reloc(0, inplace.R_ARM_JUMP24, p.kept_fn)))

    def test_every_other_condition_refuses(self):
        for label, regex, options in (
            ('a retention root', 'U2: rooted', dict(roots={'i.helper': 'KEEP'})),
            ('a COMDAT group with a member that stays', 'U2: incomplete affected COMDAT', dict(group='mixed')),
            ('a non-allocated relocation naming it', 'U2: a non-allocated relocation', dict(nonalloc='name')),
            ('a non-allocated relocation of its section', 'U2: a non-allocated relocation', dict(nonalloc='section')),
            ('a debug frame entry longer than the body', 'U2: a non-allocated relocation', dict(fde=20)),
            ('a second function at another offset', 'U2: not a sole function section',
             dict(tweak=lambda p: p.symbol('helper2', 4, 'STT_FUNC', p.helper.index, value=4))),
            ('a section not named for its entry', 'U2: not a sole function section',
             dict(tweak=lambda p: setattr(p.helper, 'name', 'i.renamed'))),
            ('a data object in the section', 'U2: unrecognized symbol',
             dict(tweak=lambda p: p.symbol('helper_data', 0, 'STT_OBJECT', p.helper.index))),
            ('a literal pool mapping that disagrees', 'U2: not a sole A32 function|mapping',
             dict(tweak=lambda p: setattr(p.helper, 'mapping', [(0, '$a'), (8, '$d')]))),
            ('Thumb code', 'U2: not a sole A32 function|mapping', dict(tweak=lambda p: setattr(p.helper, 'mapping', [(0, '$t')]))),
        ):
            with self.subTest(label):
                self.refuses(regex, **options)
        # A catalogued name is a claim that the function exists.
        fx = unit()
        fx.funcs[FN]['name'] = 'helper'
        with self.assertRaisesRegex(inplace.LinkError, 'U2: a name in the section is catalogued'):
            fx.linker.link(fx.obj)
        # So is a binding: a bound alias in the section is not one of the unbound functions U2 may take.
        fx = unit(bind={'helper_alias': {'address': HELPER_AT}},
                  tweak=lambda p: p.symbol('helper_alias', 0, 'STT_FUNC', p.helper.index))
        with self.assertRaisesRegex(inplace.LinkError, 'U2: unrecognized symbol|removed callee must have no original address'):
            fx.linker.link(fx.obj)

    def test_scope_is_one_direct_object_without_explicit_addresses(self):
        fx = unit()
        with self.assertRaisesRegex(inplace.LinkError, 'U2: requires a single attested direct object'):
            fx.linker.link(fx.obj, {'kept': FN})
        fx = unit()
        combined = inplace.ObjectFile.combine([fx.obj], ['unit.cpp'])
        with self.assertRaisesRegex(inplace.LinkError, 'unresolved symbol'):  # an aggregate never decides U2
            fx.linker.link(combined)

    def plan(self, **options):
        fx = unit(**options)
        objects, plans = build.prepare_unit_objects([fx.obj], [{'source': 'unit.cpp'}], fx.mem, fx.funcs,
                                                    fx.linker.resolver, inplace.linker_model(MODEL), 'none')
        self.assertEqual([a['section'] for a in plans[0]['u2_actions']], ['i.helper'])
        self.assertNotIn(fx.parts.helper.index, objects[0].sections)
        return fx, plans[0]

    def test_other_inputs_may_only_veto(self):
        def calls_external(p):
            p.helper.data = word(BL_RELOC, *HELPER[1:])
            p.helper.relocs.append(inplace.Reloc(0, inplace.R_ARM_CALL, p.symbol('callee', 0, 'STT_FUNC', 'SHN_UNDEF')))
        fx, plan = self.plan(exidx=True, tweak=calls_external)
        none = {'t3_actions': [], 't3_removed': set(), 'u2_actions': []}
        model = inplace.linker_model(MODEL)
        check = lambda foreign: build.check_t3_composition([fx.obj, foreign], [plan, none], model)
        quiet = v22.PortableT3Test.foreign
        check(quiet(None, ('unrelated', 'STB_GLOBAL', 1)))
        check(quiet(None, ('kept', 'STB_GLOBAL', 'SHN_UNDEF')))  # a reference to what stays
        check(quiet(None, ('helper', 'STB_LOCAL', 1)))  # another unit's own static of the same name
        check(quiet(None, ('callee', 'STB_GLOBAL', 1)))  # the absence proof never relied on what a removed body calls
        for label, foreign in {'a reference to it': quiet(None, ('helper', 'STB_GLOBAL', 'SHN_UNDEF')),
                               'a definition of it': quiet(None, ('helper', 'STB_WEAK', 1)),
                               'a supplied personality routine of its unwind entry': quiet(None, ('__aeabi_unwind_cpp_pr0', 'STB_GLOBAL', 1)),
                               'a linker directive': quiet(None, roots=('.drectve',))}.items():
            with self.subTest(label), self.assertRaisesRegex(build.BuildError, 'vetoes T3|prevents T3'):
                check(foreign)

    def test_two_builds_agree_on_every_u2_decision_but_the_physical_object(self):
        _, plan = self.plan(exidx=True)
        stable = dict(source='unit.cpp', source_sha256='1' * 64, headers_sha256={}, profile='game', flags=[],
                      compiler='armcc', functions=['kept'], t3_actions=[], t3_witness_comparisons=[])

        def receipt(edit=lambda a: None):
            actions = json.loads(json.dumps(plan['u2_actions']))
            edit(actions[0])
            return {'inputs': {'linker_model': MODEL}, 'units': [{**stable, 'u2_authorization_count': 1, 'u2_actions': actions}]}
        self.assertTrue(receipt()['units'][0]['u2_actions'][0]['unwind_sections'][0]['object'])

        def moved(a):  # the second build's directory
            a['object'] = '/elsewhere/unit.o'
            a['unwind_sections'][0]['object'] = '/elsewhere/unit.o'
        self.assertEqual(accept.t3_identity(receipt()), accept.t3_identity(receipt(moved)))
        for label, edit in {'another proof': lambda a: a['absence'].update(fixed_words=2),
                            'another unwind section': lambda a: a['unwind_sections'][0].update(section_index=99),
                            'another section': lambda a: a.update(section='i.other')}.items():
            with self.subTest(label):
                self.assertNotEqual(accept.t3_identity(receipt()), accept.t3_identity(receipt(edit)))

    def test_the_receipt_states_each_removal_and_its_proof(self):
        _, plan = self.plan()
        unit_row = {'source': 'unit.cpp', 'u2_authorization_count': 1, 'u2_actions': plan['u2_actions']}
        self.assertTrue(accept.u2_unit_valid(unit_row))
        self.assertTrue(accept.u2_unit_valid({'source': 'x.cpp', 'u2_authorization_count': 0, 'u2_actions': []}))
        action = plan['u2_actions'][0]
        for label, edit in {
            'a count that disagrees': lambda r, a: r.update(u2_authorization_count=2),
            'another action': lambda r, a: a.update(action='T3_vfe'),
            'another unit': lambda r, a: a.update(unit='other.cpp'),
            'an aggregate input': lambda r, a: a.update(input_kind='bundle'),
            'a section not named for a symbol': lambda r, a: a.update(section='i.other'),
            'a surviving placement': lambda r, a: a['absence'].update(possible_placements=1),
            'no invariant word': lambda r, a: a['absence'].update(fixed_words=0),
            'an exempted tail branch': lambda r, a: a['absence'].update(bound_tail_fields=1),
            'a proof shorter than the body': lambda r, a: a['absence'].update(instruction_prefix=a['size'] + 4),
            'a repeated section': lambda r, a: r.update(u2_actions=[a, a], u2_authorization_count=2),
        }.items():
            row = {**unit_row, 'u2_actions': [{**action, 'absence': dict(action['absence'])}]}
            edit(row, row['u2_actions'][0])
            with self.subTest(label):
                self.assertFalse(accept.u2_unit_valid(row))


# -- T3 under v23: every v22 condition, with the v23 refinements ---------------------------------------------------

class PortableT3UnderV23Test(v22.PortableT3Test):
    """The whole v22 portable T3 suite, linked with v23. Overrides state exactly where v23 differs."""

    def setUp(self):
        for name, value in (('MODEL', MODEL),):  # PREVIOUS stays v21: the frozen-receipt check needs a model without T3
            p = patch.object(v22, name, value)
            p.start()
            self.addCleanup(p.stop)

    def build(self, setup=None, **options):
        # The v22 tests edit what annotations() decoded; under v23 the same edits reach the v23 view.
        fx = super().build(setup, **options)
        fx.obj.vfe_tables, fx.obj.vfe_nonalloc_targets = fx.obj.vfe23['tables'], fx.obj.vfe23['nonalloc']
        return fx

    def test_no_earlier_model_can_stage_it(self):
        for name, policy in inplace.LINKER_MODELS.items():
            if name == PREVIOUS:
                break
            fx = self.build()
            fx.linker.model = policy
            with self.subTest(name), self.assertRaises(inplace.LinkError):
                fx.linker.link(fx.obj)

    def test_the_retained_destructor_must_install_the_address_point_at_this(self):
        # v22's list minus its copy-of-this negative, which v23 accepts (ReceiverCopyTest).
        with patch.object(self, 'assert_refusals', lambda cases: v22.PortableT3Test.assert_refusals(
                self, [c for c in cases if c[0] != 'stored through a copy of the receiver'])):
            super().test_the_retained_destructor_must_install_the_address_point_at_this()

    def test_only_structural_nonallocated_references_may_name_an_absent_entity(self):
        # A record entry relocated against a section symbol is no longer decoded at all (b-F01): the refusal comes first.
        with patch.object(self, 'assertRaisesRegex', lambda exc, regex: unittest.TestCase.assertRaisesRegex(
                self, exc, f'{regex}|T3: unsupported virtual-call annotation record')):
            super().test_only_structural_nonallocated_references_may_name_an_absent_entity()

    def test_a_retained_call_of_the_absent_slot_on_the_class_or_an_ancestor_refuses(self):
        # v23 decodes a record of any bitmap length: a long-form record of the erased class is read, not refused unread.
        with patch.object(self, 'assert_refusals', lambda cases: v22.PortableT3Test.assert_refusals(
                self, [c for c in cases if c[0] != 'a long-form record naming the erased class'])):
            super().test_a_retained_call_of_the_absent_slot_on_the_class_or_an_ancestor_refuses()
        self.accepts(calls=(('kept', (('_ZTI4Twig', 1 << 33),)),))
        self.refuses('may use the eliminated slot', calls=(('kept', (('_ZTI4Twig', 1 << 33 | 2),)),))

    def test_a_member_pointer_record_never_names_an_erased_descriptor_structurally(self):
        fx = self.build()
        fx.obj.vfe23['nonalloc'].add((fx.parts.info.index, '_ZTI4Twig', 999, 'pmf'))
        with self.assertRaisesRegex(inplace.LinkError, 'nonallocated relocation is not a structural'):
            v22.staged(fx)

    def test_two_fresh_receipts_agree_and_every_bound_field_is_required(self):
        # v22's two-build check, run with v23; its receipts must also carry U2's stage and per-unit fields.
        receipts, real = [], build.build
        with patch.object(build, 'build', side_effect=lambda *a, **k: receipts.append(real(*a, **k)) or receipts[-1]):
            super().test_two_fresh_receipts_agree_and_every_bound_field_is_required()
        receipt = receipts[0]
        self.assertEqual((receipt['inputs']['u2_stage'], receipt['units'][0]['u2_authorization_count']),
                         ('direct-absence-proof-foreign-veto', 0))
        self.assertTrue(accept.build_receipt_scope_valid(receipt, MODEL))
        for label, edit in {'no U2 stage name': lambda i, u: i.pop('u2_stage'),
                            'another U2 stage name': lambda i, u: i.update(u2_stage='direct'),
                            'no U2 actions': lambda i, u: u.pop('u2_actions'),
                            'a U2 count without its actions': lambda i, u: u.update(u2_authorization_count=1)}.items():
            forged = json.loads(json.dumps(receipt))
            edit(forged['inputs'], forged['units'][0])
            with self.subTest(label):
                self.assertFalse(accept.build_receipt_scope_valid(forged, MODEL))


def v23_twig(**options):
    fx = v22.twig(**options)
    fx.linker = inplace.InPlaceLinker(fx.mem, fx.funcs, fx.linker.resolver, fx.mem.bss, MODEL,
                                      retention_roots=options.get('roots') or {})
    return fx


def link_both(**options):
    """(v23 result, v22 result): each 'T3' with the removed symbols, or the refusal text."""
    out = []
    for model in (MODEL, PREVIOUS):
        fx = v23_twig(**options)
        fx.linker.model = inplace.linker_model(model)
        try:
            fx.linker.link(fx.obj)
            out.append(('T3', [a['symbols'] for a in fx.linker.t3_members]))
        except inplace.LinkError as error:
            out.append(str(error))
    return out


class ReceiverCopyTest(unittest.TestCase):
    """armcc 4.1 copies `this` before it loads the address point into r0 (`mov r5, r0; ldr r0, =vt+8; str r0, [r5]`)."""

    def test_a_plain_copy_of_this_is_the_receiver(self):
        # A literal-pool load at index i reads table+8 from the word after the instructions: imm = 4 * (n - i) - 8.
        mov_r4, mov_r5_r4 = 0xe1a04000, 0xe1a05004
        for label, kept, also_v22 in (
            ('mov r4, r0; ldr r1; str r1, [r4]', (mov_r4, 0xe59f1000, 0xe5841000), False),
            ('mov r4, r0; ldr r0; str r0, [r4]: r0 reused', (mov_r4, 0xe59f0000, 0xe5840000), False),
            ('a copy of a copy', (mov_r4, mov_r5_r4, 0xe59f1000, 0xe5851000), False),
            ('post-indexed through the copy', (mov_r4, 0xe59f1000, 0xe4841004), False),
            ('r0 itself after a copy', (mov_r4, 0xe59f1000, STR), True),
        ):
            with self.subTest(label):
                result, frozen = link_both(kept=kept)
                self.assertEqual(result, ('T3', [['_ZN4TwigD0Ev']]))
                if also_v22:
                    self.assertEqual(frozen, result)
                else:
                    self.assertIn('vptr store', frozen)

    def test_anything_else_is_not_a_copy(self):
        writer = 'T3: retained destructor lacks supported literal-to-receiver vptr store'
        for label, kept in {
            'the copy overwritten': (0xe1a04000, 0xe1a04002, 0xe59f1000, 0xe5841000),
            'a flag-setting copy': (0xe1b04000, 0xe59f1000, 0xe5841000),
            'a shifted copy': (0xe1a04080, 0xe59f1000, 0xe5841000),
            'a conditional copy': (0x11a04000, 0xe59f1000, 0xe5841000),
            'a copy into sp': (0xe1a0d000, 0xe59f1000, 0xe58d1000),
            'a copy of r0 after r0 was replaced': (0xe59f1008, 0xe1a00002, 0xe1a04000, 0xe5841000),
            'writeback on the copy': (0xe1a04000, 0xe4942004, 0xe59f1000, 0xe5841000),
            'a store at copy + 4': (0xe1a04000, 0xe59f1000, 0xe5841004),
            'a pre-indexed writeback store': (0xe1a04000, 0xe59f1000, 0xe5a41000),
            'a store through an unrelated register': (0xe1a04000, 0xe59f1000, 0xe5851000),
        }.items():
            with self.subTest(label):
                self.assertEqual(link_both(kept=kept), [writer, writer])


class AliasCellTest(unittest.TestCase):
    """armcc 4.1 names the complete-object cell by D2: the section is `i.<D2>`, D2 carries the size, D1 is a
    zero-size alias at the same offset (the SequenceTrack object this was found in has exactly that shape)."""

    @staticmethod
    def armcc41(p):
        sec = p.dead if p.options.swap else p.kept
        d1 = next(s for s in p.symbols if s.name == '_ZN4TwigD1Ev')
        d2 = next(s for s in p.symbols if s.name == '_ZN4TwigD2Ev')
        sec.name, d2.size, d1.size = 'i._ZN4TwigD2Ev', d1.size, 0
        next(r for r in p.table.relocs if r.offset == 8).symbol = d2

    def test_a_d2_cell_counts_as_the_d1_cell_only_as_an_exact_alias(self):
        result, frozen = link_both(d2=True, tweak=self.armcc41, bind={'_ZN4TwigD2Ev': {'address': FN}})
        self.assertEqual(result, ('T3', [['_ZN4TwigD0Ev']]))
        self.assertIn('wrong class or nonadjacent D1/D0 pair', frozen)
        # The cell's own name must be bound to the retained entry, as a D1 cell's must.
        result, _ = link_both(d2=True, tweak=self.armcc41)
        self.assertIn('live destructor does not agree with its independently bound', result)
        # The inverse pair: the absent destructor is the D2-named one; both names go.
        result, _ = link_both(d2=True, swap=True, tweak=self.armcc41)
        self.assertEqual(result, ('T3', [['_ZN4TwigD1Ev', '_ZN4TwigD2Ev']]))

    def test_a_d2_that_is_not_d1_is_not_the_complete_destructor(self):
        def separate(p):  # D2 in a section of its own
            sec = p.section('i._ZN4TwigD2Ev', word(*v22.WRITER, 8), True)
            sec.mapping = [(0, '$a'), (12, '$d')]
            next(r for r in p.table.relocs if r.offset == 8).symbol = p.symbol('_ZN4TwigD2Ev', 12, 'STT_FUNC', sec.index)

        def undefined(p):
            next(r for r in p.table.relocs if r.offset == 8).symbol = p.symbol('_ZN4TwigD2Ev', 0, 'STT_FUNC', 'SHN_UNDEF')

        def sized_d1(p):  # the alias exists, but the section is still D1's, as armcc 5.04 writes it
            next(r for r in p.table.relocs if r.offset == 8).symbol = next(s for s in p.symbols if s.name == '_ZN4TwigD2Ev')

        def offset_alias(p):  # the armcc 4.1 shape, but D1 four bytes into the D2 section
            AliasCellTest.armcc41(p)
            next(s for s in p.symbols if s.name == '_ZN4TwigD1Ev').value = 4
        bound = {'_ZN4TwigD2Ev': {'address': FN}}
        for label, options, regex in (('another section', dict(tweak=separate), 'wrong class or nonadjacent D1/D0 pair'),
                                      ('no definition', dict(tweak=undefined), 'wrong class or nonadjacent D1/D0 pair'),
                                      ('D1 at another offset', dict(d2=True, tweak=offset_alias, bind=bound),
                                       'wrong class or nonadjacent D1/D0 pair'),
                                      ('the section named for D1', dict(d2=True, tweak=sized_d1, bind=bound),
                                       'not a sole A32 function')):
            with self.subTest(label):
                result, frozen = link_both(**options)
                self.assertIn(regex, result)
                self.assertIn('wrong class or nonadjacent D1/D0 pair', frozen)


def first_type_reloc(target):
    """b-F01 (claude-v22r3-b): the first type entry of the object's call record relocated against another symbol."""
    def tweak(p):
        rec = next(s for s in p.sections.values() if s.name.startswith(vfe.CALL_RECORDS))
        r = min((r for r in rec.relocs if r.offset), key=lambda r: r.offset)
        r.symbol = (p.ids[0] if target == 'vtable' else
                    p.symbol(p.table.name, 0, 'STT_SECTION', p.table.index, 'STB_LOCAL') if target == 'section' else
                    p.symbol('_ZTI4Twig_alias', 0, 'STT_NOTYPE', 'SHN_UNDEF') if target == 'notype' else
                    p.symbols.append(inplace.Symbol('_ZTI4Twig', 4, 0, 'STT_OBJECT', 'STB_GLOBAL', 'SHN_UNDEF')) or p.symbols[-1])
    return tweak


class TypedCallRecordTest(unittest.TestCase):
    """v22 decodes a call-record entry by its relocation symbol's name; v23 requires a zero-value `_ZTI` object."""

    def test_an_entry_against_anything_but_a_type_descriptor_refuses(self):
        slot1 = ('_ZTI4Twig', 0x2)
        for label, options in {
            'member-pointer record against the table': dict(pmf=(slot1,), tweak=first_type_reloc('vtable')),
            'function record against the table': dict(calls=(('kept', (slot1,)),), tweak=first_type_reloc('vtable')),
            'member-pointer record against a section symbol': dict(pmf=(slot1,), tweak=first_type_reloc('section')),
        }.items():
            with self.subTest(label):
                result, frozen = link_both(**options)
                self.assertEqual(frozen, ('T3', [['_ZN4TwigD0Ev']]))  # the v22 gap the r3 seal reported
                self.assertEqual(result, 'T3: unsupported virtual-call annotation record')
        for label, target in {'an untyped symbol': 'notype', 'a symbol with a value': 'value'}.items():
            with self.subTest(label):
                result, _ = link_both(pmf=(('_ZTI4Twig', 0x1),), tweak=first_type_reloc(target))
                self.assertEqual(result, 'T3: unsupported virtual-call annotation record')
        # Controls: the same records against the descriptor refuse as a use of the slot in both models.
        for options in (dict(pmf=(slot1,)), dict(calls=(('kept', (slot1,)),))):
            result, frozen = link_both(**options)
            self.assertNotIsInstance(result, tuple)
            self.assertNotIsInstance(frozen, tuple)

    def test_typed_decoding_changes_no_correct_record(self):
        for entries in ((('_ZTI4Twig', 0x1),), (('_ZTI4Twig', 1 << 40), ('_ZTI5Other', 3))):
            foreign = v22.callers(entries, pmf=entries)
            self.assertEqual(sorted(foreign.vfe23['calls'].values(), key=str), sorted(foreign.vfe_calls.values(), key=str))


class RecordOnlyForeignReferenceTest(unittest.TestCase):
    """Item 5: another unit's function record may name an erased descriptor for a slot T3 keeps."""

    def plan(self, **options):
        fx = v23_twig(**options)
        objects, plans = build.prepare_unit_objects([fx.obj], [{'source': 'owner.cpp'}], fx.mem, fx.funcs,
                                                    fx.linker.resolver, inplace.linker_model(MODEL), 'none')
        self.assertEqual(len(plans[0]['t3_actions']), 1)
        return fx, plans[0]

    def test_a_record_for_another_slot_of_an_erased_ancestor_no_longer_vetoes(self):
        fx, plan = self.plan()  # header null: _ZTI4Twig, _ZTI4Leaf and both names are erased
        none = {'t3_actions': [], 't3_removed': set(), 'u2_actions': []}
        for typ in ('_ZTI4Leaf', '_ZTI4Twig'):
            foreign = v22.callers(((typ, 0x1),))  # slot 0 only; slot 1 (D0) is the erased one
            build.check_t3_composition([fx.obj, foreign], [plan, none], inplace.linker_model(MODEL))
            with self.subTest(typ, model=PREVIOUS), self.assertRaisesRegex(build.BuildError, f"foreign reference or definition '{typ}'"):
                build.check_t3_composition([fx.obj, foreign], [plan, none], inplace.linker_model(PREVIOUS))
            with self.subTest(typ, model='no model'), self.assertRaisesRegex(build.BuildError, 'foreign reference'):
                build.check_t3_composition([fx.obj, foreign], [plan, none])

    def test_every_other_reference_to_an_erased_name_still_vetoes(self):
        fx, plan = self.plan()
        none = {'t3_actions': [], 't3_removed': set(), 'u2_actions': []}
        check = lambda foreign: build.check_t3_composition([fx.obj, foreign], [plan, none], inplace.linker_model(MODEL))

        def allocated(obj):
            sym = next(s for s in obj.symbols if s.name == '_ZTI4Leaf')
            next(iter(obj.sections.values())).relocs.append(inplace.Reloc(0, inplace.R_ARM_ABS32, sym))
            return obj

        def named(*symbols, entries=()):  # an annotated unit carrying the given symbols besides its records
            obj = v22.callers(entries)
            obj.symbols += [inplace.Symbol(name, 0, 0, 'STT_OBJECT', 'STB_GLOBAL', index) for name, index in symbols]
            return obj
        for label, foreign, regex in [
            ('the erased slot', v22.callers((('_ZTI4Leaf', 0x2),)), 'may use the eliminated slot'),
            ('a member-function pointer', v22.callers(pmf=(('_ZTI4Leaf', 0x1),)), "foreign reference or definition '_ZTI4Leaf'"),
            ('an allocated reference beside the record', allocated(v22.callers((('_ZTI4Leaf', 0x1),))), "foreign reference or definition '_ZTI4Leaf'"),
            ('a name, not a descriptor', named(('_ZTS4Leaf', 'SHN_UNDEF')), "'_ZTS4Leaf'"),
            ('a definition', named(('_ZTI4Leaf', 1)), "'_ZTI4Leaf'"),
            ('a definition beside a record', named(('_ZTI4Leaf', 1), entries=(('_ZTI4Leaf', 0x1),)), "'_ZTI4Leaf'"),
            ('a reference with no record', named(('_ZTI4Leaf', 'SHN_UNDEF')), "'_ZTI4Leaf'"),
            ('a record without the annotation header', v22.callers((('_ZTI4Leaf', 0x1),), header=False), 'not understood'),
        ]:
            with self.subTest(label), self.assertRaisesRegex(build.BuildError, regex):
                check(foreign)


# -- the table annotation forms ------------------------------------------------------------------------------------

def tableinfo(words, relocs, *, kinds=None, values=None, rela=False):
    """An object holding only the annotation header and one `.arm_vfe_vtableinfo_ZTV4Twig` record."""
    sections, symbols, headers = {}, [], {}
    header = inplace.Section(1, '.arm_vfe_header', word(0), 4, False, False, False, align=4)
    record = inplace.Section(2, '.arm_vfe_vtableinfo_ZTV4Twig', word(*words), 4 * len(words), False, False, False, align=4)
    sections.update({1: header, 2: record})
    headers.update({1: {'flags': 0}, 2: {'flags': 0x200}})
    named = {}
    for offset, name in relocs:
        if name not in named:
            named[name] = inplace.Symbol(name, (values or {}).get(name, 0), 0, (kinds or {}).get(name, 'STT_OBJECT'),
                                         'STB_GLOBAL', 'SHN_UNDEF')
            symbols.append(named[name])
        record.relocs.append(inplace.Reloc(offset, inplace.R_ARM_ABS32, named[name]))
    elf = ELFFile(io.BytesIO(serialize_object(SimpleNamespace(sections=sections, symbols=symbols), headers=headers)))
    return vfe.annotations_v23(elf)['tables'], vfe.annotations(elf)[0]


VT, TWIG, LEAF, ROOT_ = '_ZTV4Twig', '_ZTI4Twig', '_ZTI4Leaf', '_ZTI4Root'
FORM_504 = ((0, 5, 2, 0, 1, 2, 0, 0, 0, 1, 0, 1, 2, 0), ((0, VT), (12, TWIG), (28, LEAF), (40, TWIG)))
FORM_BASE_FIRST = ((0, 5, 2, 0, 0, 1, 0, 1, 2, 0, 0, 1, 2, 0), ((0, VT), (12, LEAF), (24, TWIG), (40, TWIG)))
FORM_ROOT = ((0, 5, 1, 0, 1, 2, 0), ((0, VT), (12, TWIG)))
FORM_DEEP = ((0, 6, 3, 0, 0, 1, 0, 0, 1, 0, 1, 2, 0, 0, 1, 2, 0, 0, 0, 1, 0, 1, 2, 0),
             ((0, VT), (12, ROOT_), (24, LEAF), (36, TWIG), (52, TWIG), (68, LEAF), (80, TWIG)))


class AnnotationChainTest(unittest.TestCase):
    def test_every_single_inheritance_form_decodes_to_its_chain(self):
        for label, (words, relocs), chain in (('armcc 5.04, class first', FORM_504, (LEAF, TWIG)),
                                              ('base first', FORM_BASE_FIRST, (LEAF, TWIG)),
                                              ('no base', FORM_ROOT, (TWIG,)),
                                              ('three levels', FORM_DEEP, (ROOT_, LEAF, TWIG))):
            with self.subTest(label):
                tables, frozen = tableinfo(words, relocs)
                (index, size, base_type, offsets, decoded), = tables[VT]
                self.assertEqual((size, base_type, decoded), (4 * words[1], chain[-2] if len(chain) > 1 else None, chain))
                self.assertEqual(sorted(offsets), [at for at, _ in relocs[1:]])
                self.assertEqual(bool(frozen), label == 'armcc 5.04, class first')  # v22 reads only that one

    def test_anything_else_is_not_decoded(self):
        words, relocs = FORM_BASE_FIRST
        for label, w, r, extra in (
            ('the class is not last', words, ((0, VT), (12, TWIG), (24, LEAF), (40, LEAF)), {}),
            ('a missing suffix', (0, 5, 2, 0, 0, 1, 0, 1, 2, 0, 0, 1, 2, 0), ((0, VT), (12, LEAF), (24, TWIG), (40, LEAF)), {}),
            ('a repeated entry', (0, 5, 2, 0, 1, 2, 0, 0, 1, 2, 0), ((0, VT), (12, TWIG), (28, TWIG)), {}),
            ('a cycle', (0, 5, 2, 0, 0, 1, 0, 1, 2, 0, 0, 1, 2, 0), ((0, VT), (12, TWIG), (24, TWIG), (40, TWIG)), {}),
            ('another table', words, ((0, '_ZTV5Other'), *relocs[1:]), {}),
            ('a count too large', (0, 5, 3, *words[3:]), relocs, {}),
            ('a count too small', (0, 5, 1, *words[3:]), relocs, {}),
            ('no table words', (0, 0, *words[2:]), relocs, {}),
            ('a nonzero type word', (0, 5, 2, 7, *words[4:]), relocs, {}),
            ('another trailer', (*words[:-1], 1), relocs, {}),
            ('a trailing word', (*words, 0), relocs, {}),
            ('an extra relocation', words, (*relocs, (16, TWIG)), {}),
            ('a type that is not a descriptor', words, ((0, VT), (12, '_ZTS4Leaf'), (24, TWIG), (40, TWIG)), {}),
            ('an untyped symbol', words, relocs, dict(kinds={LEAF: 'STT_NOTYPE'})),
            ('a symbol with a value', words, relocs, dict(values={LEAF: 4})),
        ):
            with self.subTest(label):
                self.assertEqual(tableinfo(w, r, **extra)[0], {})

    def test_t3_reads_the_base_first_form_only_under_v23(self):
        def base_first(p):
            p.vfe.data = word(*FORM_BASE_FIRST[0][:1], len(p.options.layout) + 2, *FORM_BASE_FIRST[0][2:])
            for r, target in zip(sorted(p.vfe.relocs, key=lambda r: r.offset), (p.ids[0], p.ids[3], p.ids[1], p.ids[1])):
                r.offset = {p.ids[0].name: 0}.get(target.name, r.offset)
                r.symbol = target
            for r, at in zip(sorted(p.vfe.relocs, key=lambda r: r.offset), (0, 12, 24, 40)):
                r.offset = at
        result, frozen = link_both(tweak=base_first)
        self.assertEqual(result, ('T3', [['_ZN4TwigD0Ev']]))
        self.assertIn('U1 deleting destructor i._ZN4TwigD0Ev is still referenced', frozen)  # v22 sees no table to prove

    def test_t3_cross_checks_a_base_less_form_with_the_descriptor(self):
        def root_form(p):
            p.vfe.data = word(0, len(p.options.layout) + 2, 1, 0, 1, 2, 0)
            p.vfe.size = 28
            p.vfe.relocs[:] = [r for r in p.vfe.relocs if r.offset in (0, 12)]
        # The descriptor is the original's (live): only the annotation is read.
        result, _ = link_both(rtti='external', tweak=root_form)
        self.assertEqual(result, ('T3', [['_ZN4TwigD0Ev']]))
        # Erased with it, a single-base descriptor contradicts a base-less annotation.
        result, _ = link_both(tweak=root_form)
        self.assertEqual(result, 'T3: VFE primary base-type annotation disagrees with RTTI descriptor')


class CompiledAnnotationFormsTest(unittest.TestCase):
    """The forms every frozen profile emits, from a probe of made-up classes (no original byte)."""

    SOURCE = '''struct Acorn { virtual ~Acorn(); virtual int sprout(); int size; };
Acorn::~Acorn() {}
int Acorn::sprout() { return size; }
struct Bramble : Acorn { virtual ~Bramble(); virtual int sprout(); int thorns; };
Bramble::~Bramble() {}
int Bramble::sprout() { return thorns; }
struct Clover { virtual int leaf(); virtual ~Clover() {} };
int Clover::leaf() { return 4; }
struct Daisy : Bramble { virtual int sprout(); };
int Daisy::sprout() { return 9; }
struct Elder : Acorn, Clover { virtual int leaf(); };
int Elder::leaf() { return 2; }
'''

    def test_each_profile_emits_decodable_single_inheritance_chains_and_nothing_else(self):
        try:
            profiles = toolchain.load_profiles()
        except Exception as error:  # pragma: no cover - environment
            self.skipTest(f'compiler profiles unavailable: {error}')
        expected = {'_ZTV5Acorn': ('_ZTI5Acorn',), '_ZTV7Bramble': ('_ZTI5Acorn', '_ZTI7Bramble'),
                    '_ZTV6Clover': ('_ZTI6Clover',), '_ZTV5Daisy': ('_ZTI5Acorn', '_ZTI7Bramble', '_ZTI5Daisy')}
        import tempfile
        with tempfile.TemporaryDirectory() as tmp:
            source = Path(tmp) / 'forms.cpp'
            source.write_text(self.SOURCE)
            for name in ('game', 'middleware', 'sdk'):
                with self.subTest(name):
                    obj = Path(tmp) / f'{name}.o'
                    try:
                        toolchain.compile_source(profiles[name], source, obj, cache=False)
                    except Exception as error:  # pragma: no cover - environment
                        self.skipTest(f'armcc unavailable: {error}')
                    with obj.open('rb') as f:
                        elf = ELFFile(f)
                        tables = vfe.annotations_v23(elf)['tables']
                        self.assertEqual({k: v[0][4] for k, v in tables.items()}, expected)  # Elder (two bases) is not read
                        self.assertEqual({k: v[0][1] for k, v in tables.items()},
                                         {'_ZTV5Acorn': 20, '_ZTV7Bramble': 20, '_ZTV6Clover': 20, '_ZTV5Daisy': 20})
                        self.assertEqual(vfe.annotations(elf)[0], {})  # every compiler writes base first here


if __name__ == '__main__':
    unittest.main()
