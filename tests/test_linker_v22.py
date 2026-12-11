"""R1-F1 (per-flag NZCV in the removed-call proof) and T3 (witnessed virtual-function elimination).

Authored A32 words and synthetic ELF objects (`twig`, `callers`) exercise every proof condition and veto
without armcc or any game byte. `RenderContextTest` compiles the public RenderContext destructor (and variants that
delete or destroy through it, or take virtual member pointers, whose real call records it reads) and binds its D1, D2 and
`_ZTV` names to retail addresses in a test-local names overlay; nothing is installed in config/names.json,
the catalogue or the ledger.
"""
from __future__ import annotations

import copy
import io
import json
import re
import shutil
import struct
import sys
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import patch

from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection
from tests import test_inplace as base
from tests.elf_fixture import serialize_object
from tests import test_build_u1_v16 as build_fixtures
from tests import test_accept as accept_tests
from tests.test_linker_v21 import decode, parsed
import accept
import build
import image
import inplace
import match
import toolchain
import vfe

MODEL = 'armlink5-inline-branchnop-v22'
PREVIOUS = 'armlink5-inline-branchnop-v21'
ROOT = Path(__file__).resolve().parents[1]
CLASS = 'N2nw3gfx13RenderContextE'
TABLE = '_ZTV' + CLASS
D1 = '_ZN2nw3gfx13RenderContextD1Ev'
D0 = D1.replace('D1Ev', 'D0Ev')
D2 = D1.replace('D1Ev', 'D2Ev')
AT, VT = 0x1c6440, 0x223e70
OPEN_DELETE = '#define private public\n#define protected public\n'  # only access changes: the base's operator delete is protected
SOURCE = '#include <preinclude.h>\n#include "test_render.h"\nnamespace nw { namespace gfx { RenderContext::~RenderContext() {} } }\n'

R0, AL = inplace.cs_arm.ARM_REG_R0, inplace.cs_arm.ARM_CC_AL
FLAG = {'N': 8, 'Z': 4, 'C': 2, 'V': 1}  # this module's own mask encoding: inplace's is checked against it
CONDITION_FLAGS = {'eq': 'Z', 'ne': 'Z', 'cs': 'C', 'cc': 'C', 'mi': 'N', 'pl': 'N', 'vs': 'V', 'vc': 'V',
                   'hi': 'CZ', 'ls': 'CZ', 'ge': 'NV', 'lt': 'NV', 'gt': 'ZNV', 'le': 'ZNV'}  # ARM ARM; index = cond field
CONDITIONS = tuple(CONDITION_FLAGS)
LD, RET = 0xe1d000d0, 0xe12fff1e  # ldrsb r0, [r0] (the removed signed getter's instruction); bx lr


def flags(text):
    return sum(FLAG[letter] for letter in text)


def branch(cond):
    """`b<cond> .+8`: skips one instruction, so both successors are the next two words."""
    return cond << 28 | 0x0a000000


# word, flags the instruction needs, flags it defines when it executes: all written from the ARM ARM
FLAG_EFFECTS = (
    (0xe2505000, '', 'NZCV', 'subs r5, r0, #0'), (0xe2905001, '', 'NZCV', 'adds r5, r0, #1'),
    (0xe2705000, '', 'NZCV', 'rsbs r5, r0, #0'), (0xe3500001, '', 'NZCV', 'cmp r0, #1'),
    (0xe3700001, '', 'NZCV', 'cmn r0, #1'), (0xe0b45001, 'C', 'NZCV', 'adcs r5, r4, r1'),
    (0xe0d45001, 'C', 'NZCV', 'sbcs r5, r4, r1'), (0xe0f45001, 'C', 'NZCV', 'rscs r5, r4, r1'),
    (0xe2a44000, 'C', '', 'adc r4, r4, #0'), (0xe2c44000, 'C', '', 'sbc r4, r4, #0'),
    (0xe2e44000, 'C', '', 'rsc r4, r4, #0'), (0xe2405000, '', '', 'sub r5, r0, #0'),
    (0xe2805001, '', '', 'add r5, r0, #1'),
    (0xe3100001, '', 'NZ', 'tst r0, #1'), (0xe3100401, '', 'NZC', 'tst r0, #0x1000000'),
    (0xe3300001, '', 'NZ', 'teq r0, #1'), (0xe3300102, '', 'NZC', 'teq r0, #0x80000000'),
    (0xe21050ff, '', 'NZ', 'ands r5, r0, #0xff'), (0xe21054ff, '', 'NZC', 'ands r5, r0, #0xff000000'),
    (0xe0305001, '', 'NZ', 'eors r5, r0, r1'), (0xe1905001, '', 'NZ', 'orrs r5, r0, r1'),
    (0xe1d05001, '', 'NZ', 'bics r5, r0, r1'), (0xe1b05000, '', 'NZ', 'movs r5, r0'),
    (0xe1f05000, '', 'NZ', 'mvns r5, r0'), (0xe1b05080, '', 'NZC', 'lsls r5, r0, #1'),
    (0xe1b050a0, '', 'NZC', 'lsrs r5, r0, #1'), (0xe1b05020, '', 'NZC', 'lsrs r5, r0, #32'),
    (0xe1b050c0, '', 'NZC', 'asrs r5, r0, #1'), (0xe1b05040, '', 'NZC', 'asrs r5, r0, #32'),
    (0xe1b051e0, '', 'NZC', 'rors r5, r0, #3'), (0xe1b05060, 'C', 'NZC', 'rrxs r5, r0'),
    (0xe1a05060, 'C', '', 'rrx r5, r0'),
    (0xe1b05110, '', 'NZ', 'lsls r5, r0, r1: a register shift may be zero'),
    (0xe1500211, '', 'NZCV', 'cmp r0, r1, lsl r2'), (0xe1100211, '', 'NZ', 'tst r0, r1, lsl r2'),
    (0xe0140490, '', 'NZ', 'muls r4, r0, r4'), (0xe0040490, '', '', 'mul r4, r0, r4'),
    (0xe0345490, '', 'NZ', 'mlas r4, r0, r4, r5'), (0xe0845290, '', '', 'umull r5, r4, r0, r2'),
    (0xe0945290, '', 'NZ', 'umulls r5, r4, r0, r2'), (0xe0c45290, '', '', 'smull r5, r4, r0, r2'),
    (0xe0d45290, '', 'NZ', 'smulls r5, r4, r0, r2'),
    (0xeef1fa10, '', 'NZCV', 'vmrs APSR_nzcv, fpscr'), (0xeef10a10, '', '', 'vmrs r0, fpscr'),
    (0xe7945066, 'C', '', 'ldr r5, [r4, r6, rrx]'), (0xe7845066, 'C', '', 'str r5, [r4, r6, rrx]'),
    (0xe7d45066, 'C', '', 'ldrb r5, [r4, r6, rrx]'), (0xe7c45066, 'C', '', 'strb r5, [r4, r6, rrx]'),
    (0xe6945066, 'C', '', 'ldr r5, [r4], r6, rrx'), (0xe7145066, 'C', '', 'ldr r5, [r4, -r6, rrx]'),
    (0xe7945106, '', '', 'ldr r5, [r4, r6, lsl #2]'), (0xe7945006, '', '', 'ldr r5, [r4, r6]'),
    (0xe5945004, '', '', 'ldr r5, [r4, #4]'), (0xe5945060, '', '', 'ldr r5, [r4, #0x60]: immediate offset bits look like RRX'),
    (0xe3a05060, '', '', 'mov r5, #0x60: immediate bits look like RRX'),
    (0xe1a05071, '', '', 'mov r5, r1, ror r0: a register-specified rotate is not RRX'),
    (0xe6bf5070, '', '', 'sxth r5, r0'), (0xe320f000, '', '', 'nop'), (0xe12fff1e, '', '', 'bx lr'),
    (0xe92d4010, '', '', 'push {r4, lr}'),
)


def walk(words, model=MODEL, site=0):
    policy = inplace.linker_model(model)
    return inplace.arm_call_abi_context(
        decode(words), base.BASE + site, {R0}, AL, None, None, {}, bounded_switches=policy.bounded_switches,
        indirect_tail_calls=policy.indirect_tail_calls, switch_index_extensions=policy.switch_index_extensions,
        arithmetic_nzcv=policy.arithmetic_nzcv)


class V22PolicyTest(unittest.TestCase):
    def test_no_prior_model_can_remove_a_virtual_slot_or_define_flags_per_flag(self):
        self.assertEqual(vars(inplace.linker_model(MODEL)),
                         vars(inplace.linker_model(PREVIOUS)) | {'name': MODEL, 'witnessed_vfe': True,
                                                                'arithmetic_nzcv': True})
        for name, policy in inplace.LINKER_MODELS.items():
            if name == MODEL:
                break  # Later successors inherit both rules.
            self.assertFalse(policy.witnessed_vfe or policy.arithmetic_nzcv, name)
        self.assertNotEqual(inplace.DEFAULT_LINKER_MODEL, MODEL)

    @unittest.skipUnless((ROOT/'orig/code.bin').is_file(), 'requires owned original')
    def test_character_panel_count_getter_in_its_complete_retail_caller(self):
        # BigNM2's two candidate-only getter relocations; decode the owned catalogue ranges
        # at run time rather than shipping original instructions or depending on worker files.
        start = 0x1b5214
        ctx = match.Context(ROOT/'config/catalogue.json', MODEL)
        row = ctx.functions[start]
        self.assertEqual(row['size'], 352)
        instructions = {ins.address: ins for lo, hi in row['code_ranges']
                        for ins in inplace._ARM.disasm(ctx.image.read(lo, hi - lo), lo)}
        sites = {start + 0x64, start + 0x78}
        site = start + 0x78
        def analyze(model):
            p = inplace.linker_model(model)
            return inplace.arm_call_abi_context(
                instructions, site, {inplace.cs_arm.ARM_REG_R0}, instructions[site].cc, {start},
                sites, inplace.arm_pool_words(ctx.image, row), bounded_switches=p.bounded_switches,
                indirect_tail_calls=p.indirect_tail_calls, switch_index_extensions=p.switch_index_extensions,
                arithmetic_nzcv=p.arithmetic_nzcv)
        self.assertEqual(analyze(PREVIOUS), 'reads_flags')
        self.assertEqual(analyze(MODEL), 'consistent')
        # Clear just S on the dominating subtraction. BLE now really does read across the call.
        sub = instructions[site + 4]
        self.assertEqual(sub.id, inplace.cs_arm.ARM_INS_SUB)
        word = int.from_bytes(sub.bytes, 'little') & ~(1 << 20)
        instructions[sub.address] = next(inplace._ARM.disasm(word.to_bytes(4, 'little'), sub.address))
        self.assertEqual(analyze(MODEL), 'reads_flags')


class FlagEffectsTest(unittest.TestCase):
    """What one A32 instruction needs and defines, per flag, from its encoding."""

    def effects(self, word):
        return inplace._arm_flag_effects(decode([word])[base.BASE])

    def test_reads_and_definitions_follow_the_encoding(self):
        for word, needed, defined, text in FLAG_EFFECTS:
            with self.subTest(text):
                self.assertEqual(self.effects(word), (flags(needed), flags(defined)))

    def test_a_condition_needs_exactly_the_flags_it_tests(self):
        for cond, name in enumerate(CONDITIONS):
            with self.subTest(name):
                self.assertEqual(self.effects(cond << 28 | 0x01a01002), (flags(CONDITION_FLAGS[name]), 0))  # mov<cc> r1, r2
                self.assertEqual(self.effects(cond << 28 | 0x02505000),
                                 (flags(CONDITION_FLAGS[name]), flags('NZCV')))  # subs<cc>: definition applies only if it runs
        self.assertEqual(self.effects(0x02a44000), (flags('ZC'), 0))  # adceq: the condition and the carry input

    def test_an_unmodeled_instruction_needs_everything_and_defines_nothing(self):
        for word in (0xe16f0f11, 0xe10f0000):  # clz r0, r1; mrs r0, cpsr
            with self.subTest(word=word):
                self.assertEqual(self.effects(word), (flags('NZCV'), 0))


class PerFlagWalkTest(unittest.TestCase):
    """R1's successor walk after a removed getter: [ldrsb r0, [r0]; definer; b<cond>; bx lr; bx lr]."""

    DEFINERS = {
        'subs': (0xe2505000, 'NZCV'), 'adds': (0xe2905001, 'NZCV'), 'cmp': (0xe3500001, 'NZCV'),
        'cmn': (0xe3700001, 'NZCV'), 'tst #1': (0xe3100001, 'NZ'), 'tst rotated': (0xe3100401, 'NZC'),
        'teq #1': (0xe3300001, 'NZ'), 'movs': (0xe1b05000, 'NZ'), 'lsls #1': (0xe1b05080, 'NZC'),
        'ands #0xff': (0xe21050ff, 'NZ'), 'muls': (0xe0140490, 'NZ'), 'vmrs APSR_nzcv': (0xeef1fa10, 'NZCV'),
    }
    LISTED_BY_DECODER = {'cmp', 'cmn', 'tst #1', 'tst rotated', 'teq #1', 'vmrs APSR_nzcv'}  # v21's only CPSR writers

    def test_every_condition_after_every_definer(self):
        for name, (word, defined) in self.DEFINERS.items():
            for cond, condition in enumerate(CONDITIONS):
                words = [LD, word, branch(cond), RET, RET]
                with self.subTest(definer=name, condition=condition):
                    needed = CONDITION_FLAGS[condition]
                    self.assertEqual(walk(words), 'consistent' if set(needed) <= set(defined) else 'reads_flags')
                    # Frozen models treat NZCV as one unit that only a decoder-listed CPSR write defines.
                    for model, policy in inplace.LINKER_MODELS.items():
                        if policy.removed_inline and not policy.arithmetic_nzcv:
                            self.assertEqual(walk(words, model), 'consistent' if name in self.LISTED_BY_DECODER
                                             else 'reads_flags', model)

    def test_carry_consumers_need_the_carry_defined_first(self):
        readers = {'adc': 0xe2a44000, 'sbc': 0xe2c44000, 'rsc': 0xe2e44000, 'adcs': 0xe0b45004, 'rrx': 0xe1a05060,
                   'rrxs': 0xe1b05060, 'ldr rrx': 0xe7945066, 'str rrx': 0xe7845066, 'ldrb rrx': 0xe7d45066,
                   'strb rrx': 0xe7c45066, 'ldr post rrx': 0xe6945066, 'ldr down rrx': 0xe7145066}
        cmp_, tst_no_carry, tst_carry = 0xe3500001, 0xe3100001, 0xe3100401
        for name, word in readers.items():
            with self.subTest(reader=name):
                self.assertEqual(walk([LD, word, RET]), 'reads_flags')
                self.assertEqual(walk([LD, tst_no_carry, word, RET]), 'reads_flags')  # N and Z are not C
                self.assertEqual(walk([LD, cmp_, word, RET]), 'consistent')
                self.assertEqual(walk([LD, tst_carry, word, RET]), 'consistent')
        # A register offset without RRX reads nothing.
        for word in (0xe7945006, 0xe7945106, 0xe5945004, 0xe5945060):
            self.assertEqual(walk([LD, word, RET]), 'consistent')
        # Frozen v21 sees only the carry reads the decoder lists: ADC/SBC/RSC, not an RRX operand. After TST it
        # believes all four flags defined, so every reader passes there.
        for name, word in readers.items():
            with self.subTest(frozen=name):
                self.assertEqual(walk([LD, word, RET], PREVIOUS),
                                 'reads_flags' if name in ('adc', 'sbc', 'rsc', 'adcs') else 'consistent')
                self.assertEqual(walk([LD, tst_no_carry, word, RET], PREVIOUS), 'consistent')

    def test_a_carry_read_before_the_definition_is_not_rescued_by_it(self):
        # ldr [r4, r6, rrx] shifts the incoming carry in, even though the next SUBS defines everything.
        for reader in (0xe7945066, 0xe0505060):  # ldr r5, [r4, r6, rrx]; subs r5, r0, r0, rrx
            with self.subTest(reader=reader):
                self.assertEqual(walk([LD, reader, 0xe2505000, branch(13), RET, RET]), 'reads_flags')
        self.assertEqual(walk([LD, 0xe7945006, 0xe2505000, branch(13), RET, RET]), 'consistent')

    def test_definitions_of_different_flags_accumulate(self):
        carry, zero_only, mul = 0xe3100401, 0xe3100001, 0xe0140490  # tst r0,#1<<24 (NZC); tst r0,#1 (NZ); muls
        self.assertEqual(walk([LD, carry, mul, branch(8), RET, RET]), 'consistent')  # hi needs C, Z
        self.assertEqual(walk([LD, zero_only, mul, branch(8), RET, RET]), 'reads_flags')  # C was never defined
        self.assertEqual(walk([LD, mul, carry, branch(8), RET, RET]), 'consistent')
        # Nothing but a full arithmetic definition supplies V, however many partial ones precede it.
        self.assertEqual(walk([LD, carry, mul, zero_only, branch(10), RET, RET]), 'reads_flags')
        self.assertEqual(walk([LD, carry, mul, 0xe2505000, branch(10), RET, RET]), 'consistent')

    def test_a_conditional_definition_defines_nothing(self):
        tst, subsne, subs = 0xe3100001, 0x12505000, 0xe2505000
        self.assertEqual(walk([LD, tst, subsne, branch(12), RET, RET]), 'reads_flags')  # gt still needs V
        self.assertEqual(walk([LD, tst, subs, branch(12), RET, RET]), 'consistent')
        self.assertEqual(walk([LD, tst, subsne, branch(0), RET, RET]), 'consistent')  # the condition's own flag stays defined

    def test_a_definition_on_one_path_does_not_cover_the_other(self):
        def diamond(first, second):
            # first; bne to the join; second (fall-through only); nop; the join reads N, Z and V
            return [LD, first, branch(1) | 1, second, 0xe320f000, branch(13), RET, RET]
        tst, cmp_, subs = 0xe3100001, 0xe3500001, 0xe2505000
        self.assertEqual(walk(diamond(tst, subs)), 'reads_flags')  # the taken path never defined V
        self.assertEqual(walk(diamond(cmp_, subs)), 'consistent')
        self.assertEqual(walk(diamond(cmp_, tst)), 'consistent')

    def test_a_partial_definition_does_not_end_the_walk(self):
        # r1, r2, r3 and r12 are all redefined, but TST leaves V undefined: the later BGT is still checked.
        clobbers = [0xe3a01000, 0xe3a02000, 0xe3a03000, 0xe3a0c000]  # mov r1, #0; mov r2, #0; mov r3, #0; mov ip, #0
        self.assertEqual(walk([LD, *clobbers, 0xe3100001, branch(12), RET, RET]), 'reads_flags')
        self.assertEqual(walk([LD, *clobbers, 0xe3500001, branch(12), RET, RET]), 'consistent')

    def test_an_extension_in_the_walk_needs_no_flags(self):
        # SXTH is a modeled v21 instruction: it neither reads nor writes NZCV.
        self.assertEqual(walk([LD, 0xe6bf5070, RET]), 'consistent')
        self.assertEqual(walk([LD, 0xe6bf5070, RET], PREVIOUS), 'consistent')

    def test_unconditional_exits_never_need_the_flags(self):
        self.assertEqual(walk([LD, RET]), 'consistent')
        self.assertEqual(walk([LD, 0xe1b05000, 0x112fff1e, RET]), 'consistent')  # movs; bxne lr
        self.assertEqual(walk([LD, 0x112fff1e, RET]), 'reads_flags')  # a conditional return still tests Z

    def test_a_conditional_call_that_is_not_taken_keeps_the_flags_of_its_path(self):
        # Not taken, BLNE changes no flag: what the path has not defined is still what the removed call left.
        movs, tst, cmp_, blne, adc = 0xe1b05000, 0xe3100001, 0xe3500001, 0x1b000010, 0xe2a44000
        for label, words, v22, frozen in [
            ('movs; blne; bcs', [LD, movs, blne, branch(2), RET, RET], 'reads_flags', 'reads_flags'),
            ('tst; blne; bgt', [LD, tst, blne, branch(12), RET, RET], 'reads_flags', 'consistent'),
            ('tst; blne; adc', [LD, tst, blne, adc, RET], 'reads_flags', 'consistent'),
            ('movs; blne; blne; bcs', [LD, movs, blne, blne, branch(2), RET, RET], 'reads_flags', 'reads_flags'),
            ('movs; blne; beq reads only the Z MOVS defined', [LD, movs, blne, branch(0), RET, RET], 'consistent', 'reads_flags'),
            ('movs; blne; cmp; bcs defines C first', [LD, movs, blne, cmp_, branch(2), RET, RET], 'consistent', 'reads_flags'),
            ('cmp; blne; bgt: all four defined', [LD, cmp_, blne, branch(12), RET, RET], 'consistent', 'consistent'),
        ]:
            with self.subTest(label):
                self.assertEqual(walk(words), v22)
                for model, policy in inplace.LINKER_MODELS.items():
                    if policy.removed_inline and not policy.arithmetic_nzcv:
                        self.assertEqual(walk(words, model), frozen, model)

    def test_an_unconditional_call_ends_the_flags_and_any_conditional_removed_site_is_a_conditional_call(self):
        # claude-v22r3-a F02: an ordinary call that stays ends the flag walk, as it ends registers.
        movs, tst, bl, ldrsbne = 0xe1b05000, 0xe3100001, 0xeb000010, 0x11d000d0
        rows = [('movs; bl; bcs', [LD, movs, bl, branch(2), RET, RET], set(), 'consistent', 'consistent')]
        # claude-v22r3-b F02: a second candidate site is a call barrier whatever its instruction; conditional, its
        # not-taken path keeps only what this path defined (`ldrsbne r0, [r0]` is the inlined getter word).
        rows += [('movs; ldrsbne site; bcs', [LD, movs, ldrsbne, branch(2), RET, RET], {base.BASE + 8}, 'reads_flags', 'reads_flags'),
                 ('tst; ldrsbne site; bgt', [LD, tst, ldrsbne, branch(12), RET, RET], {base.BASE + 8}, 'reads_flags', 'consistent'),
                 ('movs; ldrsbne site; beq', [LD, movs, ldrsbne, branch(0), RET, RET], {base.BASE + 8}, 'consistent', 'reads_flags')]
        for label, words, sites, v22, frozen in rows:
            for model, policy in inplace.LINKER_MODELS.items():
                if not policy.removed_inline:
                    continue
                with self.subTest(label, model=model):
                    self.assertEqual(inplace.arm_call_abi_context(
                        decode(words), base.BASE, {R0}, AL, None, {base.BASE, *sites}, {},
                        bounded_switches=policy.bounded_switches, indirect_tail_calls=policy.indirect_tail_calls,
                        switch_index_extensions=policy.switch_index_extensions, arithmetic_nzcv=policy.arithmetic_nzcv),
                        v22 if policy.arithmetic_nzcv else frozen)


class RemovedCallLinkTest(unittest.TestCase):
    """R1-F1 through the public linker: the removed signed getter links only where its flag proof holds."""

    def fixture(self, tail, isa='arm'):
        words = [LD, *tail]
        original = struct.pack(f'<{len(words)}I', *words)
        candidate = bytearray(original)
        struct.pack_into('<I', candidate, 0, 0xebfffffe)
        body = struct.pack('<2I', LD, RET)
        caller = inplace.Symbol('func_00100000', 0, len(original), 'STT_FUNC', 'STB_GLOBAL', 1)
        getter = inplace.Symbol('signed_getter', 0, len(body), 'STT_FUNC', 'STB_GLOBAL', 2)
        obj = inplace.ObjectFile.__new__(inplace.ObjectFile)
        obj.symbols = [caller, getter]
        obj.sections = {
            1: inplace.Section(1, 'i.caller', bytes(candidate), len(candidate), False, True, False,
                               [inplace.Reloc(0, inplace.R_ARM_CALL, getter)], [(0, '$a')], align=4),
            2: inplace.Section(2, 'i.signed_getter', body, len(body), False, True, False,
                               mapping=[(0, '$a')], align=4),
        }
        catalogue = {base.BASE: {'address': base.BASE, 'size': len(original), 'isa': isa,
                                 'code_ranges': [[base.BASE, base.BASE + len(original)]], 'pools': []}}
        memory = base.Memory()
        memory.write(base.BASE, original)
        return SimpleNamespace(object=parsed(obj), memory=memory, catalogue=catalogue, original=original)

    def linker(self, fixture, model):
        return inplace.InPlaceLinker(fixture.memory, fixture.catalogue, inplace.Resolver(fixture.catalogue),
                                     (0x200000, 0x201000), model)

    def link(self, tail, model, isa='arm'):
        fixture = self.fixture(tail, isa)
        linker = self.linker(fixture, model)
        return fixture, linker, linker.link(fixture.object)

    def assert_removed(self, tail, model):
        fixture, linker, linked = self.link(tail, model)
        self.assertEqual(linked[1][1], fixture.original)
        self.assertEqual([(row.rule, row.target) for row in linker.rewrites], [('inline_insn', None)])
        self.assertEqual([row['section'] for row in linker.removed_callees], ['i.signed_getter'])

    def assert_refused(self, tail, model, isa='arm'):
        policy = inplace.linker_model(model)
        with self.assertRaisesRegex(inplace.LinkError, 'still referenced' if policy.removed_inline else 'unresolved symbol'):
            self.link(tail, model, isa)

    def test_only_v22_links_a_getter_whose_flags_are_defined_by_subs(self):
        tail = [0xe2505000, branch(13), RET, RET]  # subs r5, r0, #0; ble
        for model, policy in inplace.LINKER_MODELS.items():
            with self.subTest(model=model):
                if policy.arithmetic_nzcv:
                    self.assert_removed(tail, model)
                else:
                    self.assert_refused(tail, model)

    def test_v22_still_refuses_what_it_cannot_prove(self):
        for case, tail in {'SUB without S': [0xe2405000, branch(13), RET, RET],
                           'conditional SUBS': [0x12505000, branch(13), RET, RET],
                           'logical S does not define V': [0xe1b05000, branch(13), RET, RET],
                           'no definition': [branch(13), RET, RET],
                           'RRX consumes the carry': [0xe7945066, 0xe2505000, branch(13), RET, RET]}.items():
            with self.subTest(case):
                self.assert_refused(tail, MODEL)

    def test_a_conditional_call_that_is_not_taken_does_not_define_the_flags(self):
        # On the path where BLNE is not taken, BCS reads a C that MOVS without a shift never defines, and BGT a V that
        # TST never defines: only the removed call can have left them. v21 already refuses the first (MOVS defines
        # nothing there) and accepts the second (TST defines everything there).
        movs, tst, blne = 0xe1b05000, 0xe3100001, 0x1b000010
        self.assert_refused([movs, blne, branch(2), RET, RET], MODEL)
        self.assert_refused([movs, blne, branch(2), RET, RET], PREVIOUS)
        self.assert_refused([tst, blne, branch(12), RET, RET], MODEL)
        self.assert_removed([tst, blne, branch(12), RET, RET], PREVIOUS)
        self.assert_removed([movs, blne, branch(0), RET, RET], MODEL)  # BEQ reads only the Z that MOVS defined

    def test_carry_reads_the_decoder_does_not_list_are_accepted_only_by_v21(self):
        # The decoder lists no CPSR read for an RRX operand or offset, and TST/TEQ as writing all of CPSR.
        for label, tail in {'rrx r5, r0': [0xe1a05060, RET], 'ldr r5, [r4, r6, rrx]': [0xe7945066, RET],
                            'str r5, [r4, r6, rrx]': [0xe7845066, RET], 'cmp r0, r4, rrx; beq': [0xe1500064, branch(0), RET, RET],
                            'tst r0, #1; adc r4, r4, #0': [0xe3100001, 0xe2a44000, RET]}.items():
            with self.subTest(label):
                self.assert_removed(tail, PREVIOUS)
                self.assert_refused(tail, MODEL)

    def test_a_test_defines_what_it_tests_and_v22_stops_at_what_it_does_not(self):
        tst_bne = [0xe3100001, branch(1), RET, RET]
        tst_bgt = [0xe3100001, branch(12), RET, RET]
        self.assert_removed(tst_bne, PREVIOUS)
        self.assert_removed(tst_bne, MODEL)
        self.assert_removed(tst_bgt, PREVIOUS)  # v21 treats TST as defining all of NZCV
        self.assert_refused(tst_bgt, MODEL)  # TST never defines V
        self.assert_removed([0xe1b05000, branch(1), RET, RET], MODEL)  # movs; bne
        self.assert_refused([0xe1b05000, branch(1), RET, RET], PREVIOUS)

    def test_a_multiply_defines_n_and_z_and_nothing_else(self):
        muls = 0xe0140490  # muls r4, r0, r4: C and V are unchanged on ARMv5 and later
        for label, (cond, expected) in {'muls; beq': (0, True), 'muls; bne': (1, True), 'muls; bmi': (4, True), 'muls; bpl': (5, True),
                                        'muls; bcs': (2, False), 'muls; bvs': (6, False), 'muls; bge': (10, False),
                                        'muls; bgt': (12, False), 'muls; bhi': (8, False)}.items():
            tail = [muls, branch(cond), RET, RET]
            with self.subTest(label):
                if expected:
                    self.assert_removed(tail, MODEL)
                else:
                    self.assert_refused(tail, MODEL)
                self.assert_refused(tail, PREVIOUS)  # the decoder lists no flag write for a multiply: every older model refuses
        # The same multiply without the S bit defines nothing.
        self.assert_refused([0xe0040490, branch(0), RET, RET], MODEL)

    def test_a_carry_consumer_is_refused_whatever_follows(self):
        # ldrsb r0, [r0] is the removed getter; ldr r5, [r4, r6, rrx] shifts the carry the call left in.
        rrx_load = 0xe7945066
        for follower, label in ((0xe2505000, 'subs'), (0xe3500001, 'cmp')):
            with self.subTest(label):
                self.assert_refused([rrx_load, follower, branch(13), RET, RET], MODEL)
                self.assert_removed([follower, rrx_load, branch(13), RET, RET], MODEL)  # after the definition it is only a load

    def test_a_thumb_caller_is_never_proved(self):
        for model in (PREVIOUS, MODEL):
            with self.subTest(model=model):
                self.assert_refused([0xe2505000, branch(13), RET, RET], model, isa='thumb')


# -- T3: one authored direct object and the original image it is linked against ---------------------------------

def word(*values):
    return struct.pack('<' + 'I' * len(values), *values)


B_RELOC, BL_RELOC = 0xeafffffe, 0xebfffffe  # b / bl whose destination is a relocation against the retained destructor
WRITER = (0xe59f1004, 0xe5801000, RET)  # ldr r1, [pc, #4]; str r1, [r0]; bx lr (+ literal): the entry the proof reads
FLOW = (0xe92d4010, 0xe1a04000, BL_RELOC, 0xe1a00004, 0xe8bd8010)  # push {r4, lr}; mov r4, r0; bl D1; mov r0, r4; pop {r4, pc}
FN, TBL = base.BASE + 32, base.TABLE_AT
FOO_AT, RTTI_AT = base.BASE + 96, base.TABLE_AT + 0x20
ABI = '_ZTVN10__cxxabiv1'
OPTIONS = dict(swap=False, kept=WRITER, ap=8, image_ap=None, literal=True, dead=(B_RELOC,), dead_size=None, d2=False,
               layout=('D1', 'D0'), foo='null', rtti='null', d0=True, roots=None, bind=None, patches=(),
               text=(128, 128), calls=(), pmf=(), fde=None, tweak=None)


def vcall_record(entries):
    """The observed `.arm_vfe_vcallinfo` body of one function and the offset of each type pointer in it.

    A zero 16-byte header whose last word counts the entries; per virtually called type a zero pointer,
    the number n of bitmap words, the n words (bit k = virtual slot k from the address point) and two zeros.
    """
    record, at_types = [0, 0, 0, len(entries)], []
    for typ, bits in entries:
        used = max(1, (bits.bit_length() + 31) // 32)
        at_types.append((4 * len(record), typ))
        record += [0, used, *[(bits >> 32 * k) & 0xffffffff for k in range(used)], 0, 0]
    return word(*record), at_types


def global_record(entries):
    """The observed `.arm_vfe_global_vcallinfo` body: the slots an object's virtual member-function-pointer constants
    (`&C::f`) name. The entries of `vcall_record` after a zero 12-byte header whose last word counts them; no owner."""
    data, at_types = vcall_record(entries)
    return data[4:], [(at - 4, typ) for at, typ in at_types]


def callers(*functions, header=True, pmf=()):
    """A direct object with no vtable: one function per argument, whose call record lists (type name, slot bitmap)
    pairs; an empty argument has no record. `pmf` lists the entries of the object's member-function-pointer record.
    Its annotations are what a unit that only calls virtuals, or only takes pointers to them, carries."""
    sections, symbols, headers = {}, [], {}

    def section(name, data, executable=False):
        i = len(sections) + 1
        sections[i] = inplace.Section(i, name, data, len(data), False, executable, False, align=4)
        return sections[i]

    def symbol(name, size, kind, index, bind='STB_GLOBAL'):
        symbols.append(inplace.Symbol(name, 0, size, kind, bind, index))
        return symbols[-1]
    if header:
        headers[section('.arm_vfe_header', word(0)).index] = {'flags': 0}
    types = {}
    for n, entries in enumerate(functions):
        code = section(f'i.caller{n}', word(RET), True)
        code.mapping = [(0, '$a')]
        symbol(f'caller{n}', 4, 'STT_FUNC', code.index)
        if entries:
            data, at_types = vcall_record(entries)
            record = section(f'.arm_vfe_vcallinfo{code.name}', data)
            headers[record.index] = {'flags': 0}
            record.relocs.append(inplace.Reloc(0, inplace.R_ARM_ABS32, symbol(code.name, 0, 'STT_SECTION', code.index, 'STB_LOCAL')))
            for at, typ in at_types:
                types.setdefault(typ, symbol(typ, 0, 'STT_OBJECT', 'SHN_UNDEF'))
                record.relocs.append(inplace.Reloc(at, inplace.R_ARM_ABS32, types[typ]))
    if pmf:
        data, at_types = global_record(pmf)
        record = section('.arm_vfe_global_vcallinfo', data)
        headers[record.index] = {'flags': 0}
        for at, typ in at_types:
            types.setdefault(typ, symbol(typ, 0, 'STT_OBJECT', 'SHN_UNDEF'))
            record.relocs.append(inplace.Reloc(at, inplace.R_ARM_ABS32, types[typ]))
    payload = serialize_object(SimpleNamespace(sections=sections, symbols=symbols), headers=headers)
    return inplace.ObjectFile(Path('caller.o'), data=payload, input_kind='object', vfe_annotations=True)


def twig(**options):
    """Class Twig : Leaf. The retained destructor (D1, or D0 with `swap`) stores the address point at [r0]; the other
    one is absent from the image. Each option changes exactly the fact a control needs, and `tweak(parts)` edits the
    raw ELF pieces before they are serialized. No byte comes from the retail image.
    """
    unknown = set(options) - set(OPTIONS)
    assert not unknown, unknown
    o = SimpleNamespace(**(OPTIONS | options))
    sections, symbols, headers = {}, [], {}

    def section(name, data, executable=False, group=None):
        i = len(sections) + 1
        sections[i] = inplace.Section(i, name, data, len(data), False, executable, False, align=4, comdat=group)
        return sections[i]

    def symbol(name, size, kind, index, bind='STB_GLOBAL'):
        symbols.append(inplace.Symbol(name, 0, size, kind, bind, index))
        return symbols[-1]

    def edge(sec, off, sym, kind=inplace.R_ARM_ABS32):
        sec.relocs.append(inplace.Reloc(off, kind, sym))

    n, bn = '4Twig', '4Leaf'
    vt, d1, d0, d2, foo = '_ZTV' + n, f'_ZN{n}D1Ev', f'_ZN{n}D0Ev', f'_ZN{n}D2Ev', f'_ZN{n}3fooEv'
    kept_name, dead_name = (d0, d1) if o.swap else (d1, d0)
    names = [vt, '_ZTI' + n, '_ZTS' + n, '_ZTI' + bn, '_ZTS' + bn]
    external = o.rtti == 'external'  # the descriptors and their names are the original's: none is in this object
    owned = names[:1] if external else names
    groups = [section('.group.' + name, b'') for name in owned]
    header = section('.arm_vfe_header', word(0))
    headers[header.index] = {'flags': 0}
    cells = len(o.layout) + 2
    vfe = section('.arm_vfe_vtableinfo' + vt, word(0, cells, 2, 0, 1, 2, 0, 0, 0, 1, 0, 1, 2, 0), group=vt)
    headers[vfe.index] = {'flags': 0x200}
    datas = (bytes(4 * cells), word(8, 0, 0), n.encode() + b'\0', word(8, 0), bn.encode() + b'\0')
    objects = [section('.constdata_' + name, data, group=name) for name, data in zip(owned, datas)]
    ids = [symbol(name, sec.size, 'STT_OBJECT', sec.index) for name, sec in zip(owned, objects)]
    ids += [symbol(name, 0, 'STT_OBJECT', 'SHN_UNDEF') for name in names[len(owned):]]
    table, info, str_info, base_info, str_base = (*objects, *[None] * 4)[:5]
    for off, target in zip((0, 12, 28, 40), (ids[0], ids[1], ids[3], ids[1])):
        edge(vfe, off, target)
    abi = {}
    if not external:
        abi.update({tag: symbol(ABI + tag, 0, 'STT_OBJECT', 'SHN_UNDEF') for tag in ('20__si_class_type_infoE', '17__class_type_infoE')})
        for sec, tag, string in ((info, '20__si_class_type_infoE', ids[2]), (base_info, '17__class_type_infoE', ids[4])):
            edge(sec, 0, abi[tag])
            edge(sec, 4, string)
        edge(info, 8, ids[3])
    kept = section('i.' + kept_name, word(*o.kept, o.ap), True)
    kept.mapping = [(0, '$a'), (4 * len(o.kept), '$d')]
    live_fn = symbol(kept_name, 4 * len(o.kept), 'STT_FUNC', kept.index)
    if o.literal:
        edge(kept, 4 * len(o.kept), ids[0])
    dead = dead_fn = None
    if o.d0:
        dead = section('i.' + dead_name, word(*o.dead), True)
        dead.mapping = [(0, '$a')]
        dead_fn = symbol(dead_name, o.dead_size or 4 * len(o.dead), 'STT_FUNC', dead.index)
        for at, w in enumerate(o.dead):
            if w in (B_RELOC, BL_RELOC):
                edge(dead, 4 * at, live_fn, inplace.R_ARM_JUMP24 if w == B_RELOC else inplace.R_ARM_CALL)
    if o.d2:  # the D2 alias of whichever D1 exists
        symbol(d2, 0, 'STT_FUNC', (dead if o.swap else kept).index)
    edge(table, 4, ids[1])
    foo_fn = foo_sec = None
    if 'foo' in o.layout and o.foo in ('null', 'writer'):
        writer = o.foo == 'writer'
        foo_sec = section('i.' + foo, word(*o.kept, o.ap) if writer else word(0xe3a00007, RET), True)
        foo_sec.mapping = [(0, '$a')] + ([(4 * len(o.kept), '$d')] if writer else [])
        foo_fn = symbol(foo, 4 * len(o.kept) if writer else 8, 'STT_FUNC', foo_sec.index)
        if writer:
            edge(foo_sec, 4 * len(o.kept), ids[0])
    elif 'foo' in o.layout:  # live-bound, live-unbound and null-extern: an external function
        foo_fn = symbol(foo, 0, 'STT_FUNC', 'SHN_UNDEF')
    cell_symbols = {'D1': dead_fn if o.swap else live_fn, 'D0': live_fn if o.swap else dead_fn, 'foo': foo_fn}
    for at, cell in enumerate(o.layout):
        if cell_symbols[cell] is not None:
            edge(table, 8 + 4 * at, cell_symbols[cell])
    types = {sym.name: sym for sym in ids}
    for owner, entries in o.calls:
        sec = kept if owner == 'kept' else dead
        data, at_types = vcall_record(entries)
        rec = section('.arm_vfe_vcallinfo' + sec.name, data)
        headers[rec.index] = {'flags': 0}
        edge(rec, 0, symbol(sec.name, 0, 'STT_SECTION', sec.index, 'STB_LOCAL'))
        for at, typ in at_types:
            types.setdefault(typ, symbol(typ, 0, 'STT_OBJECT', 'SHN_UNDEF'))
            edge(rec, at, types[typ])
    if o.pmf:
        data, at_types = global_record(o.pmf)
        rec = section('.arm_vfe_global_vcallinfo', data)
        headers[rec.index] = {'flags': 0}
        for at, typ in at_types:
            types.setdefault(typ, symbol(typ, 0, 'STT_OBJECT', 'SHN_UNDEF'))
            edge(rec, at, types[typ])
    if o.fde is not None:
        frame = section('.debug_frame', word(8, 0xffffffff, 0, 12, 0, 0, o.fde))
        headers[frame.index] = {'flags': 0}
        edge(frame, 20, symbol(dead.name, 0, 'STT_SECTION', dead.index, 'STB_LOCAL'))
    parts = SimpleNamespace(
        section=section, symbol=symbol, edge=edge, sections=sections, symbols=symbols, headers=headers, options=o,
        table=table, info=info, str_info=str_info, base_info=base_info, str_base=str_base, vfe=vfe, header=header,
        groups=groups, ids=ids, kept=kept, dead=dead, live_fn=live_fn, dead_fn=dead_fn, foo_fn=foo_fn, foo_sec=foo_sec,
        names=dict(vt=vt, d1=d1, d0=d0, d2=d2, foo=foo), abi=abi,
        members={name: [sec.index, vfe.index] if sec is table else [sec.index] for sec, name in zip(objects, owned)},
        extra_groups=[])
    if o.tweak:
        o.tweak(parts)
    raw = SimpleNamespace(sections=sections, symbols=symbols)
    elf = ELFFile(io.BytesIO(serialize_object(raw, headers=headers)))
    indices = {s.name: i for i, s in enumerate(elf.get_section_by_name('.symtab').iter_symbols())}
    for grp, name, members in [*zip(groups, owned, map(parts.members.get, owned)), *parts.extra_groups]:
        data = word(1, *members)
        headers[grp.index] = {'type': 17, 'flags': 0, 'entsize': 4, 'size': len(data), 'data': data,
                              'link': elf.get_section_index('.symtab'), 'info': indices[name]}
    payload = serialize_object(raw, headers=headers)
    obj = inplace.ObjectFile(Path('twig.o'), data=payload, input_kind='object', vfe_annotations=True)
    mem = base.Memory()
    mem.code, mem.bss = mem.mem, (0x200000, 0x201000)
    mem.layout = SimpleNamespace(text=SimpleNamespace(address=base.BASE, size=o.text[0], mapped_size=o.text[1]),
                                 rodata=SimpleNamespace(address=TBL, size=0x100), file_offset=lambda a: a - base.BASE)
    funcs = {FN: {'address': FN, 'kind': 'function', 'isa': 'arm', 'size': 4 * len(o.kept) + 4,
                  'code_ranges': [(FN, FN + 4 * len(o.kept))]}}
    bound = {vt: {'address': TBL}, kept_name: {'address': FN}}
    mem.write(FN, word(*o.kept, TBL + (o.ap if o.image_ap is None else o.image_ap)))
    if o.rtti in ('live', 'external'):
        bound['_ZTI' + n] = {'address': RTTI_AT}
    elif o.rtti == 'wrong':
        bound['_ZTI' + n] = {'address': RTTI_AT + 0x10}
    image = [0, 0 if o.rtti == 'null' else RTTI_AT]
    for cell in o.layout:
        if cell == 'foo':
            image.append(FOO_AT if o.foo in ('live-bound', 'live-unbound', 'writer') else 0)
        else:
            image.append(FN if (cell == 'D0') == o.swap else 0)
    mem.write(TBL, word(*image))
    if 'foo' in o.layout and o.foo in ('live-bound', 'live-unbound', 'writer'):
        funcs[FOO_AT] = {'address': FOO_AT, 'kind': 'function', 'isa': 'arm', 'size': 16, 'code_ranges': [(FOO_AT, FOO_AT + 12)]}
        mem.write(FOO_AT, word(*o.kept, TBL + o.ap))
        if o.foo != 'live-unbound':
            bound[foo] = {'address': FOO_AT}
    for address, data in o.patches:
        mem.write(address, data)
    resolver = inplace.Resolver(funcs, bound | (o.bind or {}))
    linker = inplace.InPlaceLinker(mem, funcs, resolver, mem.bss, MODEL, retention_roots=o.roots or {})
    return SimpleNamespace(obj=obj, linker=linker, mem=mem, parts=parts, funcs=funcs, payload=payload)


def staged(fx, explicit=None):
    """The proof alone, with its input prepared as InPlaceLinker.link prepares it but without the outer scope check."""
    obj = fx.obj.resolve_definitions(nonallocated_comdat_signatures=fx.linker.model.nonallocated_comdat_signatures)
    fx.linker._retained_sections = fx.linker._retention_sections(obj)
    return vfe.stage(fx.linker, obj, explicit or {})


class PortableT3Test(unittest.TestCase):
    """Independent ELF and memory fixture: the core rule runs without armcc or game files."""

    def build(self, setup=None, **options):
        fx = twig(**options)
        if setup:
            setup(fx)
        return fx

    def accepts(self, setup=None, **options):
        fx = self.build(setup, **options)
        linked = fx.linker.link(fx.obj)
        action, = fx.linker.t3_members
        return fx, linked, action

    def refuses(self, regex, setup=None, **options):
        fx = self.build(setup, **options)
        with self.assertRaisesRegex(inplace.LinkError, regex):
            fx.linker.link(fx.obj)
        self.assertEqual(fx.linker.t3_members, [])
        return fx

    def assert_refusals(self, cases):
        for label, regex, options in cases:
            with self.subTest(label):
                self.refuses(regex, **options)

    def assert_proof_refusals(self, cases):
        """For conditions the linker's cheap dispatch or namespace check would otherwise answer first."""
        for label, regex, options in cases:
            with self.subTest(label), self.assertRaisesRegex(inplace.LinkError, regex):
                setup = options.pop('setup', None)
                staged(self.build(setup, **options))

    def test_exact_witness_and_negative_controls_without_owned_assets(self):
        fx, linked, a = self.accepts()
        self.assertEqual(a['zeroed_offsets'], [4, 12])
        self.assertEqual({r['section'] for r in a['rtti_sections']}, {
            '.constdata_' + tag + name for tag in ('_ZTI', '_ZTS') for name in ('4Twig', '4Leaf')})
        self.assertEqual(linked[a['table_section']][1], fx.linker.image.read(TBL, 16))

        def swapped(fx):
            cells = {r.offset: r for r in fx.parts.table.relocs}
            cells[8].symbol, cells[12].symbol = cells[12].symbol, cells[8].symbol
        self.assert_refusals([
            ('extra allocated reference', 'another allocated reference',
             dict(tweak=lambda p: p.edge(p.section('.unrelated', word(0)), 0, p.dead_fn))),
            ('missing base type', 'base-type annotation',
             dict(tweak=lambda p: setattr(p.info.relocs[2], 'symbol', p.symbol('_ZTI5Other', 0, 'STT_OBJECT', 'SHN_UNDEF')))),
            ('relocation targets swapped', 'nonadjacent D1/D0', dict(tweak=lambda p: swapped(SimpleNamespace(parts=p)))),
            ('D0 first in the table', 'nonadjacent D1/D0', dict(layout=('D0', 'D1'))),
        ])

    def test_possible_branchnop_is_an_absence_veto(self):
        fx = self.build()
        fx.linker.image.write(base.BASE + 28, word(0xe1a00000))
        with self.assertRaisesRegex(inplace.LinkError, 'possible retained placement'):
            fx.linker.link(fx.obj)

    def test_forms_the_proof_accepts(self):
        # A realistic deleting destructor (several instructions around the call) takes the fixed-word search.
        fx, _, a = self.accepts(dead=FLOW)
        self.assertEqual((a['absence']['fixed_words'], a['absence']['bound_tail_fields']), (4, 0))
        # The inverse pair: the complete destructor is the absent one, with its D2 alias.
        fx, _, a = self.accepts(swap=True, d2=True)
        self.assertEqual((a['symbols'], a['slot_offset'], a['slot_index'], a['zeroed_offsets']),
                         (['_ZN4TwigD1Ev', '_ZN4TwigD2Ev'], 8, 0, [4, 8]))
        # Another virtual that is bound, catalogued and live does not matter.
        fx, _, a = self.accepts(layout=('D1', 'D0', 'foo'), foo='live-bound')
        self.assertEqual((a['slot_offset'], a['zeroed_offsets']), (12, [4, 12]))
        # A live header must be independently bound; nothing of the RTTI is then erased.
        _, (action,) = staged(self.build(rtti='live'))
        self.assertEqual((action['zeroed_offsets'], action['rtti_sections']), ([12], []))
        # The store may be post-indexed, follow a prologue, or use another register.
        for kept in ((0xe59f1004, 0xe4801000, RET), (0xe92d4010, 0xe59f1004, 0xe5801000, 0xe8bd8010),
                     (0xe59f2004, 0xe5802000, RET), (0xe59f1008, 0xe3a03001, 0xe5801000, RET)):
            with self.subTest(kept=kept):
                self.accepts(kept=kept)

    def test_admission_needs_one_direct_object_and_no_override(self):
        fx = self.build()
        with self.assertRaisesRegex(inplace.LinkError, 'no explicit address overrides'):
            fx.linker.link(fx.obj, {'_ZN4TwigD1Ev': FN})
        # The proof's own conjuncts; InPlaceLinker's outer scope check refuses the same inputs earlier.
        origin = inplace.ObjectOrigin('other.o', 'object')
        archive = inplace.ObjectOrigin('x.a', 'archive_member')
        for label, edit in {
            'combined input': lambda o: setattr(o, 'combination_depth', 1),
            'archive member that is its own only input': lambda o: [setattr(o, 'origin', archive), setattr(o, 'input_origins', (archive,))],
            'not one origin': lambda o: setattr(o, 'input_origins', (o.origin, origin)),
            'archive member': lambda o: setattr(o, 'origin', inplace.ObjectOrigin('x.a', 'archive_member')),
            'no origin': lambda o: setattr(o, 'origin', None),
        }.items():
            with self.subTest(label), self.assertRaisesRegex(inplace.LinkError, 'single attested direct object'):
                fx = self.build()
                obj = fx.obj.resolve_definitions(nonallocated_comdat_signatures=True)
                edit(obj)
                fx.linker._retained_sections = fx.linker._retention_sections(obj)
                vfe.stage(fx.linker, obj, {})
        for label, edit in {
            'group issue': lambda o: setattr(o, 'group_issues', [('x', 'y')]),
            'symbol table issue': lambda o: setattr(o, 'symbol_table_issues', ('x',)),
            'section count': lambda o: setattr(o, 'input_section_count', o.input_section_count + 1),
            'foreign section origin': lambda o: o.section_origins.__setitem__(1, origin),
            'unknown symbol origin': lambda o: o.symbol_origins.pop(id(o.symbols[-1])),
        }.items():
            with self.subTest(label), self.assertRaisesRegex(inplace.LinkError, 'incomplete direct-object provenance'):
                fx = self.build()
                obj = fx.obj.resolve_definitions(nonallocated_comdat_signatures=True)
                edit(obj)
                fx.linker._retained_sections = fx.linker._retention_sections(obj)
                vfe.stage(fx.linker, obj, {})

    # -- the identity of each object the proof leans on ---------------------------------------------------

    def test_each_owner_is_one_independent_whole_object(self):
        d1, d2 = '_ZN4TwigD1Ev', '_ZN4TwigD2Ev'
        object_alias = lambda p: p.symbol('alias', 0, 'STT_OBJECT', p.table.index, 'STB_LOCAL')

        def header(section, **fields):
            return lambda p: p.headers.setdefault(getattr(p, section).index, {}).update(fields)

        def edit(section, **fields):
            return lambda p: [setattr(getattr(p, section), k, v) for k, v in fields.items()]

        def both(*edits):
            return lambda p: [e(p) for e in edits]

        def local(name, kind, value=0, size=0, bind='STB_LOCAL'):  # a symbol in the absent function's section (None: named like it)
            def tweak(p):
                sym = p.symbol(p.dead.name if name is None else name, 0, kind, p.dead.index, bind)
                sym.value, sym.size = value, size
            return tweak
        independent, alias = 'independent symbol or alias', 'unrecognized section alias'
        rooted, flags, owns = 'rooted or unmodelled section', 'unsupported section flags or metadata', 'does not own entire section'
        sole = 'not a sole A32 function'
        self.assert_refusals([
            ('table with protected visibility', independent, dict(tweak=lambda p: setattr(p.ids[0], 'visibility', 'STV_PROTECTED'))),
            ('retained destructor with protected visibility', independent, dict(tweak=lambda p: setattr(p.live_fn, 'visibility', 'STV_PROTECTED'))),
            ('local alias inside the table', alias, dict(tweak=object_alias)),
            ('unnamed global alias inside the retained destructor', alias,
             dict(tweak=lambda p: p.symbol('alias', 0, 'STT_FUNC', p.kept.index))),
            ('writable table', rooted, dict(tweak=edit('table', writable=True))),
            ('table with an entry size', rooted, dict(tweak=edit('table', entsize=4))),
            ('rooted table', rooted, dict(roots={'.constdata__ZTV4Twig': 'KEEP'})),
            ('rooted retained destructor', rooted, dict(roots={'i._ZN4TwigD1Ev': 'KEEP'})),
            ('rooted absent destructor', rooted, dict(roots={'i._ZN4TwigD0Ev': 'KEEP'})),
            ('table aligned to 3', flags, dict(tweak=edit('table', align=3))),
            ('table with a load address', flags, dict(tweak=header('table', address=0x1000))),
            ('executable table', owns, dict(tweak=edit('table', executable=True))),
            ('function section with another name', sole, dict(tweak=edit('kept', name='.text'))),
            ('data mapping at the wrong offset', sole, dict(tweak=edit('kept', mapping=[(0, '$a'), (8, '$d')]))),
            ('shorter symbol without a data mapping', sole, dict(tweak=edit('kept', mapping=[(0, '$a')]))),
            ('sized alias', sole, dict(d2=True, tweak=lambda p: setattr(p.symbols[-1], 'size', 4))),
            ('function section aligned to 2', sole, dict(tweak=edit('kept', align=2))),
            ('non-executable function section', sole, dict(tweak=edit('kept', executable=False))),
            ('function size not a multiple of 4', 'invalid mapping-symbol metadata',
             dict(tweak=both(lambda p: setattr(p.live_fn, 'size', 10), edit('kept', mapping=[(0, '$a'), (10, '$d')])))),
            ('local object named like its section', alias, dict(tweak=local(None, 'STT_OBJECT'))),
            ('local section symbol of another name', alias, dict(tweak=local('other', 'STT_SECTION'))),
            ('local section symbol at an offset', alias, dict(dead=FLOW, tweak=local(None, 'STT_SECTION', value=4))),
            ('local section symbol of part of the section', alias, dict(tweak=local(None, 'STT_SECTION', size=2))),
            ('local function named like a mapping symbol', alias, dict(tweak=local('$a', 'STT_FUNC'))),
            ('mapping symbol with a size', alias, dict(tweak=local('$a', 'STT_NOTYPE', size=4))),
            ('local label that is not a mapping symbol', alias, dict(tweak=local('label', 'STT_NOTYPE'))),
            ('D2 alias of another kind', alias, dict(d2=True, tweak=lambda p: setattr(p.symbols[-1], 'kind', 'STT_OBJECT'))),
            ('local D2 alias', alias, dict(d2=True, tweak=lambda p: setattr(p.symbols[-1], 'bind', 'STB_LOCAL'))),
            ('D2 alias of the retained deleting destructor', alias,
             dict(swap=True, tweak=lambda p: p.symbol(d2, 0, 'STT_FUNC', p.kept.index))),
            ('D2 alias of the absent deleting destructor', alias, dict(tweak=lambda p: p.symbol(d2, 0, 'STT_FUNC', p.dead.index))),
            ('table of another section type', rooted, dict(tweak=header('table', type=7))),
            ('table ordered after another section', rooted,
             dict(tweak=lambda p: p.headers.setdefault(p.table.index, {}).update(flags=2 | 0x200 | 0x80, link=p.kept.index))),
            ('mergeable table', flags, dict(tweak=header('table', flags=2 | 0x200 | 0x10))),
            ('global symbol named like a mapping symbol', alias, dict(tweak=local('$a', 'STT_NOTYPE', bind='STB_GLOBAL'))),
        ])
        self.assert_proof_refusals([
            ('table symbol not at its start', independent,
             dict(tweak=lambda p: [setattr(p.ids[0], 'value', 4), setattr(p.ids[0], 'size', 12)])),
            ('symbol shorter than the table', owns, dict(tweak=lambda p: setattr(p.ids[0], 'size', 12))),
        ])

    # -- the destructor pair, every other slot and the vptr installation ---------------------------------

    def test_the_pair_and_every_other_slot_are_identified_independently(self):
        pair = 'wrong class or nonadjacent D1/D0 pair'
        agree = 'live destructor does not agree with its independently bound ordinary ARM entry'
        d1, d0, foo = '_ZN4TwigD1Ev', '_ZN4TwigD0Ev', '_ZN4Twig3fooEv'

        def twice_d0(p):  # a second deleting-destructor cell, in an otherwise null slot
            p.table.relocs[-1].symbol = p.dead_fn

        def both_live(fx):  # the absent destructor is also live (and bound), with another null slot elsewhere
            fx.funcs[FOO_AT] = {'address': FOO_AT, 'kind': 'function', 'isa': 'arm', 'size': 16,
                                'code_ranges': [(FOO_AT, FOO_AT + 12)]}
            fx.linker.resolver.call_targets[FOO_AT] = 'arm'
            fx.linker.resolver.names[d0] = {'address': FOO_AT}

        def row(**fields):
            return lambda fx: fx.funcs[FN].update(fields)

        def rebind(name, address):
            return lambda fx: fx.linker.resolver.names.__setitem__(name, {'address': address})
        self.assert_refusals([
            ('absent destructor of another class', pair, dict(tweak=lambda p: setattr(p.dead_fn, 'name', '_ZN5OtherD0Ev'))),
            ('deleting destructor in the type-information cell', pair,
             dict(tweak=lambda p: [setattr(p.table.relocs[0], 'symbol', p.dead_fn), setattr(p.table.relocs[-1], 'symbol', p.live_fn)])),
            ('two deleting-destructor cells', pair, dict(layout=('D1', 'D0', 'foo'), tweak=twice_d0)),
            ('a live virtual between the pair', pair, dict(layout=('foo', 'D0', 'D1'), foo='writer')),
            ('both destructors live', 'need one live and one absent destructor slot',
             dict(layout=('D1', 'D0', 'foo'), setup=both_live, patches=((TBL + 12, word(FOO_AT)),))),
            ('retained destructor not defined here', agree, dict(tweak=lambda p: setattr(p.live_fn, 'shndx', 'SHN_UNDEF'))),
            ('retained destructor unbound', agree, dict(setup=lambda fx: fx.linker.resolver.names.pop(d1))),
            ('retained destructor bound elsewhere', agree, dict(setup=rebind(d1, FN + 0x40))),
            ('retained destructor not catalogued', agree, dict(setup=lambda fx: fx.linker.functions.pop(FN))),
            ('retained destructor is Thumb', agree, dict(setup=row(isa='thumb'))),
            ('retained destructor is not a function', agree, dict(setup=row(kind='literal pool'))),
            ('retained destructor extent differs from the catalogue', 'not a complete independent ARM section', dict(setup=row(size=20))),
            ('live virtual unbound', 'has no agreeing independent binding',
             dict(layout=('D1', 'D0', 'foo'), foo='live-unbound')),
            ('live virtual bound elsewhere', 'has no agreeing independent binding',
             dict(layout=('D1', 'D0', 'foo'), foo='live-bound', setup=rebind(foo, FOO_AT + 4))),
            ('live virtual not a call target', 'has no agreeing independent binding',
             dict(layout=('D1', 'D0', 'foo'), foo='live-bound', setup=lambda fx: fx.linker.resolver.call_targets.pop(FOO_AT))),
            ('live virtual is Thumb', 'has no agreeing independent binding',
             dict(layout=('D1', 'D0', 'foo'), foo='live-bound',
                  setup=lambda fx: fx.linker.resolver.call_targets.__setitem__(FOO_AT, 'thumb'))),
            ('absent destructor bound by a names overlay', 'is bound or not defined in this unit', dict(bind={d0: {'address': FOO_AT}})),
            ('null virtual defined elsewhere', 'is bound or not defined in this unit', dict(layout=('D1', 'D0', 'foo'), foo='null-extern')),
            ('null virtual not a function', 'is bound or not defined in this unit',
             dict(layout=('D1', 'D0', 'foo'), tweak=lambda p: setattr(p.foo_fn, 'kind', 'STT_OBJECT'))),
            ('a second absent virtual', 'additional unidentified null virtual slots', dict(layout=('D1', 'D0', 'foo'))),
            ('alias of the absent destructor bound', 'target is shared, catalogued or address-bound',
             dict(swap=True, d2=True, bind={'_ZN4TwigD2Ev': {'address': FOO_AT}})),
            ('absent destructor named by the catalogue', 'target is shared, catalogued or address-bound',
             dict(setup=lambda fx: fx.funcs.__setitem__(FOO_AT, {'address': FOO_AT, 'kind': 'function', 'isa': 'arm', 'size': 4,
                                                                 'symbol': d0, 'code_ranges': [(FOO_AT, FOO_AT + 4)]}))),
            ('absent destructor with trailing data past its mapping', 'unsupported function mapping',
             dict(tweak=lambda p: [setattr(p.dead, 'data', word(B_RELOC) + bytes(2)), setattr(p.dead, 'size', 6),
                                   setattr(p.dead, 'mapping', [(0, '$a'), (4, '$d')])])),
        ])

    def test_the_retained_destructor_must_install_the_address_point_at_this(self):
        writer = 'retained destructor lacks supported literal-to-receiver vptr store'
        ldr, ldr_r2, mov_r0_r2, mov_r1_r2 = 0xe59f1004, 0xe59f2004, 0xe1a00002, 0xe1a01002
        str_r1, str_r1_4, str_r1_pre, str_r1_reg = 0xe5801000, 0xe5801004, 0xe5a01000, 0xe7801002

        def unaligned_literal(p):  # ldr r1, [pc, #5] reads table+8 at +13, one byte into the data
            p.kept.data, p.kept.size = word(0xe59f1005, str_r1, RET) + bytes(1) + word(8) + bytes(3), 20
            p.kept.relocs[0].offset = 13
        self.assert_refusals([
            ('no store at all', writer, dict(kept=(0xe1a00000, 0xe1a00000, RET))),
            ('stored after r0 was replaced', writer, dict(kept=(ldr, mov_r0_r2, str_r1))),
            ('stored at receiver +4', writer, dict(kept=(ldr, str_r1_4, RET))),
            ('tracked register clobbered first', writer, dict(kept=(ldr, mov_r1_r2, str_r1))),
            ('conditional load', writer, dict(kept=(0x159f1004, str_r1, RET))),
            ('conditional store', writer, dict(kept=(ldr, 0x15801000, RET))),
            ('pre-indexed writeback store', writer, dict(kept=(ldr, str_r1_pre, RET))),
            ('register-offset store', writer, dict(kept=(ldr, str_r1_reg, RET))),
            ('stored through another register', writer, dict(kept=(ldr, 0xe5821000, RET))),  # str r1, [r2]
            ('stored on the stack', writer, dict(kept=(ldr, 0xe58d1000, RET))),  # str r1, [sp]
            ('post-indexed store through another register', writer, dict(kept=(ldr, 0xe4821004, RET))),  # str r1, [r2], #4
            ('stored through a copy of the receiver', writer, dict(kept=(0xe1a04000, 0xe59f1000, 0xe5841000))),  # mov r4, r0; ..; str r1, [r4]
            ('load of a non-literal word', writer, dict(kept=(0xe59f1008, str_r1, RET))),
            ('an instruction the proof does not model first', writer, dict(kept=(0xe2822001, 0xe59f1000, str_r1))),
            ('literal without a relocation', writer, dict(literal=False)),
            ('literal is table+12', writer, dict(ap=12)),
            ('the original holds another literal', writer, dict(image_ap=12)),
            ('the candidate literal is another address', writer, dict(ap=12, image_ap=8)),
            ('a conditional instruction before the store', writer, dict(kept=(0xe59f1008, 0x11a05006, str_r1, RET))),
            ('a literal in instruction space', writer,
             dict(tweak=lambda p: [setattr(p.kept, 'mapping', [(0, '$a')]), setattr(p.live_fn, 'size', 16)])),
            ('a literal against another name bound at the table', writer,
             dict(tweak=lambda p: setattr(p.kept.relocs[0], 'symbol', p.symbol('_ZTValias', 0, 'STT_OBJECT', 'SHN_UNDEF')),
                  bind={'_ZTValias': {'address': TBL}})),
            ('a load with a negative offset', writer, dict(kept=(0xe51f1004, str_r1, RET))),
            ('an immediate move is not a load', writer, dict(kept=(0xe3a01004, str_r1, RET))),
            ('a load from another base register', writer, dict(kept=(0xe5921004, str_r1, RET))),
            ('a return before the store', writer, dict(kept=(0xe59f1008, 0xe1a0f00e, str_r1, RET))),
            ('a load of PC before the store', writer, dict(kept=(0xe59f1008, 0xe59ff000, str_r1, RET))),
            ('a relocated word in instruction space', writer,
             dict(kept=(0xe59f1000, str_r1, 8, RET), tweak=lambda p: p.edge(p.kept, 8, p.ids[0]), patches=((FN + 8, word(TBL + 8)),))),
            ('a literal relocation of another type', writer, dict(tweak=lambda p: setattr(p.kept.relocs[0], 'type', 3))),
            ('an unaligned literal', writer, dict(kept=(0xe59f1005, str_r1, RET), tweak=unaligned_literal,
                                                  patches=((FN, word(0xe59f1005, str_r1, RET) + bytes(1) + word(TBL + 8) + bytes(3)),),
                                                  setup=lambda fx: fx.funcs[FN].update(size=20))),
        ])
        self.accepts(kept=(0xe59f1008, 0xe1a05006, str_r1, RET))  # the same without the condition
        # The entry's own range is read wherever the catalogue lists it.
        self.accepts(setup=lambda fx: fx.funcs[FN].update(code_ranges=[(FN + 0x40, FN + 0x44), (FN, FN + 12)]))

    # -- no instance of the absent body can exist anywhere in the executable mapping --------------------------

    def test_absence_covers_every_aligned_placement_of_a_realistic_body(self):
        def body(at, last=0xe8bd8010):  # the body placed at `at`, its call to the retained destructor resolved
            return word(FLOW[0], FLOW[1], 0xeb000000 | (((FN - (at + 16)) // 4) & 0xffffff), FLOW[3], last)
        placed = lambda at, last=0xe8bd8010: dict(dead=FLOW, patches=((at, body(at, last)),))
        padding = dict(placed(base.BASE + 100), text=(96, 128))
        for label, options in {'at 4 mod 8': placed(base.BASE + 4), 'at 0 mod 8': placed(base.BASE + 8),
                               'far from any function': placed(base.BASE + 64), 'in the page padding': padding,
                               'at the first word of the mapping': placed(base.BASE),
                               'ending at the end of the text': placed(base.BASE + 108),
                               'ending at the end of the page padding': dict(placed(base.BASE + 108), text=(96, 128))}.items():
            with self.subTest(label):
                self.refuses('possible retained placement', **options)
        # One different fixed word, or a halfword offset, is not a copy of this body.
        for label, options in {'changed word': placed(base.BASE + 64, 0xe8bd8030), 'halfword offset': placed(base.BASE + 66),
                               'padding without the mapping': dict(placed(base.BASE + 100, 0xe8bd8030), text=(96, 128)),
                               'running past the mapping': dict(placed(base.BASE + 120), text=(96, 128))}.items():
            with self.subTest(label):
                self.accepts(**options)

    def test_a_tail_branch_is_compared_by_its_destination_only(self):
        branch_to_kept = lambda at: word(0xea000000 | (((FN - (at + 8)) // 4) & 0xffffff))
        for at, text in ((base.BASE + 64, (128, 128)), (base.BASE, (128, 128)), (base.BASE + 124, (96, 128)), (base.BASE + 124, (128, 128))):
            with self.subTest(at=at - base.BASE, text=text):  # anywhere, including the first and the last word of the mapping
                self.refuses('possible retained placement', text=text, patches=((at, branch_to_kept(at)),))
        self.accepts(patches=((base.BASE + 64, word(0xea000000)),))  # a branch elsewhere
        self.accepts(patches=((base.BASE + 64, word(0xe1a00000)),))  # a NOP that is not a branch to the next word
        self.refuses('possible retained placement', patches=((FN - 4, word(0xe1a00000)),))  # the linker's branch-to-next NOP

    def test_every_other_placement_dependent_word_matches_any_value(self):
        # Only a plain zero-addend B to the witness, among the instructions, is compared by destination.
        head = (0xe1a01001, 0xe1a02002)
        copy = lambda *tail: ((base.BASE + 64, word(*head, *tail)),)
        placed = 'possible retained placement'
        self.assert_refusals([
            ('a tail branch to another bound function', placed,
             dict(layout=('D1', 'D0', 'foo'), foo='live-bound', dead=(*head, B_RELOC),
                  tweak=lambda p: setattr(p.dead.relocs[0], 'symbol', p.foo_fn), patches=copy(0x12345678))),
            ('a tail branch with an addend', placed,
             dict(dead=(*head, 0xea000001), tweak=lambda p: p.edge(p.dead, 8, p.live_fn, inplace.R_ARM_JUMP24),
                  patches=copy(0x12345678))),
            ('an absolute relocation of a branch-shaped word', placed,
             dict(dead=(*head, B_RELOC), tweak=lambda p: setattr(p.dead.relocs[0], 'type', inplace.R_ARM_ABS32),
                  patches=copy(0x12345678))),
            ('a branch-shaped word after the instructions', placed,
             dict(dead=(*head, RET, B_RELOC), dead_size=12, tweak=lambda p: setattr(p.dead, 'mapping', [(0, '$a'), (12, '$d')]),
                  patches=copy(RET, 0x12345678))),
            ('a PC-relative instruction', placed,
             dict(dead=(0xe1a01001, 0xe28f0004, 0xe1a03003, RET), patches=((base.BASE + 64, word(0xe1a01001, 0xe28f0008, 0xe1a03003, RET)),))),
        ])

    def test_a_relocated_word_of_the_absent_body_matches_any_value(self):
        body = (0xe1a01001, 0xe1a02002, 0xe1a03003, RET)  # the first word is filled in by a relocation
        copy_at = lambda value: ((base.BASE + 64, word(value, *body[1:])),)
        for value in (0x99999999, 0x12345678):
            with self.subTest(hex(value)):
                self.refuses('possible retained placement', dead=body, patches=copy_at(value),
                             tweak=lambda p: p.edge(p.dead, 0, p.live_fn))
        self.accepts(dead=body, patches=((base.BASE + 64, word(0x99999999, 0xe1a02002, 0xe1a03004, RET)),),  # one fixed word differs
                     tweak=lambda p: p.edge(p.dead, 0, p.live_fn))

    def test_branches_and_calls_of_the_absent_body_match_any_word(self):
        # Neither a return nor a register call is compared: another compilation may differ exactly there.
        for label, (body, copy) in {
            'a return': ((0xe1a01001, 0xe1a02002, 0xe1a03003, RET), (0xe1a01001, 0xe1a02002, 0xe1a03003, 0xe1a0f00e)),
            'a register call': ((0xe1a01001, 0xe1a02002, 0xe12fff33, RET), (0xe1a01001, 0xe1a02002, 0xe12fff34, 0xe1a00000)),
        }.items():
            with self.subTest(label):
                self.refuses('possible retained placement', dead=body, patches=((base.BASE + 64, word(*copy)),))
                self.accepts(dead=body, patches=((base.BASE + 64, word(0xe1a01001, 0xe1a02003, *copy[2:])),))

    def test_every_relocation_of_the_absent_body_is_understood(self):
        def reloc(**fields):
            return lambda p: [setattr(p.dead.relocs[0], k, v) for k, v in fields.items()]
        self.assert_refusals([
            ('unaligned relocation', 'unaligned code relocation', dict(dead=FLOW, tweak=lambda p: p.edge(p.dead, 2, p.live_fn))),
            ('relocation past the section', 'unaligned code relocation',
             dict(tweak=lambda p: p.edge(p.dead, 4, p.live_fn, inplace.R_ARM_JUMP24))),
            ('two relocations at one offset', 'unaligned code relocation',
             dict(tweak=lambda p: p.edge(p.dead, 0, p.live_fn, inplace.R_ARM_JUMP24))),
            ('an unmodeled relocation type', 'unmodelled code relocation', dict(tweak=reloc(type=inplace.R_ARM_PREL31))),
            ('an undecodable instruction', 'undecodable function prefix', dict(dead=(0xe6000010,))),
        ])

    # -- the header type information and its closure ----------------------------------------------------

    def test_the_header_and_its_type_closure_are_proved_or_independently_bound(self):
        closure = 'missing, bound, or cyclic RTTI closure'

        def as_subclass(p):  # Leaf becomes an si_class whose base is Twig: a cycle
            p.base_info.data, p.base_info.size, p.ids[3].size = word(8, 0, 0), 12, 12
            p.base_info.relocs[0].symbol = p.abi['20__si_class_type_infoE']
            p.edge(p.base_info, 8, p.ids[1])

        def group_with_extra(p):
            extra = p.section('.extra', word(0), group='_ZTI4Leaf')
            p.headers[extra.index] = {'flags': 2 | 0x200}
            p.members['_ZTI4Leaf'].append(extra.index)

        def rename(section, name):
            return lambda p: setattr(getattr(p, section), 'name', name)

        def four_words(p):  # a descriptor of another layout
            p.base_info.data, p.base_info.size, p.ids[3].size = word(8, 0, 0, 0), 16, 16
            p.base_info.relocs[0].symbol = p.abi['20__si_class_type_infoE']
            p.edge(p.base_info, 8, p.ids[1])
            p.edge(p.base_info, 12, p.ids[2])

        def without_base(p):  # Twig described as a class with no base, although its table record names one
            p.info.data, p.info.size, p.ids[1].size = word(8, 0), 8, 8
            p.info.relocs.pop(2)
            p.info.relocs[0].symbol = p.abi['17__class_type_infoE']

        def external_base(p):  # the base descriptor belongs to another unit, and the table record agrees
            other = p.symbol('_ZTI5Other', 0, 'STT_OBJECT', 'SHN_UNDEF')
            p.info.relocs[2].symbol = other
            next(r for r in p.vfe.relocs if r.offset == 28).symbol = other

        def retarget(section, index, symbol):
            return lambda p: setattr(getattr(p, section).relocs[index], 'symbol', symbol(p))
        self.assert_refusals([
            ('live header that is not bound', 'live RTTI is not independently bound', dict(rtti='unbound')),
            ('live header bound elsewhere', 'live RTTI is not independently bound', dict(rtti='wrong')),
            ('header names another type', 'wrong header RTTI identity', dict(tweak=retarget('table', 0, lambda p: p.ids[3]))),
            ('class name bound', closure, dict(bind={'_ZTS4Twig': {'address': base.BASE + 100}})),
            ('base descriptor bound', closure, dict(bind={'_ZTI4Leaf': {'address': base.BASE + 100}})),
            ('cyclic descriptors', closure, dict(tweak=as_subclass)),
            ('descriptor group shared with another section', 'nonexclusive RTTI COMDAT', dict(tweak=group_with_extra)),
            ('descriptor section renamed', 'nonexclusive RTTI COMDAT', dict(tweak=rename('base_info', '.rodata'))),
            ('type name with other contents', 'unknown contents', dict(tweak=lambda p: setattr(p.str_info, 'data', b'4Twiz\0'))),
            ('type name with a relocation', 'unknown contents', dict(tweak=lambda p: p.edge(p.str_info, 0, p.ids[0]))),
            ('descriptor of an unsupported size', 'unsupported RTTI shape', dict(tweak=lambda p: [
                setattr(p.base_info, 'data', word(8, 0, 0, 0)), setattr(p.base_info, 'size', 16), setattr(p.ids[3], 'size', 16)])),
            ('descriptor with another vptr addend', 'unsupported RTTI shape',
             dict(tweak=lambda p: setattr(p.base_info, 'data', word(12, 0)))),
            ('descriptor of another ABI class', 'RTTI ABI, addend or name mismatch',
             dict(tweak=retarget('info', 0, lambda p: p.abi['17__class_type_infoE']))),
            ('descriptor naming another type', 'RTTI ABI, addend or name mismatch',
             dict(tweak=retarget('info', 1, lambda p: p.ids[4]))),
            ('descriptor with a vptr offset', 'RTTI ABI, addend or name mismatch',
             dict(tweak=lambda p: setattr(p.abi['20__si_class_type_infoE'], 'value', 4))),
            ('base that is not a type descriptor', 'RTTI base not typeinfo', dict(tweak=lambda p: [
                setattr(p.base_info, 'data', word(8, 0, 0)), setattr(p.base_info, 'size', 12), setattr(p.ids[3], 'size', 12),
                setattr(p.base_info.relocs[0], 'symbol', p.abi['20__si_class_type_infoE']),
                p.edge(p.base_info, 8, p.ids[2])])),
            ('a type name already in the image', 'RTTI name has original placement', dict(patches=((TBL + 0x80, b'4Leaf\0'),))),
            ('descriptor of four relocated words', 'unsupported RTTI shape', dict(tweak=four_words)),
            ('descriptor without its base relocation', 'unsupported RTTI shape', dict(tweak=lambda p: p.info.relocs.pop(2))),
            ('descriptor relocation of another type', 'unsupported RTTI shape',
             dict(tweak=lambda p: setattr(p.base_info.relocs[0], 'type', inplace.R_ARM_PREL31))),
            ('class descriptor without a base', 'base-type annotation', dict(tweak=without_base)),
            ('base described by another unit', closure, dict(tweak=external_base)),
            ('descriptor class defined in this unit', 'RTTI ABI, addend or name mismatch',
             dict(tweak=lambda p: setattr(p.abi['20__si_class_type_infoE'], 'shndx', p.section('.constdata_abi', word(0, 0, 0)).index))),
        ])

    # -- every other user of an absent entity ------------------------------------------------------------

    def test_only_structural_nonallocated_references_may_name_an_absent_entity(self):
        def nonallocated(target):
            def tweak(p):
                section = p.section('.debug_info', word(0))
                p.headers[section.index] = {'flags': 0}
                p.edge(section, 0, target(p))
            return tweak
        owner = lambda p: p.symbol(p.dead.name, 0, 'STT_SECTION', p.dead.index, 'STB_LOCAL')

        def info_link(target):  # an allocated section whose sh_info names the entity
            def tweak(p):
                section = p.section('.info', word(0))
                p.headers[section.index] = {'flags': 2 | 0x40, 'info': getattr(p, target).index}
            return tweak

        def frames(*values, name='.debug_frame', at=20, symbol=owner, kind=inplace.R_ARM_ABS32):
            def tweak(p):  # these words, relocated at `at` against the absent function's section
                section = p.section(name, word(*values))
                p.headers[section.index] = {'flags': 0}
                p.edge(section, at, symbol(p), kind)
            return tweak

        def call_entry(p):  # the retained destructor's call record names the absent function's section as a type
            record = next(s for s in p.sections.values() if s.name.startswith('.arm_vfe_vcallinfo'))
            record.relocs[1].symbol = owner(p)
        structural = 'nonallocated relocation is not a structural'
        cie = (8, 0xffffffff, 0)
        self.assert_refusals([
            ('frame entries outside .debug_frame', structural, dict(tweak=frames(*cie, 12, 0, 0, 4, name='.debug_info'))),
            ('frame entry after an entry too short to parse', structural, dict(tweak=frames(0, *cie, 12, 4, 0, 4, at=24))),
            ('frame entry running past the section', structural, dict(tweak=frames(*cie, 16, 0, 0, 4))),
            ('frame entry of an unknown CIE', structural, dict(tweak=frames(*cie, 12, 99, 0, 4))),
            ('frame entry too short to hold a range', structural, dict(tweak=frames(*cie, 8, 0, 0, 4))),
            ('frame relocation of another type', structural, dict(tweak=frames(*cie, 12, 0, 0, 4, kind=inplace.R_ARM_PREL31))),
            ('frame entry with an addend', structural, dict(tweak=frames(*cie, 12, 0, 4, 4))),
            ('frame entry against the function symbol', structural, dict(tweak=frames(*cie, 12, 0, 0, 4, symbol=lambda p: p.dead_fn))),
            ('call record naming the absent section as a type', structural,
             dict(calls=(('kept', (('_ZTI5Other', 0x1),)),), tweak=call_entry)),
        ])
        self.assert_refusals([
            ('debug record against the section symbol', 'nonallocated relocation is not a structural', dict(tweak=nonallocated(owner))),
            ('debug record against the function', 'nonallocated relocation is not a structural',
             dict(tweak=nonallocated(lambda p: p.dead_fn))),
            ('debug record against a descriptor', 'nonallocated relocation is not a structural',
             dict(tweak=nonallocated(lambda p: p.ids[1]))),
            ('frame entry longer than the function', 'nonallocated relocation is not a structural', dict(fde=8)),
            ('frame entry of no length', 'nonallocated relocation is not a structural', dict(fde=0)),
            ('allocated section linked to the absent function', 'another linked section keeps removed',
             dict(tweak=info_link('dead'))),
            ('allocated section linked to a descriptor', 'another allocated header references the eliminated entity',
             dict(tweak=info_link('info'))),
            ('allocated section ordered after a descriptor', 'another allocated header references the eliminated entity',
             dict(tweak=lambda p: p.headers.__setitem__(p.section('.ARM.exidx.x', word(0, 0)).index,
                                                       {'flags': 2 | 0x80, 'link': p.info.index, 'type': 0x70000001}))),
            ('absent function using a descriptor', 'another allocated reference to .constdata__ZTI4Twig',
             dict(dead=(0xe3a0005a, 0xe59f1004, RET, 0), dead_size=12, tweak=lambda p: [
                 setattr(p.dead, 'mapping', [(0, '$a'), (12, '$d')]), p.edge(p.dead, 12, p.ids[1])])),
        ])
        self.accepts(fde=4)  # its own frame entry, no longer than the function, is structural

    def test_an_erased_section_is_neither_rooted_nor_part_of_a_larger_group(self):
        for name in ('.constdata__ZTI4Twig', '.constdata__ZTS4Twig', '.constdata__ZTI4Leaf', '.constdata__ZTS4Leaf'):
            with self.subTest(name):
                self.refuses('rooted or unmodelled section', roots={name: 'KEEP'})

        def grouped(*extra):  # the absent destructor in its own COMDAT group, with `extra` other members
            def tweak(p):
                group = p.section('.group._ZN4TwigD0Ev', b'')
                p.dead.comdat = '_ZN4TwigD0Ev'
                members = [p.dead.index]
                for name in extra:
                    members.append(p.section(name, word(0), group='_ZN4TwigD0Ev').index)
                p.extra_groups.append((group, '_ZN4TwigD0Ev', members))
            return tweak
        self.refuses('incomplete affected COMDAT/copy closure', tweak=grouped('.other'))
        self.accepts(tweak=grouped())

    def test_no_name_in_the_erased_closure_is_bound(self):
        # The local names an erased section may carry (its section symbol, a mapping symbol) pass every identity
        # check, but a names overlay that binds one says something lives at that address: nothing may then be erased.
        bound = 'bound alias in removed closure'
        local = lambda section: lambda p: p.symbol(getattr(p, section).name, 0, 'STT_SECTION', getattr(p, section).index, 'STB_LOCAL')
        self.assert_refusals([
            ("the absent function's section symbol", bound, dict(fde=4, bind={'i._ZN4TwigD0Ev': {'address': FOO_AT}})),
            ("a descriptor's section symbol", bound, dict(tweak=local('str_base'), bind={'.constdata__ZTS4Leaf': {'address': FOO_AT}})),
            ('a mapping symbol', bound, dict(bind={'$a': {'address': FOO_AT}})),
        ])
        self.accepts(fde=4)

    # -- the link itself ----------------------------------------------------------------------------------

    def test_the_retained_destructor_is_compared_with_the_original(self):
        # Everything the proof reads from the image agrees; only a trailing instruction differs.
        self.refuses('retained destructor differs in bytes or complete extent', patches=((FN + 8, word(0xe1a0f00e)),))

    def test_an_existing_v21_success_is_returned_unchanged(self):
        # No deleting-destructor cell is emitted (the original's descriptors are external), so v21 links the
        # object; the table still has a null cell and the dispatch would look at it.
        fx = self.build(rtti='external', d0=False)
        self.assertTrue(fx.linker._t3_candidate(fx.obj))
        linked = fx.linker.link(fx.obj)
        before = self.build(rtti='external', d0=False)
        before.linker.model = inplace.linker_model(PREVIOUS)
        expected = before.linker.link(before.obj)
        self.assertEqual({i: (p.base, data) for i, (p, data) in linked.items()},
                         {i: (p.base, data) for i, (p, data) in expected.items()})
        self.assertEqual((fx.linker.t3_members, fx.linker.t3_removed, fx.linker.removed_special_members), ([], set(), []))
        # The per-unit probe of tools/build.py links it unchanged too.
        fx = self.build(rtti='external', d0=False)
        self.assertEqual((fx.linker.prepare_unit_u1(fx.obj)[1], fx.linker.t3_members), (set(), []))
        # A bound table with a null cell but no deleting-destructor cell proposes nothing: the ordinary refusal stands.
        self.refuses(r'^(?!T3:)', d0=False, layout=('D1', 'foo'))

    def test_no_earlier_model_can_stage_it(self):
        for name, policy in inplace.LINKER_MODELS.items():
            if name == MODEL:
                break
            fx = self.build()
            fx.linker.model = policy
            with self.subTest(name), self.assertRaises(inplace.LinkError):
                fx.linker.link(fx.obj)
            self.assertEqual(fx.linker.t3_members, [])
        fx = self.build()
        fx.linker.model = inplace.linker_model(PREVIOUS)
        with self.assertRaisesRegex(inplace.LinkError, 'still referenced'):
            fx.linker.link(fx.obj)

    # -- a retained function's virtual-call record is the compiler's statement of the slots it may call -------

    def test_a_retained_call_of_the_absent_slot_on_the_class_or_an_ancestor_refuses(self):
        twig_d0, twig_d1 = ('_ZTI4Twig', 0x2), ('_ZTI4Twig', 0x1)  # slot 1 is D0, slot 0 is D1
        refusal = 'a retained virtual-call record may use the eliminated slot'
        self.assert_refusals([
            ('D1 deletes a Twig', refusal, dict(calls=(('kept', (twig_d0,)),))),
            ('D1 deletes a Leaf', refusal, dict(calls=(('kept', (('_ZTI4Leaf', 0x2),)),))),
            ('slot 1 among others', refusal, dict(calls=(('kept', (('_ZTI5Other', 0x1), ('_ZTI4Twig', 0x7))),))),
            ('slot 1 beyond the first word', refusal, dict(calls=(('kept', (('_ZTI4Twig', 1 << 33 | 2),)),))),
            ('the inverse pair: D1 is the absent slot', refusal, dict(swap=True, calls=(('kept', (twig_d1,)),))),
            # Before the bitmap is read: a record of the long form is not classified as structural for an erased type.
            ('a long-form record naming the erased class', 'nonallocated relocation is not a structural',
             dict(calls=(('kept', (('_ZTI4Twig', 1 << 33),)),))),
        ])
        for label, options in {
            'a call of slot 0 only': dict(calls=(('kept', (twig_d1,)),)),
            'another class': dict(calls=(('kept', (('_ZTI5Other', 0xffffffff),)),)),
            'a far slot of a large class': dict(calls=(('kept', (('_ZTI5Other', 1 << 33),)),)),
            'a later slot of the class itself': dict(calls=(('kept', (('_ZTI4Twig', 0x4),)),)),
            'a record of the absent function itself': dict(calls=(('dead', (twig_d0,)),)),
            'the inverse pair: slot 1 is live': dict(swap=True, calls=(('kept', (twig_d0,)),)),
        }.items():
            with self.subTest(label):
                self.accepts(**options)

    def test_an_ancestry_the_object_does_not_describe_is_not_assumed_unrelated(self):
        # The header is live (so no descriptor is erased) and the descriptors belong to the original.
        live = dict(rtti='external')
        _, (action,) = staged(self.build(**live, calls=(('kept', (('_ZTI4Twig', 0x1),)),)))
        self.assertEqual(action['zeroed_offsets'], [12])
        _, actions = staged(self.build(**live, calls=(('kept', (('_ZTI5Other', 0x1),)),)))
        self.assertEqual(len(actions), 1)
        with self.assertRaisesRegex(inplace.LinkError, 'may use the eliminated slot'):
            staged(self.build(**live, calls=(('kept', (('_ZTI5Other', 0x2),)),)))
        with self.assertRaisesRegex(inplace.LinkError, 'may use the eliminated slot'):
            staged(self.build(**live, calls=(('kept', (('_ZTI4Twig', 0x2),)),)))

    def test_a_record_in_the_function_comdat_group_is_read_the_same_way(self):
        def grouped(p):  # the compiler puts a COMDAT function's record in the function's own group
            record = next(s for s in p.sections.values() if s.name.startswith('.arm_vfe_vcallinfo'))
            group = p.section('.group._ZN4TwigD1Ev', b'')
            p.kept.comdat = record.comdat = '_ZN4TwigD1Ev'
            p.headers[record.index] = {'flags': 0x200}
            p.extra_groups.append((group, '_ZN4TwigD1Ev', [p.kept.index, record.index]))
        self.refuses('may use the eliminated slot', calls=(('kept', (('_ZTI4Twig', 0x2),)),), tweak=grouped)
        self.accepts(calls=(('kept', (('_ZTI4Twig', 0x1),)),), tweak=grouped)

    def test_the_ancestry_is_only_what_the_object_describes(self):
        self.assertEqual(vfe.ancestry(self.build().obj, '_ZTI4Twig'), (['_ZTI4Twig', '_ZTI4Leaf'], True))
        self.assertEqual(vfe.ancestry(self.build().obj, '_ZTI4Leaf'), (['_ZTI4Leaf'], True))
        self.assertEqual(vfe.ancestry(self.build().obj, '_ZTI5Other'), (['_ZTI5Other'], False))
        self.assertEqual(vfe.ancestry(self.build(rtti='external').obj, '_ZTI4Twig'), (['_ZTI4Twig'], False))

        def cycle(p):
            p.base_info.data, p.base_info.size, p.ids[3].size = word(8, 0, 0), 12, 12
            p.base_info.relocs[0].symbol = p.abi['20__si_class_type_infoE']
            p.edge(p.base_info, 8, p.ids[1])
        self.assertEqual(vfe.ancestry(self.build(tweak=cycle).obj, '_ZTI4Twig'), (['_ZTI4Twig', '_ZTI4Leaf'], False))

        def not_an_object(p):  # a name that is not an object symbol is not a definition
            p.ids[3].kind = 'STT_NOTYPE'
        self.assertEqual(vfe.ancestry(self.build(tweak=not_an_object).obj, '_ZTI4Twig'), (['_ZTI4Twig', '_ZTI4Leaf'], False))
        reordered = lambda p: p.info.relocs.reverse()  # the base is the relocation at offset 8, wherever it is listed
        self.assertEqual(vfe.ancestry(self.build(tweak=reordered).obj, '_ZTI4Twig'), (['_ZTI4Twig', '_ZTI4Leaf'], True))

        def other_object(p):  # a base that is some other defined object with two relocations, not a type descriptor
            section = p.section('.constdata_other', word(0, 0))
            p.edge(section, 0, p.abi['17__class_type_infoE'])
            p.edge(section, 4, p.ids[4])
            p.info.relocs[2].symbol = p.symbol('_ZOtherBase', 8, 'STT_OBJECT', section.index)
        self.assertEqual(vfe.ancestry(self.build(tweak=other_object).obj, '_ZTI4Twig'), (['_ZTI4Twig', '_ZOtherBase'], False))

        def unknown_shape(p):  # a descriptor of another layout says nothing about its bases
            p.base_info.data, p.base_info.size, p.ids[3].size = word(8, 0, 0, 0), 16, 16
            p.base_info.relocs[0].symbol = p.abi['20__si_class_type_infoE']
            p.edge(p.base_info, 8, p.ids[1])
            p.edge(p.base_info, 12, p.ids[2])
        self.assertEqual(vfe.ancestry(self.build(tweak=unknown_shape).obj, '_ZTI4Twig'), (['_ZTI4Twig', '_ZTI4Leaf'], False))

    def test_virtual_call_records_are_decoded_whole(self):
        fx = self.build(calls=(('kept', (('_ZTI4Twig', 3), ('_ZTI5Other', 1 << 33 | 5))), ('dead', (('_ZTI4Leaf', 0x10),))))
        elf = ELFFile(io.BytesIO(fx.payload))
        _, _, decoded = vfe.annotations(elf)
        self.assertEqual(sorted(decoded.values()), sorted([(fx.parts.kept.index, (('_ZTI4Twig', 3), ('_ZTI5Other', 1 << 33 | 5))),
                                                          (fx.parts.dead.index, (('_ZTI4Leaf', 0x10),))]))

        class Section:  # a real section with some of its answers replaced
            def __init__(self, inner, **header):
                self.inner, self.header = inner, header

            def __getitem__(self, key):
                return self.header.get(key, self.inner[key])

            def __getattr__(self, name):
                return getattr(self.inner, name)

            def is_RELA(self):
                return self.header.get('rela', self.inner.is_RELA())
        sections = list(elf.iter_sections())
        symtab = elf.get_section_index('.symtab')
        record = next(i for i, s in enumerate(sections) if s.name.startswith('.arm_vfe_vcallinfo') and decoded[i][0] == fx.parts.kept.index)
        src, rel = sections[record], next(s for s in sections if getattr(s, 'header', {}) and s['sh_type'] == 'SHT_REL' and s['sh_info'] == record)
        whole = lambda source=src, incoming=None: vfe.call_record(source, [rel] if incoming is None else incoming, sections, symtab)
        self.assertEqual(whole(), decoded[record])
        self.assertEqual(whole(Section(src, sh_flags=0x200)), decoded[record])  # a COMDAT function's record is grouped
        for label, result in {
            'allocated': whole(Section(src, sh_flags=2)), 'another type': whole(Section(src, sh_type='SHT_NOBITS')),
            'two relocation sections': whole(incoming=[rel, rel]), 'no relocation section': whole(incoming=[]),
            'implicit addends': whole(incoming=[Section(rel, rela=True)]),
            'another symbol table': whole(incoming=[Section(rel, sh_link=symtab + 1)]),
        }.items():
            with self.subTest(label):
                self.assertIsNone(result)

    def test_annotations_classify_only_the_observed_record_and_relocation_forms(self):
        """`annotations` alone: the role it gives each nonallocated relocation, and what it declines to decode."""
        record = '.arm_vfe_vcallinfoi._ZN4TwigD1Ev'

        class Rel(RelocationSection):  # a real relocation section with some of its answers replaced
            def __init__(self, inner, **header):
                self.__dict__.update(inner.__dict__)
                self.inner, self.replaced = inner, header

            def __getitem__(self, key):
                return self.replaced.get(key, self.inner[key])

            def is_RELA(self):
                return self.replaced.get('rela', self.inner.is_RELA())

            def iter_relocations(self):
                return self.inner.iter_relocations()

        def decoded(tweak=None, section=None, twice=False, **header):
            fx = self.build(calls=(('kept', (('_ZTI4Twig', 0x1),)),), fde=4, tweak=tweak)
            elf = ELFFile(io.BytesIO(fx.payload))
            sections, symtab = list(elf.iter_sections()), elf.get_section_index('.symtab')
            if section is not None:
                target = next(i for i, s in enumerate(sections) if s.name.startswith(section))
                rel = next(i for i, s in enumerate(sections) if isinstance(s, RelocationSection) and s['sh_info'] == target)
                sections[rel] = Rel(sections[rel], **header)
                if twice:
                    sections.append(sections[rel])
            tables, nonalloc, _ = vfe.annotations(SimpleNamespace(iter_sections=lambda: iter(sections),
                                                                  get_section_index=lambda name: symtab))
            return set(tables), {(sections[src].name, name): role for _, name, src, role in nonalloc}
        tables, roles = decoded()
        self.assertEqual(tables, {'_ZTV4Twig'})
        self.assertEqual({key: roles[key] for key in ((record, '_ZTI4Twig'), (record, 'i._ZN4TwigD1Ev'), ('.debug_frame', 'i._ZN4TwigD0Ev'))},
                         {(record, '_ZTI4Twig'): 'callinfo', (record, 'i._ZN4TwigD1Ev'): 'callinfo_owner',
                          ('.debug_frame', 'i._ZN4TwigD0Ev'): 'debug_fde:4'})
        for label, options in {
            'a table record with a second relocation section': dict(section='.arm_vfe_vtableinfo', twice=True),
            'a table record with explicit addends': dict(section='.arm_vfe_vtableinfo', rela=True),
            'a table record against another symbol table': dict(section='.arm_vfe_vtableinfo', sh_link=0),
        }.items():
            with self.subTest(label):
                self.assertEqual(decoded(**options), (set(), {}))

        def call_record(edit):
            def tweak(p):
                edit(next(s for s in p.sections.values() if s.name.startswith('.arm_vfe_vcallinfo')), p)
            return tweak
        for label, options, key in [
            ('a call record with explicit addends', dict(section='.arm_vfe_vcallinfo', rela=True), (record, '_ZTI4Twig')),
            ('a call record with a second relocation section', dict(section='.arm_vfe_vcallinfo', twice=True), (record, '_ZTI4Twig')),
            ('a frame entry with explicit addends', dict(section='.debug_frame', rela=True), ('.debug_frame', 'i._ZN4TwigD0Ev')),
            ('a call record of another section type', dict(tweak=call_record(lambda r, p: p.headers[r.index].update(type=7))),
             (record, '_ZTI4Twig')),
            ('a mergeable call record', dict(tweak=call_record(lambda r, p: p.headers[r.index].update(flags=0x10))), (record, '_ZTI4Twig')),
            ('a call record counting another number of entries',
             dict(tweak=call_record(lambda r, p: setattr(r, 'data', r.data[:12] + word(2) + r.data[16:]))), (record, '_ZTI4Twig')),
            ('a call record with a relocation inside an entry',
             dict(tweak=call_record(lambda r, p: p.edge(r, 20, p.ids[4]))), (record, '_ZTI4Twig')),
            ('a call record whose type is relocated another way',
             dict(tweak=call_record(lambda r, p: setattr(r.relocs[1], 'type', inplace.R_ARM_PREL31))), (record, 'i._ZN4TwigD1Ev')),
            ('a call record named for another function',
             dict(tweak=call_record(lambda r, p: setattr(r, 'name', '.arm_vfe_vcallinfo.other'))), ('.arm_vfe_vcallinfo.other', '_ZTI4Twig')),
            ('a call record naming something that is not a type',
             dict(tweak=call_record(lambda r, p: setattr(r.relocs[1], 'symbol', p.symbol('_ZN5Other3fooEv', 0, 'STT_FUNC', 'SHN_UNDEF')))),
             (record, '_ZN5Other3fooEv')),
        ]:
            with self.subTest(label):
                self.assertEqual(decoded(**options)[1][key], '')

    def test_a_call_of_a_slot_beyond_the_first_word_is_a_call_of_that_slot(self):
        cells = ('foo',) * 31 + ('D1', 'D0')  # D1 is slot 31, the absent D0 slot 32: the second bitmap word

        def large(**options):
            return dict(layout=cells, foo='live-bound', setup=lambda fx: setattr(fx.mem.layout.rodata, 'size', 0x1000), **options)
        refusal = 'may use the eliminated slot'
        self.refuses(refusal, **large(calls=(('kept', (('_ZTI4Twig', 1 << 32),)),)))
        self.refuses(refusal, **large(calls=(('kept', (('_ZTI4Leaf', 1 << 32 | 1),)),)))
        self.accepts(**large(calls=(('kept', (('_ZTI4Twig', 1 << 31),)),)))  # the live destructor's own slot
        self.accepts(**large(calls=(('kept', (('_ZTI5Other', 1 << 32),)),)))  # another class

    def test_a_virtual_call_record_of_an_unobserved_shape_refuses(self):
        def record(edit):
            def tweak(p):
                rec = next(s for s in p.sections.values() if s.name.startswith('.arm_vfe_vcallinfo'))
                edit(rec, p)
            return tweak

        def data(rec, words):
            rec.data = word(*words)
            rec.size = len(rec.data)
        owner = lambda rec: [(0, rec.relocs[0].symbol)]
        refusal = 'unsupported virtual-call annotation record'
        calls = (('kept', (('_ZTI4Twig', 0x1),)),)
        well_formed = [0, 0, 0, 1, 0, 1, 1, 0, 0]
        self.assert_refusals([
            ('header word set', refusal, dict(calls=calls, tweak=record(lambda r, p: data(r, [1, *well_formed[1:]])))),
            ('second header word set', refusal, dict(calls=calls, tweak=record(lambda r, p: data(r, [0, 1, *well_formed[2:]])))),
            ('third header word set', refusal, dict(calls=calls, tweak=record(lambda r, p: data(r, [0, 0, 1, *well_formed[3:]])))),
            ('record shorter than its header', refusal, dict(calls=calls, tweak=record(lambda r, p: data(r, [0, 0, 0])))),
            ('entry without bitmap words', refusal, dict(calls=calls, tweak=record(lambda r, p: data(r, [0, 0, 0, 1, 0, 0, 0, 0])))),
            ('bitmap longer than the record', refusal, dict(calls=calls, tweak=record(lambda r, p: data(r, [0, 0, 0, 1, 0, 5, 1, 0, 0])))),
            ('second trailing word set', refusal, dict(calls=calls, tweak=record(lambda r, p: data(r, [*well_formed[:8], 5])))),
            ('section of another type', refusal, dict(calls=calls, tweak=record(lambda r, p: p.headers.__setitem__(r.index, {'flags': 0, 'type': 3})))),
            ('two relocations at one offset', refusal, dict(calls=calls, tweak=record(lambda r, p: r.relocs.append(r.relocs[1])))),
            ('record named for another function', refusal, dict(calls=calls, tweak=record(lambda r, p: setattr(r, 'name', '.arm_vfe_vcallinfo.other')))),
            ('owner symbol of no section', refusal, dict(calls=calls, tweak=record(lambda r, p: setattr(r.relocs[0].symbol, 'shndx', 'SHN_UNDEF')))),
            ('count too large', refusal, dict(calls=calls, tweak=record(lambda r, p: data(r, [*well_formed[:3], 2, *well_formed[4:]])))),
            ('zero bitmap words', refusal, dict(calls=calls, tweak=record(lambda r, p: data(r, [*well_formed[:5], 0, *well_formed[6:]])))),
            ('type pointer addend', refusal, dict(calls=calls, tweak=record(lambda r, p: data(r, [*well_formed[:4], 7, *well_formed[5:]])))),
            ('trailing words', refusal, dict(calls=calls, tweak=record(lambda r, p: data(r, [*well_formed[:7], 5, 0])))),
            ('bytes after the last entry', refusal, dict(calls=calls, tweak=record(lambda r, p: data(r, [*well_formed, 0])))),
            ('owner is not a section symbol', refusal, dict(calls=calls, tweak=record(lambda r, p: setattr(r.relocs[0].symbol, 'kind', 'STT_NOTYPE')))),
            ('not an absolute relocation', refusal, dict(calls=calls, tweak=record(lambda r, p: setattr(r.relocs[1], 'type', inplace.R_ARM_PREL31)))),
            ('relocation missing', refusal, dict(calls=calls, tweak=record(lambda r, p: r.relocs.pop()))),
            ('section flagged allocated', refusal, dict(calls=calls, tweak=record(lambda r, p: p.headers.__setitem__(r.index, {'flags': 2})))),
        ])

    def test_a_member_function_pointer_record_is_read_like_a_call_record(self):
        # The object's `.arm_vfe_global_vcallinfo` record lists the slots its `&C::f` constants name. No function owns
        # it, so it always stays, and it is decoded and matched against the erased slot like a function's record.
        fx = self.build(rtti='live', pmf=(('_ZTI4Twig', 0x4), ('_ZTI5Other', 1 << 33 | 1)))
        _, _, decoded = vfe.annotations(ELFFile(io.BytesIO(fx.payload)))
        self.assertEqual(list(decoded.values()), [(None, (('_ZTI4Twig', 0x4), ('_ZTI5Other', 1 << 33 | 1)))])
        self.assertEqual(len(staged(fx)[1]), 1)  # slot 2 of Twig and slots of an unrelated class leave D0 alone
        self.assertEqual(len(staged(self.build(rtti='external', pmf=(('_ZTI5Other', 0x1),)))[1]), 1)
        for label, options in {
            'the eliminated slot of the class': dict(rtti='live', pmf=(('_ZTI4Twig', 0x2),)),
            'the eliminated slot of its base': dict(rtti='live', pmf=(('_ZTI4Leaf', 0x6),)),
            'any type while the ancestry is unknown': dict(rtti='external', pmf=(('_ZTI5Other', 0x2),)),
        }.items():
            with self.subTest(label), self.assertRaisesRegex(inplace.LinkError, 'a retained virtual-call record may use the eliminated slot'):
                staged(self.build(**options))
        # Unlike a function's record, it gives an erased descriptor no structural role.
        self.refuses('nonallocated relocation is not a structural', pmf=(('_ZTI4Twig', 0x4),))

        def record(edit):
            return lambda p: edit(next(s for s in p.sections.values() if s.name == '.arm_vfe_global_vcallinfo'), p)

        def data(rec, words):
            rec.data = word(*words)
            rec.size = len(rec.data)
        well_formed = [0, 0, 1, 0, 1, 4, 0, 0]
        self.assert_refusals([(label, 'unsupported virtual-call annotation record', dict(pmf=(('_ZTI5Other', 0x4),), tweak=record(edit)))
                              for label, edit in [
            ('first header word set', lambda r, p: data(r, [1, *well_formed[1:]])),
            ('second header word set', lambda r, p: data(r, [0, 1, *well_formed[2:]])),
            ('the header of a function record', lambda r, p: data(r, [0, *well_formed])),
            ('count too large', lambda r, p: data(r, [0, 0, 2, *well_formed[3:]])),
            ('entry without bitmap words', lambda r, p: data(r, [0, 0, 1, 0, 0, 0, 0])),
            ('trailing word set', lambda r, p: data(r, [*well_formed[:7], 5])),
            ('bytes after the last entry', lambda r, p: data(r, [*well_formed, 0])),
            ('an owner relocation', lambda r, p: p.edge(r, 0, p.symbol(p.kept.name, 0, 'STT_SECTION', p.kept.index, 'STB_LOCAL'))),
            ('named for a function', lambda r, p: setattr(r, 'name', '.arm_vfe_global_vcallinfo' + p.kept.name)),
            ('relocation missing', lambda r, p: r.relocs.pop()),
            ('section flagged allocated', lambda r, p: p.headers.__setitem__(r.index, {'flags': 2})),
        ]])

    # -- composition: another original input can only veto -----------------------------------------------

    def plan(self, **options):
        """The owner's direct decision, as tools/build.py prepares it before any aggregation."""
        fx = self.build(**options)
        objects, plans = build.prepare_unit_objects([fx.obj], [{'source': 'owner.cpp'}], fx.mem, fx.funcs,
                                                    fx.linker.resolver, inplace.linker_model(MODEL), 'none')
        self.assertEqual(len(plans[0]['t3_actions']), 1)
        return fx, objects, plans

    def foreign(self, *symbols, roots=(), issues=(), groups=(), calls=None):
        return SimpleNamespace(vfe_external_roots=roots, symbol_table_issues=issues, vfe_calls={} if calls is None else calls,
                               group_declarations=[SimpleNamespace(signature=g) for g in groups],
                               symbols=[inplace.Symbol(name, 0, 0, 'STT_NOTYPE', bind, index) for name, bind, index in symbols])

    def test_other_inputs_may_only_veto(self):
        fx, _, plans = self.plan()
        owner = fx.obj
        none_foreign = {'t3_actions': [], 't3_removed': set()}
        check = lambda *foreign: build.check_t3_composition([owner, *foreign], [plans[0], *[none_foreign] * len(foreign)])
        check(self.foreign(('unrelated', 'STB_GLOBAL', 1), ('_ZN4TwigD0Ev', 'STB_LOCAL', 1), ('_ZTV4Twig', 'STB_LOCAL', 1)))
        # Referring to the ABI descriptor class the removed code also uses is not supplying it.
        check(self.foreign(('_ZTVN10__cxxabiv120__si_class_type_infoE', 'STB_GLOBAL', 'SHN_UNDEF')))
        # Without a decision there is nothing to veto.
        build.check_t3_composition([owner, self.foreign(roots=('.drectve',))], [none_foreign, none_foreign])
        veto = 'foreign reference or definition'
        for label, foreign, regex in [
            ('reference to the absent destructor', self.foreign(('_ZN4TwigD0Ev', 'STB_GLOBAL', 'SHN_UNDEF')), veto),
            ('reference to an erased descriptor', self.foreign(('_ZTI4Twig', 'STB_GLOBAL', 'SHN_UNDEF')), veto),
            ('reference to the kept table', self.foreign(('_ZTV4Twig', 'STB_GLOBAL', 'SHN_UNDEF')), veto),
            ('reference to the retained destructor', self.foreign(('_ZN4TwigD1Ev', 'STB_GLOBAL', 'SHN_UNDEF')), veto),
            ('weak reference to the retained destructor', self.foreign(('_ZN4TwigD1Ev', 'STB_WEAK', 'SHN_UNDEF')), veto),
            ('definition of the absent destructor', self.foreign(('_ZN4TwigD0Ev', 'STB_GLOBAL', 1)), veto),
            ('definition of the retained destructor', self.foreign(('_ZN4TwigD1Ev', 'STB_GLOBAL', 1)), veto),
            ('definition of the kept table', self.foreign(('_ZTV4Twig', 'STB_WEAK', 1)), veto),
            ('definition of a name the removed code leaves external', self.foreign(('_ZTVN10__cxxabiv120__si_class_type_infoE', 'STB_GLOBAL', 1)), veto),
            ('local definition of a name the removed code leaves external', self.foreign(('_ZTVN10__cxxabiv120__si_class_type_infoE', 'STB_LOCAL', 1)), veto),
            ('a linker directive', self.foreign(roots=('.drectve',)), 'linker directive or ELF entry'),
            ('an unreadable directive census', SimpleNamespace(symbol_table_issues=(), group_declarations=[], symbols=[]), 'linker directive or ELF entry'),
            ('another symbol table', self.foreign(issues=('unsupported symbol table .symtab2',)), 'linker directive or ELF entry'),
            ('the table group', self.foreign(groups=('_ZTV4Twig',)), 'COMDAT declaration overlaps'),
            ('a descriptor group', self.foreign(groups=('_ZTS4Leaf',)), 'COMDAT declaration overlaps'),
        ]:
            with self.subTest(label), self.assertRaisesRegex(build.BuildError, regex):
                check(foreign)

    def staged_plan(self, **options):
        """The owner's decision for a header that is live in the image (so no descriptor is erased)."""
        fx = self.build(**options)
        projected, actions = staged(fx)
        return fx, {'t3_actions': actions, 't3_removed': fx.obj.sections.keys() - projected.sections.keys()}

    def test_a_foreign_retained_call_of_the_eliminated_slot_vetoes(self):
        veto = 'foreign virtual-call record may use the eliminated slot'
        none = {'t3_actions': [], 't3_removed': set()}
        # A unit that only calls virtuals has no table, yet its records are read.
        foreign = callers((('_ZTI4Twig', 0x2),))
        self.assertEqual(foreign.vfe_tables, {})
        self.assertEqual([entries for _, entries in foreign.vfe_calls.values()], [(('_ZTI4Twig', 2),)])
        self.assertEqual(callers((), header=False).vfe_calls, {})
        self.assertEqual(list(callers(pmf=(('_ZTI4Twig', 0x4),)).vfe_calls.values()), [(None, (('_ZTI4Twig', 0x4),))])
        # The header is live: the descriptors stay, so only the record decides. D0 is slot 1 of Twig and of Leaf.
        fx, plan = self.staged_plan(rtti='live')
        self.assertEqual(plan['t3_removed'], {fx.parts.dead.index})
        check = lambda *objects: build.check_t3_composition([fx.obj, *objects], [plan, *[none] * len(objects)])
        for label, objects in {
            'delete of the class': [callers((('_ZTI4Twig', 0x2),))],
            'delete of its base': [callers((('_ZTI4Leaf', 0x2),))],
            'the slot among others': [callers((('_ZTI5Other', 0x1), ('_ZTI4Twig', 0x7)))],
            'a later function of the unit': [callers((), (('_ZTI4Twig', 0x2),))],
            'beyond the first bitmap word': [callers((('_ZTI4Twig', 1 << 33 | 2),))],
            'one of several units': [callers(), callers((('_ZTI4Leaf', 0x6),))],
            'a member-function pointer of the class': [callers(pmf=(('_ZTI4Twig', 0x2),))],
            'a member-function pointer of its base': [callers(pmf=(('_ZTI4Leaf', 0x6),))],
        }.items():
            with self.subTest(label), self.assertRaisesRegex(build.BuildError, veto):
                check(*objects)
        for label, objects in {
            'the other virtual of the class': [callers((('_ZTI4Twig', 0x1),))],
            'another class': [callers((('_ZTI5Other', 0xffffffff),))],
            'a slot far beyond the table': [callers((('_ZTI4Twig', 1 << 33),))],
            'a function without a record': [callers(())],
            'no function': [callers()],
            'a member-function pointer to another virtual': [callers(pmf=(('_ZTI4Twig', 0x4), ('_ZTI5Other', 0x2)))],
        }.items():
            with self.subTest(label):
                check(*objects)
        # Records of an unrecognized producer, or of an unrecognized shape, are not evidence of absence.
        unreadable = callers((('_ZTI5Other', 1),))
        unreadable.vfe_calls = dict.fromkeys(unreadable.vfe_calls)
        for label, foreign in {'no header': callers((('_ZTI5Other', 1),), header=False), 'an unreadable record': unreadable,
                               'a member-function pointer record without the header': callers(pmf=(('_ZTI5Other', 1),), header=False)}.items():
            with self.subTest(label), self.assertRaisesRegex(build.BuildError, 'not understood'):
                check(foreign)
        # With the descriptors erased a record naming them is already a foreign reference to an erased name.
        erased, _, plans = self.plan()
        with self.assertRaisesRegex(build.BuildError, "foreign reference or definition '_ZTI4Twig'"):
            build.check_t3_composition([erased.obj, callers((('_ZTI4Twig', 0x1),))], [plans[0], none])

    def test_a_foreign_call_is_matched_against_the_chain_only_as_far_as_the_owner_describes_it(self):
        # The descriptors are the original's: no ancestry is known, so any type's call of the slot may reach it.
        fx, plan = self.staged_plan(rtti='external')
        none = {'t3_actions': [], 't3_removed': set()}
        check = lambda foreign: build.check_t3_composition([fx.obj, foreign], [plan, none])
        check(callers((('_ZTI5Other', 0x1),)))
        check(callers((('_ZTI4Twig', 0x1),)))
        check(callers(pmf=(('_ZTI5Other', 0x1),)))
        for typ in ('_ZTI5Other', '_ZTI4Twig'):
            with self.subTest(typ), self.assertRaisesRegex(build.BuildError, 'may use the eliminated slot'):
                check(callers(((typ, 0x2),)))
            with self.subTest(typ, record='member-function pointer'), self.assertRaisesRegex(build.BuildError, 'may use the eliminated slot'):
                check(callers(pmf=((typ, 0x2),)))

    def test_both_witnesses_are_read_back_from_the_same_owner_after_aggregation(self):
        fx, objects, plans = self.plan()
        plan = plans[0]
        aggregate = inplace.ObjectFile.combine(objects, ['owner.cpp'])
        linked = fx.linker.link(aggregate)
        self.assertEqual(fx.linker.t3_members, [])  # the aggregate never grants T3
        indices = {local: i for i, local in aggregate.section_input_indices.items()}
        rows = build.t3_witnesses(plan, indices, linked, 0, fx.mem)
        self.assertEqual([(r['role'], r['size'], r['status']) for r in rows], [('vtable', 16, 'match'), ('destructor', 16, 'match')])
        table, witness = plan['t3_actions'][0]['table_section'], plan['t3_actions'][0]['witness_section']
        placement = lambda index: linked[indices[(0, index)]][0]

        def altered(index, *, data=None, base_address=None):
            copied = dict(linked)
            at = indices[(0, index)]
            placed, content = linked[at]
            copied[at] = (SimpleNamespace(base=placed.base if base_address is None else base_address),
                          content if data is None else data)
            return copied
        for label, copied, regex in [
            ('table bytes', altered(table, data=bytes(16)), 'does not match original bytes'),
            ('witness bytes', altered(witness, data=linked[indices[(0, witness)]][1][:-4] + bytes(4)), 'does not match original bytes'),
            ('table address', altered(table, base_address=TBL + 4), 'full original owner, address and extent'),
            ('witness address', altered(witness, base_address=FN + 4), 'full original owner, address and extent'),
            ('table extent', altered(table, data=linked[indices[(0, table)]][1][:-4]), 'full original owner, address and extent'),
            ('witness extent', altered(witness, data=linked[indices[(0, witness)]][1] + bytes(4)), 'full original owner, address and extent'),
        ]:
            with self.subTest(label), self.assertRaisesRegex(build.BuildError, regex):
                build.t3_witnesses(plan, indices, copied, 0, fx.mem)
        # An equal copy under another owner is not the witness.
        with self.assertRaisesRegex(build.BuildError, 'full original owner, address and extent'):
            build.t3_witnesses(plan, indices, linked, 1, fx.mem)

    # -- the receipt that carries a decision ---------------------------------------------------------------

    def valid_unit(self):
        fx, objects, plans = self.plan()
        plan = plans[0]
        aggregate = inplace.ObjectFile.combine(objects, ['owner.cpp'])
        linked = fx.linker.link(aggregate)
        indices = {local: i for i, local in aggregate.section_input_indices.items()}
        comparisons = build.t3_witnesses(plan, indices, linked, 0, fx.mem)
        return {'source': 'owner.cpp', 't3_authorization_count': 1, 't3_actions': copy.deepcopy(plan['t3_actions']),
                't3_witness_comparisons': comparisons}

    def test_every_field_of_a_unit_record_is_required_and_consistent(self):
        digest = lambda value: re.fullmatch('[0-9a-f]{64}', value or '') is not None
        unit = self.valid_unit()
        self.assertTrue(accept.t3_unit_valid(unit, digest))
        a = unit['t3_actions'][0]
        self.assertEqual((a['slot_offset'], a['zeroed_offsets']), (12, [4, 12]))

        def action(**changes):
            def forge(u):
                u['t3_actions'][0].update(changes)
            return forge

        def nested(key, **changes):
            def forge(u):
                u['t3_actions'][0][key].update(changes)
            return forge

        def drop(key):
            def forge(u):
                del u['t3_actions'][0][key]
            return forge

        def comparison(index, **changes):
            def forge(u):
                u['t3_witness_comparisons'][index].update(changes)
            return forge

        def rows(key, row):
            def forge(u):
                u['t3_actions'][0][key].append(row)
            return forge
        positive = ('size', 'section_index', 'table_section', 'table_bytes', 'vtable_address', 'witness_section',
                    'witness_size', 'witness_address', 'slot_offset')
        forgeries = {
            'count is a bool': lambda u: u.update(t3_authorization_count=True),
            'count of two': lambda u: u.update(t3_authorization_count=2),
            'count without an action': lambda u: u.update(t3_authorization_count=0),
            'no actions list': lambda u: u.update(t3_actions=None),
            'no comparison list': lambda u: u.update(t3_witness_comparisons=None),
            'extra comparison': lambda u: u['t3_witness_comparisons'].append(copy.deepcopy(u['t3_witness_comparisons'][0])),
            'missing comparison': lambda u: u['t3_witness_comparisons'].pop(),
            'two actions': lambda u: u['t3_actions'].append(copy.deepcopy(u['t3_actions'][0])),
            'action is not a mapping': lambda u: u.update(t3_actions=['x']),
            'no absence evidence': drop('absence'), 'no writer evidence': drop('writer'),
            'another unit': action(unit='other.cpp'), 'an archive member': action(input_kind='archive_member'),
            'another action': action(action='U1'), 'no object path': action(object=''), 'object is not a string': action(object=7),
            'vtable is not a table': action(vtable='_ZN4TwigD1Ev'), 'no erased symbols': action(symbols=[]),
            'empty erased symbol': action(symbols=['']), 'symbols not a list': action(symbols='x'),
            'section is not a function section': action(section='.constdata_x'),
            'section does not name an erased symbol': action(section='i.other'),
            'slot before the address point': action(slot_offset=4), 'slot past the table': action(slot_offset=16),
            'slot not word aligned': action(slot_offset=10), 'slot index disagrees': action(slot_index=2),
            'no zeroed offsets': action(zeroed_offsets=[]), 'zeroed offsets forged': action(zeroed_offsets=[12]),
            'zeroed offsets without the header': action(zeroed_offsets=[12, 4]),
            'zeroed offsets with a stray cell': action(zeroed_offsets=[4, 8, 12]),
            'rtti rows not a list': action(rtti_sections=None), 'unwind rows not a list': action(unwind_sections=None),
            'a placement remains': nested('absence', possible_placements=1),
            'absence alignment': nested('absence', alignment=2), 'absence without text': nested('absence', text_size=0),
            'absence without a prefix': nested('absence', instruction_prefix=0),
            'absence without a text address': nested('absence', text_address=0),
            'fixed words negative': nested('absence', fixed_words=-1),
            'tail fields negative': nested('absence', bound_tail_fields=-1),
            'nothing compared': nested('absence', fixed_words=0, bound_tail_fields=0),
            'more compared than the prefix holds': nested('absence', fixed_words=99),
            'prefix longer than the function': nested('absence', instruction_prefix=999),
            'function longer than the text': nested('absence', text_size=2),
            'writer at another receiver offset': nested('writer', receiver_offset=4),
            'writer load outside the witness': nested('writer', load=0), 'writer store outside the witness': nested('writer', store=1 << 30),
            'writer literal outside the witness': nested('writer', literal=0), 'writer store before its load': nested('writer', load=a['writer']['store'] + 1),
            'writer field missing': lambda u: u['t3_actions'][0]['writer'].pop('literal'),
            'duplicate section index': action(table_section=a['section_index']),
            'witness shares the table': action(witness_section=a['table_section']),
            'bad extra row': rows('rtti_sections', {'index': 0, 'size': 4, 'section': 'x'}),
            'row without a size': rows('rtti_sections', {'index': 99, 'size': 0, 'section': 'x'}),
            'row without a name': rows('unwind_sections', {'index': 99, 'size': 4, 'section': 3}),
            'row repeats an index': rows('unwind_sections', {'index': a['table_section'], 'size': 4, 'section': 'x'}),
            'row is not a mapping': rows('unwind_sections', 'x'),
            'vtable comparison names another role': comparison(0, role='destructor'),
            'vtable comparison of another section': comparison(0, section_index=999),
            'vtable comparison at another address': comparison(0, address=1),
            'vtable comparison of another size': comparison(0, size=4),
            'vtable comparison not a match': comparison(0, status='mismatch'),
            'witness comparison names another role': comparison(1, role='vtable'),
            'witness comparison of another size': comparison(1, size=4),
            'witness comparison not a match': comparison(1, status='mismatch'),
            'comparison is not a mapping': lambda u: u['t3_witness_comparisons'].__setitem__(1, 'x'),
            'comparison hash is not a digest': comparison(1, sha256='x'),
            'comparison hashes differ': comparison(1, original_sha256='0' * 64),
            'comparison hash missing': lambda u: u['t3_witness_comparisons'][1].pop('sha256'),
            'count of two with two actions': lambda u: u.update(t3_authorization_count=2, t3_actions=u['t3_actions'] * 2,
                                                                 t3_witness_comparisons=u['t3_witness_comparisons'] * 2),
            'vtable is not a string': action(vtable=7),
            'symbols is a string': action(symbols=a['section'][2:]),
            'a symbol is not a string': action(symbols=[a['section'][2:], 7]),
            'an empty symbol among others': action(symbols=[a['section'][2:], '']),
            'section is not a string': action(section=None),
            'section of another prefix': action(section='x.' + a['section'][2:]),
            'slot before the address point, consistently': action(slot_offset=4, slot_index=-1, zeroed_offsets=[4, 4]),
            'slot past the table, consistently': action(slot_offset=16, slot_index=2, zeroed_offsets=[4, 16]),
            'unaligned slot, consistently': action(slot_offset=10, slot_index=0, zeroed_offsets=[4, 10]),
            'text size not an integer': nested('absence', text_size=float(a['absence']['text_size'])),
            'fixed words not an integer': nested('absence', fixed_words=float(a['absence']['fixed_words'])),
            'fixed words negative beside tail fields': nested('absence', fixed_words=-1, bound_tail_fields=2),
            'rtti rows a string': action(rtti_sections='x'),
            'row index not an integer': rows('rtti_sections', {'index': 99.5, 'size': 4, 'section': 'x'}),
            'row size not an integer': rows('rtti_sections', {'index': 99, 'size': 4.5, 'section': 'x'}),
        }
        forgeries.update({f'{key} is not positive': action(**{key: 0}) for key in positive})
        forgeries.update({f'{key} is a bool': action(**{key: True}) for key in positive})
        for label, forge in forgeries.items():
            forged = copy.deepcopy(unit)
            forge(forged)
            with self.subTest(label):
                self.assertFalse(accept.t3_unit_valid(forged, digest))
        zero = {'source': 'owner.cpp', 't3_authorization_count': 0, 't3_actions': [], 't3_witness_comparisons': []}
        self.assertTrue(accept.t3_unit_valid(zero, digest))
        self.assertFalse(accept.t3_unit_valid({**zero, 't3_actions': [a]}, digest))
        # A live header keeps its descriptors and its cell: only the slot is zeroed.
        live = copy.deepcopy(unit)
        live['t3_actions'][0].update(rtti_sections=[], zeroed_offsets=[a['slot_offset']])
        self.assertTrue(accept.t3_unit_valid(live, digest))

    def test_the_identity_of_two_builds_is_their_inputs_and_every_decision_except_the_physical_object(self):
        unit = self.valid_unit()
        stable = dict(source='owner.cpp', source_sha256='1' * 64, headers_sha256={}, profile='game', flags=['-O3'],
                      compiler='armcc', functions=['f'])

        def receipt(**changes):
            body = copy.deepcopy(unit)
            body['t3_actions'][0].update(changes.pop('action', {}))
            return {'inputs': changes.pop('inputs', {'linker_model': MODEL}),
                    'units': [{**stable, **body, **changes.pop('unit', {})}]}
        first = receipt()
        self.assertEqual(accept.t3_identity(first), accept.t3_identity(receipt(action={'object': '/another/build/owner.o'})))
        for label, other in {
            'another action field': receipt(action={'slot_offset': 16}),
            'another absence proof': receipt(action={'absence': {**unit['t3_actions'][0]['absence'], 'fixed_words': 7}}),
            'another input': receipt(inputs={'linker_model': MODEL, 'extra': 1}),
            'another source': receipt(unit={'source_sha256': '2' * 64}),
            'another function list': receipt(unit={'functions': ['g']}),
            'another witness hash': receipt(unit={'t3_witness_comparisons': [
                {**unit['t3_witness_comparisons'][0], 'sha256': '3' * 64}, unit['t3_witness_comparisons'][1]]}),
            'no actions': receipt(unit={'t3_actions': []}),
        }.items():
            with self.subTest(label):
                self.assertNotEqual(accept.t3_identity(first), accept.t3_identity(other))

    def test_two_fresh_receipts_agree_and_every_bound_field_is_required(self):
        # The existing tiny build harness; no real game build, packer or ledger write.
        fixture = build_fixtures.PerUnitU1BuildTest(); fixture.setUp(); self.addCleanup(fixture.doCleanups)
        fx = self.build()
        mem = fx.mem; mem.sha256 = build.sha256_bytes(mem.code)
        unit = {'source': 'src/owner.cpp', 'profile': 'game', 'functions': ['_ZN4TwigD1Ev']}
        fixture.matches.write_text(json.dumps({'units': [unit]}))
        fixture.catalogue.update(image_sha256=mem.sha256, functions=list(fx.funcs.values()))
        fixture.names.clear(); fixture.names.update(fx.linker.resolver.names)
        (fixture.root / 'tools').mkdir()
        for path in build.linker_models.V22_BUILD_HARNESS:
            (fixture.root / path).symlink_to(ROOT / path)

        def compile_input(profile, source, output, *, cache):
            self.assertFalse(cache)
            output.parent.mkdir(parents=True)
            output.write_bytes(fx.payload)
            output.with_suffix('.d').write_text(f'{output}: {source}\n{output}: {fixture.root / "header.h"}\n')
            return False

        with patch.object(build.image_mod.Image, 'load', return_value=mem), \
             patch.object(build.toolchain, 'compile_source', side_effect=compile_input):
            receipts = [build.build(n, fixture.matches, jobs=1, linker_model=MODEL) for n in ('a', 'b')]
        for receipt in receipts:
            self.assertTrue(accept.build_receipt_scope_valid(receipt, MODEL))
            self.assertEqual(receipt['units'][0]['t3_authorization_count'], 1)
            self.assertFalse(accept.build_receipt_scope_valid(receipt, PREVIOUS))
        self.assertEqual(accept.t3_identity(receipts[0]), accept.t3_identity(receipts[1]))
        digest = lambda value: re.fullmatch('[0-9a-f]{64}', value or '') is not None
        self.assertTrue(digest(receipts[0]['inputs']['names_sha256']) and digest(receipts[0]['inputs']['resolver_sha256']))

        def forged(edit):
            receipt = copy.deepcopy(receipts[0])
            edit(receipt['inputs'], receipt['units'][0])
            return receipt
        harness = lambda path: (lambda inputs, unit: inputs['harness_sha256'].pop(path))
        forgeries = {
            'no stage name': lambda i, u: i.pop('t3_stage'), 'another stage name': lambda i, u: i.update(t3_stage='direct'),
            'no actions': lambda i, u: u.pop('t3_actions'), 'no readbacks': lambda i, u: u.pop('t3_witness_comparisons'),
            'a cached unit': lambda i, u: u.update(cache_hit=True), 'a unit without the cache field': lambda i, u: u.pop('cache_hit'),
            'no names digest': lambda i, u: i.pop('names_sha256'), 'a names digest that is not one': lambda i, u: i.update(names_sha256='x'),
            'no resolver digest': lambda i, u: i.pop('resolver_sha256'), 'a resolver digest that is not one': lambda i, u: i.update(resolver_sha256='x'),
            'a decision without its proof': lambda i, u: u['t3_actions'][0].pop('absence'),
        }
        forgeries.update({f'no digest of {path}': harness(path) for path in build.linker_models.V22_BUILD_HARNESS})
        for label, edit in forgeries.items():
            with self.subTest(label):
                self.assertFalse(accept.build_receipt_scope_valid(forged(edit), MODEL))
        other = forged(lambda i, u: u.update(source_sha256='f' * 64))
        self.assertNotEqual(accept.t3_identity(receipts[0]), accept.t3_identity(other))

        # A selected checkpoint's verification re-checks both build names and both T3 identities.
        out = fixture.root / 'accept/cp'
        selection = {'linker_model': MODEL, 'literal_model': receipts[0]['inputs']['literal_model']}

        def verified(edit=lambda suffix, receipt: None):
            shutil.rmtree(out, ignore_errors=True)
            accept.write_exclusive(out / 'selection.json', selection)
            summaries = []
            for suffix, receipt in zip(('a', 'b'), copy.deepcopy(receipts)):
                receipt['name'] = f'{out.name}-{suffix}'
                edit(suffix, receipt)
                path = out / 'receipts' / f'{out.name}-{suffix}.json'
                accept.write_exclusive(path, receipt)
                summaries.append({**accept.build_summary(receipt), 'receipt_sha256': accept.sha256_file(path)})
            return accept.verify_selection(out, {'schema_version': 2, 'build_evidence_version': 2, **selection,
                                                 'selection_sha256': accept.sha256_file(out / 'selection.json'),
                                                 'builds': summaries}, required=True)
        self.assertTrue(verified())
        with self.assertRaisesRegex(accept.AcceptError, 'two separately named fresh builds'):
            verified(lambda suffix, receipt: receipt.update(name=f'{out.name}-a'))
        with self.assertRaisesRegex(accept.AcceptError, 'disagree on the per-unit T3 proof'):
            verified(lambda suffix, receipt: suffix == 'b' and receipt['units'][0].update(source_sha256='f' * 64))

        # prepare() records whether both separately named receipts are valid and carry one T3 identity.
        gate = accept_tests.AcceptGateTest(); gate.setUp(); self.addCleanup(gate.tearDown)
        candidate = gate.root / 'config/candidate-t3.json'
        candidate.write_text(json.dumps({'units': [{'source': 'src/a.c', 'profile': 'game', 'functions': ['func_00100000']}]}))
        stubs = {'denominator': SimpleNamespace(verify=lambda: None, read_history=lambda: [{}]),
                 'interfaces': SimpleNamespace(audit=lambda *args, **kwargs: {'units': [], 'disagreements': [], 'policy': []},
                                               select_units=lambda *args: [], failed=lambda *args: False),
                 'test_suite': SimpleNamespace(run=lambda: {'returncode': 0, 'tests_run': 0, 'skipped': 0,
                                                            'failed_modules': [], 'seconds': 0.0})}

        def prepared(name, edit=lambda build_name, receipt: None):
            def fake_build(build_name, matches, **kwargs):
                receipt = copy.deepcopy(receipts[0]); receipt['name'] = build_name; edit(build_name, receipt)
                return receipt
            with patch.dict(sys.modules, {**stubs, 'build': SimpleNamespace(build=fake_build, BuildError=RuntimeError)}), \
                 patch.object(accept, 'clean_commit', return_value='0' * 40):
                return accept.prepare(name, candidate, linker_model=MODEL, literal_model=selection['literal_model'])
        self.assertEqual(prepared('t3-same')['checks']['t3_proofs_identical'], True)
        for label, edit in {
            'one build named for another': lambda name, receipt: name.endswith('-b') and receipt.update(name=name[:-1] + 'c'),
            'one build with another identity': lambda name, receipt: name.endswith('-b') and receipt['units'][0].update(source_sha256='f' * 64),
            'both builds without their stage': lambda name, receipt: receipt['inputs'].pop('t3_stage'),  # equal identities, invalid scope
        }.items():
            with self.subTest(label):
                record = prepared('t3-' + label.replace(' ', '-'), edit)
                self.assertEqual((record['checks']['t3_proofs_identical'], record['result']), (False, 'FAIL'))

        # A frozen model's receipt of an object it can link carries none of it.
        frozen = self.build(rtti='external', d0=False)
        frozen.mem.sha256 = build.sha256_bytes(frozen.mem.code)
        fixture.catalogue.update(image_sha256=frozen.mem.sha256)
        fixture.names.clear(); fixture.names.update(frozen.linker.resolver.names)

        def compile_frozen(profile, source, output, *, cache):
            output.parent.mkdir(parents=True)
            output.write_bytes(frozen.payload)
            output.with_suffix('.d').write_text(f'{output}: {source}\n')
            return False

        with patch.object(build.image_mod.Image, 'load', return_value=frozen.mem), \
             patch.object(build.toolchain, 'compile_source', side_effect=compile_frozen):
            receipt = build.build('c', fixture.matches, jobs=1, linker_model=PREVIOUS)
        self.assertEqual(receipt['result'], 'PASS')
        self.assertEqual(set(receipt['inputs']['harness_sha256']), set(build.HARNESS))
        self.assertFalse([key for key in (*receipt['inputs'], *receipt['units'][0]) if key.startswith('t3_')])

    # -- the compiler's record of the table, and the table's own cells ---------------------------------------

    def test_the_table_is_the_compiler_recorded_primary_table_with_one_pointer_per_cell(self):
        record = 'missing exact compiler table annotation/extent/COMDAT identity'
        primary = 'not a primary table of zero-addend pointer cells'
        cells = 'missing, extra or non-entry table relocation'

        def table(**fields):
            return lambda p: [setattr(p.table, k, v) for k, v in fields.items()]

        def renamed_class(p):  # D1 and D0 of another class, still adjacent and named for each other
            p.live_fn.name, p.dead_fn.name = '_ZN5OtherD1Ev', '_ZN5OtherD0Ev'

        def third_member(p):  # the table's group holds something besides the table and its record
            member = p.section('.other', word(0), group='_ZTV4Twig')
            p.members['_ZTV4Twig'].append(member.index)
        self.assert_refusals([
            ('table section renamed', record, dict(tweak=table(name='.constdata_other'))),
            ('table aligned to 8', record, dict(tweak=table(align=8))),
            ('another member in the table group', record, dict(tweak=third_member)),
            ('addend in a table cell', primary, dict(tweak=table(data=word(0, 0, 0, 1)))),
            ('secondary offset to top in the image', primary, dict(patches=((TBL, word(4)),))),
            ('two relocations in one cell', cells, dict(tweak=lambda p: p.table.relocs.append(p.table.relocs[-1]))),
            ('a cell without a relocation', cells, dict(tweak=lambda p: p.table.relocs.pop(1))),
            ('a relocation in the offset to top', cells, dict(tweak=lambda p: p.edge(p.table, 0, p.ids[1]))),
            ('a relocation of another type', cells, dict(tweak=lambda p: setattr(p.table.relocs[1], 'type', inplace.R_ARM_PREL31))),
            ('a cell symbol with an offset', cells, dict(tweak=lambda p: setattr(p.live_fn, 'value', 4))),
            ('destructors of another class', 'wrong class or nonadjacent D1/D0 pair', dict(tweak=renamed_class)),
        ])
        # What annotations() decoded for this table: one record, of the table's own extent.
        for label, edit in {
            'no record': lambda records: records.clear(),
            'two records': lambda records: records.extend(records),
            'a record of another extent': lambda records: records.__setitem__(0, (records[0][0], 20, records[0][2])),
        }.items():
            fx = self.build()
            edit(fx.obj.vfe_tables['_ZTV4Twig'])
            with self.subTest(label), self.assertRaisesRegex(inplace.LinkError, record):
                staged(fx)

    def test_one_object_proposes_one_table(self):
        def another_table(p):  # a second class whose deleting destructor is also emitted in a null cell
            section = p.section('.constdata__ZTV5Other', bytes(12), group='_ZTV5Other')
            member = p.section('i._ZN5OtherD0Ev', word(RET), True)
            member.mapping = [(0, '$a')]
            p.symbol('_ZTV5Other', 12, 'STT_OBJECT', section.index)
            p.edge(section, 8, p.symbol('_ZN5OtherD0Ev', 4, 'STT_FUNC', member.index))
            p.extra_groups.append((p.section('.group._ZTV5Other', b''), '_ZTV5Other', [section.index]))
        self.refuses('requires a single attested direct object/table', tweak=another_table, bind={'_ZTV5Other': {'address': TBL + 0x40}})
        _, (action,) = staged(self.build(tweak=another_table))  # an unbound table proposes nothing
        self.assertEqual(action['vtable'], '_ZTV4Twig')

    def test_a_second_record_naming_an_erased_type_is_not_structural(self):
        fx = self.build()
        info = fx.parts.info.index
        fx.obj.vfe_nonalloc_targets.add((info, '_ZTI4Twig', 999, 'tableinfo'))  # another class's record names the descriptor
        with self.assertRaisesRegex(inplace.LinkError, 'nonallocated relocation is not a structural'):
            staged(fx)
        fx = self.build()
        _, (action,) = staged(fx)  # the table's own record (always present) is the only one that may name it
        self.assertEqual(action['symbols'], ['_ZN4TwigD0Ev'])

    def test_a_nonallocated_record_is_structural_only_in_its_exact_role(self):
        refusal = 'nonallocated relocation is not a structural'
        for label, record in {
            'a call record naming a type name': lambda p, own: (p.str_info.index, '_ZTS4Twig', 999, 'callinfo'),
            'a call record naming the absent function': lambda p, own: (p.dead.index, '_ZN4TwigD0Ev', 999, 'callinfo'),
            "another role in the table's own record": lambda p, own: (p.info.index, '_ZTI4Twig', own, 'other'),
            'a call-record owner that is a descriptor': lambda p, own: (p.info.index, '', 999, 'callinfo_owner'),
            'an unnamed reference to the absent function': lambda p, own: (p.dead.index, '', 999, 'debug_info'),
            'a reference by name from no section': lambda p, own: ('SHN_UNDEF', '_ZN4TwigD0Ev', 999, 'debug_info'),
            'a frame entry for a descriptor': lambda p, own: (p.info.index, '_ZTI4Twig', 999, 'debug_fde:4'),
        }.items():
            fx = self.build()
            fx.obj.vfe_nonalloc_targets.add(record(fx.parts, fx.obj.vfe_tables['_ZTV4Twig'][0][0]))
            with self.subTest(label), self.assertRaisesRegex(inplace.LinkError, refusal):
                staged(fx)

    def test_an_annotation_the_parser_does_not_recognize_grants_nothing(self):
        # Without the recognized header and table record T3 is never attempted: the ordinary refusal stands.
        def header(section, **fields):
            return lambda p: p.headers[getattr(p, section).index].update(fields)

        def record_word(index, value):
            return lambda p: setattr(p.vfe, 'data', p.vfe.data[:4 * index] + word(value) + p.vfe.data[4 * index + 4:])

        def edge(at, **fields):
            return lambda p: [setattr(next(r for r in p.vfe.relocs if r.offset == at), k, v(p) if callable(v) else v)
                              for k, v in fields.items()]
        for label, tweak in {
            'header flagged allocated': header('header', flags=2),
            'header of another type': header('header', type=7),
            'header with a nonzero word': lambda p: setattr(p.header, 'data', word(1)),
            'record of another type': header('vfe', type=7),
            'record outside its group': header('vfe', flags=0),
            'record longer than its layout': lambda p: [setattr(p.vfe, 'data', p.vfe.data + word(0)), setattr(p.vfe, 'size', 60)],
            'record of another layout': record_word(2, 3),
            'record with a relocation moved': edge(0, offset=4),
            'record with a relocation of another type': edge(0, type=inplace.R_ARM_PREL31),
            'record naming another table': edge(0, symbol=lambda p: p.ids[1]),
            'record naming another class': edge(12, symbol=lambda p: p.ids[3]),
            'record whose base is not a descriptor': edge(28, symbol=lambda p: p.ids[4]),
            'record whose base is the class': edge(28, symbol=lambda p: p.ids[1]),
            'record naming a base that is not an object': edge(28, symbol=lambda p: p.symbol('_ZTI5Other', 0, 'STT_NOTYPE', 'SHN_UNDEF')),
            'record naming another class at its second place': edge(40, symbol=lambda p: p.ids[3]),
            'record naming a base at an offset': edge(28, symbol=lambda p: [s := p.symbol('_ZTI5Other', 0, 'STT_OBJECT', 'SHN_UNDEF'),
                                                                            setattr(s, 'value', 4)][0]),
        }.items():
            with self.subTest(label):
                fx = self.build(tweak=tweak)
                self.assertEqual(fx.obj.vfe_tables, {})
                with self.assertRaisesRegex(inplace.LinkError, r'^(?!T3:)'):
                    fx.linker.link(fx.obj)
                self.assertEqual(fx.linker.t3_members, [])


@unittest.skipUnless(toolchain.armcc_exe(base.GAME_PROFILE.compiler).is_file() and (ROOT/'orig/code.bin').is_file(),
                     'requires configured game compiler and owned original')
class RenderContextTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        tmp = tempfile.TemporaryDirectory()
        cls.addClassCleanup(tmp.cleanup)
        cls.root = Path(tmp.name)
        header = ROOT/'include/nw/gfx/gfx_RenderContext.h'
        source = header.read_text()
        # A test-only declaration, not a production header change or a copied game body.
        if '~RenderContext();' not in source:
            source = source.replace('NW_DISALLOW_COPY_AND_ASSIGN(RenderContext);',
                                    'NW_DISALLOW_COPY_AND_ASSIGN(RenderContext);\npublic: virtual ~RenderContext();')
        source = re.sub(r'(?m)^#include "([^"]+)"', lambda m: f'#include "{(header.parent/m[1]).resolve()}"', source)
        (cls.root/'test_render.h').write_text(source)
        cls.objects = {}
        for name, src in {
            'owner': SOURCE,
            'reference': SOURCE + f'extern "C" void {D0}(); void (*retained)() = {D0};\n',
            'foreign': f'extern "C" void {D0}(); void (*foreign_reference)() = {D0};\n',
            'rtti': SOURCE + f'extern "C" char type_ref[] __asm("_ZTI{CLASS}"); void *retained_type = type_ref;\n',
            # The compiler's own call records: `delete p` calls virtual slot 1 (the deleting destructor), `p->~C()` slot 0.
            'deleter': OPEN_DELETE + SOURCE + 'void erase(nw::gfx::RenderContext* p) { delete p; }\n',
            'destroyer': SOURCE + 'void destroy(nw::gfx::RenderContext* p) { p->~RenderContext(); }\n',
            'caller': OPEN_DELETE + '#include <preinclude.h>\n#include "test_render.h"\nvoid erase(nw::gfx::RenderContext* p) { delete p; }\n',
            # A unit that only takes pointers to virtual members: the compiler's object-wide member-pointer record.
            'pmf': 'struct Bough { virtual ~Bough(); virtual void sway(); virtual void creak(); };\n'
                   'typedef void (Bough::*Motion)();\nMotion motions[] = { &Bough::sway, &Bough::creak };\n',
        }.items():
            path = cls.root/(name + '.cpp'); path.write_text(src)
            cls.objects[name] = cls.root/(name + '.o')
            toolchain.compile_source(base.GAME_PROFILE, path, cls.objects[name], cache=False)
        # Independent constructor vptr installation and native member-destruction order;
        # these fixed identities are not read out of the candidate table.
        bindings = {D1: {'address': AT, 'kind': 'function'}, D2: {'address': AT, 'kind': 'function'},
                    TABLE: {'address': VT, 'kind': 'data'}}
        overlay = cls.root/'names.json'; overlay.write_text(json.dumps({'symbols':bindings}))
        cls.ctx = match.Context(ROOT/'config/catalogue.json', MODEL, overlay)

    def obj(self, name='owner', data=None):
        return inplace.ObjectFile(self.objects[name], data=data, input_kind='object', vfe_annotations=True)

    def linker(self, model=MODEL, memory=None):
        im = memory or self.ctx.image
        return inplace.InPlaceLinker(im, self.ctx.functions, self.ctx.resolver, im.bss, model)

    def composition(self, names):
        objects = [self.obj(n) for n in names]
        units = [{'source':n + '.cpp'} for n in names]
        return build.prepare_unit_objects(objects, units, self.ctx.image, self.ctx.functions,
                                          self.ctx.resolver, inplace.linker_model(MODEL), 'none')

    def test_complete_retained_destructor_and_class_rtti_closure(self):
        with self.assertRaisesRegex(inplace.LinkError, 'still referenced'):
            self.linker(PREVIOUS).link(self.obj())
        linker = self.linker(); linked = linker.link(self.obj()); a, = linker.t3_members
        self.assertEqual((a['symbols'], a['slot_index'], a['zeroed_offsets']), ([D0], 1, [4, 12]))
        self.assertEqual({r['section'] for r in a['rtti_sections']}, {
            '.constdata_' + prefix + name for name in (CLASS, 'N2nw3gfx9GfxObjectE') for prefix in ('_ZTI', '_ZTS')})
        for key, address, size in [('table_section', VT, 16), ('witness_section', AT, 360)]:
            placement, contents = linked[a[key]]
            self.assertTrue(placement.base == address and contents == self.ctx.image.read(address, size))
        self.assertFalse(({a['section_index']} | {r['index'] for r in a['rtti_sections']}) & linked.keys())

    def test_additional_allocated_reference_to_d0_is_not_erased(self):
        with self.assertRaisesRegex(inplace.LinkError, 'another allocated reference'):
            self.linker().link(self.obj('reference'))

    def test_retained_reference_to_a_descriptor_is_not_erased(self):
        with self.assertRaisesRegex(inplace.LinkError, 'another allocated reference'):
            self.linker().link(self.obj('rtti'))

    def test_swapped_slot_identities_are_not_accepted(self):
        data = bytearray(self.objects['owner'].read_bytes()); elf = ELFFile(io.BytesIO(data))
        rel = elf.get_section_by_name('.rel.constdata_' + TABLE)
        info = {r['r_offset']:rel['sh_offset'] + i*rel['sh_entsize'] + 4 for i,r in enumerate(rel.iter_relocations())}
        x, y = info[8], info[12]; data[x:x+4], data[y:y+4] = data[y:y+4], data[x:x+4]
        with self.assertRaisesRegex(inplace.LinkError, 'nonadjacent D1/D0'):
            self.linker().link(self.obj(data=bytes(data)))

    def test_possible_placement_even_outside_identified_function_entries_vetoes(self):
        im = self.ctx.image; p = im.layout.text.address + 4
        data = bytearray(im.code); struct.pack_into('<I', data, im.layout.file_offset(p),
                                                   0xea000000 | (((AT - p - 8)//4) & 0xffffff))
        with self.assertRaisesRegex(inplace.LinkError, 'possible retained placement'):
            self.linker(memory=image.Image(bytes(data), im.layout)).link(self.obj())

    def test_existing_type_name_even_without_symbol_vetoes(self):
        im = self.ctx.image; p = im.layout.rodata.address
        data = bytearray(im.code); start = im.layout.file_offset(p); name = CLASS.encode() + b'\0'
        data[start:start+len(name)] = name
        with self.assertRaisesRegex(inplace.LinkError, 'RTTI name has original placement'):
            self.linker(memory=image.Image(bytes(data), im.layout)).link(self.obj())

    def test_the_compilers_call_records_name_the_slot_a_retained_function_may_call(self):
        records = lambda name: sorted(entries for _, entries in self.obj(name).vfe_calls.values())
        # The retained destructor itself frees through its allocator (slot 3) and destroys its base (slot 0).
        destructor = (('_ZTIN2nw2os10IAllocatorE', 0x8), ('_ZTIN2nw3gfx9GfxObjectE', 0x1))
        self.assertEqual(records('owner'), [destructor])
        self.assertEqual(records('deleter'), sorted([destructor, ((f'_ZTI{CLASS}', 0x2),)]))
        self.assertEqual(records('destroyer'), sorted([destructor, ((f'_ZTI{CLASS}', 0x1),)]))
        # A retained `delete p` may call slot 1, the very cell T3 would remove; an explicit `p->~C()` calls slot 0 only.
        def proof(name):  # the T3 proof alone: the extra function of these objects has no original to be placed at
            linker, obj = self.linker(), self.obj(name).resolve_definitions(nonallocated_comdat_signatures=True)
            linker._retained_sections = linker._retention_sections(obj)
            return vfe.stage(linker, obj, {})[1]
        with self.assertRaisesRegex(inplace.LinkError, 'may use the eliminated slot'):
            proof('deleter')
        self.assertEqual([a['symbols'] for a in proof('destroyer')], [[D0]])
        self.assertEqual([a['symbols'] for a in proof('owner')], [[D0]])

    def test_a_foreign_unit_that_deletes_the_class_vetoes(self):
        self.assertEqual(sorted(entries for _, entries in self.obj('caller').vfe_calls.values()), [((f'_ZTI{CLASS}', 0x2),)])
        self.assertEqual(self.obj('caller').vfe_tables, {})
        with self.assertRaisesRegex(build.BuildError, 'foreign reference or definition|may use the eliminated slot'):
            self.composition(['owner', 'caller'])

    def test_the_compilers_member_function_pointer_record_is_decoded_and_spares_an_unrelated_class(self):
        # `&Bough::sway` and `&Bough::creak` are slots 2 and 3 after the two destructors; no function owns the record.
        self.assertEqual(list(self.obj('pmf').vfe_calls.values()), [(None, (('_ZTI5Bough', 0xc),))])
        _, plans = self.composition(['owner', 'pmf'])
        self.assertEqual([a['symbols'] for a in plans[0]['t3_actions']], [[D0]])

    def test_foreign_reference_and_duplicate_group_cannot_authorize(self):
        for names, error in ((['owner', 'foreign'], 'foreign reference'), (['owner','owner'], 'foreign COMDAT')):
            with self.subTest(names=names), self.assertRaisesRegex(build.BuildError, error):
                self.composition(names)

    def test_composition_and_tampered_receipt(self):
        objects, plans = self.composition(['owner']); plan, = plans
        aggregate = inplace.ObjectFile.combine(objects, ['owner.cpp']); linker = self.linker(); linked = linker.link(aggregate)
        self.assertEqual(linker.t3_members, [])
        indices = {local:i for i,local in aggregate.section_input_indices.items()}
        comparisons = build.t3_witnesses(plan, indices, linked, 0, self.ctx.image)
        unit = {'source':'owner.cpp', 't3_authorization_count':1, 't3_actions':plan['t3_actions'],
                't3_witness_comparisons':comparisons}
        digest = lambda value: re.fullmatch('[0-9a-f]{64}', value or '') is not None
        self.assertTrue(accept.t3_unit_valid(unit, digest))
        for key, value in [('status', 'mismatch'), ('size', 4), ('section_index', 999), ('sha256', '0'*64)]:
            with self.subTest(key=key):
                forged = copy.deepcopy(unit); forged['t3_witness_comparisons'][1][key] = value
                self.assertFalse(accept.t3_unit_valid(forged, digest))
        with self.assertRaisesRegex(build.BuildError, 'owner, address and extent'):
            build.t3_witnesses(plan, indices, linked, 1, self.ctx.image)
