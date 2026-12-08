"""T3: real compiler input, direct negative controls, composition vetoes and fresh-receipt closure.
No object, original instruction, image range, or proposed binding is installed in the ledger.
"""
from __future__ import annotations

import copy
import io
import json
import re
import struct
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import patch

from elftools.elf.elffile import ELFFile
from tests import test_inplace as base
from tests.elf_fixture import serialize_object
from tests import test_build_u1_v16 as build_fixtures
import accept
import build
import image
import inplace
import match
import toolchain

MODEL = 'armlink5-inline-branchnop-v22'
PREVIOUS = 'armlink5-inline-branchnop-v21'
ROOT = Path(__file__).resolve().parents[1]
CLASS = 'N2nw3gfx13RenderContextE'
TABLE = '_ZTV' + CLASS
D1 = '_ZN2nw3gfx13RenderContextD1Ev'
D0 = D1.replace('D1Ev', 'D0Ev')
D2 = D1.replace('D1Ev', 'D2Ev')
AT, VT = 0x1c6440, 0x223e70
SOURCE = '#include <preinclude.h>\n#include "test_render.h"\nnamespace nw { namespace gfx { RenderContext::~RenderContext() {} } }\n'


class V22PolicyTest(unittest.TestCase):
    def test_no_prior_model_can_remove_a_virtual_slot(self):
        self.assertEqual(vars(inplace.linker_model(MODEL)),
                         vars(inplace.linker_model(PREVIOUS)) | {'name': MODEL, 'witnessed_vfe': True,
                                                                'arithmetic_nzcv': True})
        self.assertFalse(any(p.witnessed_vfe or p.arithmetic_nzcv for n,p in inplace.LINKER_MODELS.items()
                             if n != MODEL))
        self.assertNotEqual(inplace.DEFAULT_LINKER_MODEL, MODEL)

    def test_signed_getter_needs_a_complete_new_arithmetic_flags_definition(self):
        from tests.test_linker_v21 import decode
        def result(model, operation):
            # Authored fixture: getter result in r0; define flags; BLE has two return paths.
            words = [0xe1d000d0, operation, 0xda000000, 0xe12fff1e, 0xe12fff1e]
            p = inplace.linker_model(model)
            return inplace.arm_call_abi_context(decode(words), base.BASE, {inplace.cs_arm.ARM_REG_R0},
                inplace.cs_arm.ARM_CC_AL, bounded_switches=p.bounded_switches, arithmetic_nzcv=p.arithmetic_nzcv)
        subs = 0xe2505000
        self.assertEqual(result(PREVIOUS, subs), 'reads_flags')
        self.assertEqual(result(MODEL, subs), 'consistent')
        for op in (0xe2405000, 0x12505000, 0xe1b05000, 0xe2b05000, 0xe0505060, 0xe7945060):
            # SUB without S; conditional SUBS; partial MOVS; ADCS, a subtraction or
            # a load with an RRX operand consume incoming carry before the branch.
            with self.subTest(op=op):
                self.assertEqual(result(MODEL, op), 'reads_flags')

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


class PortableT3Test(unittest.TestCase):
    """Independent ELF and memory fixture: the core rule must run without armcc or game files."""
    def fixture(self, *, extra_reference=False, missing_base=False, switched=False):
        word = lambda *v: struct.pack('<' + 'I'*len(v), *v)
        vt, d1, d0 = '_ZTV4Twig', '_ZN4TwigD1Ev', '_ZN4TwigD0Ev'
        names = [vt, '_ZTI4Twig', '_ZTS4Twig', '_ZTI4Leaf', '_ZTS4Leaf']
        sections, symbols, headers = {}, [], {}

        def section(name, data, executable=False, group=None):
            i = len(sections) + 1
            sec = inplace.Section(i, name, data, len(data), False, executable, False, align=4, comdat=group)
            sections[i] = sec
            return sec

        def symbol(name, size, kind, index):
            s = inplace.Symbol(name, 0, size, kind, 'STB_GLOBAL', index)
            symbols.append(s)
            return s

        def edge(sec, off, s, kind=inplace.R_ARM_ABS32):
            sec.relocs.append(inplace.Reloc(off, kind, s))

        groups = [section('.group.' + n, b'') for n in names]
        header = section('.arm_vfe_header', word(0))
        headers[header.index] = {'flags':0}
        vfe = section('.arm_vfe_vtableinfo' + vt, word(0, 4, 2, 0, 1, 2, 0, 0, 0, 1, 0, 1, 2, 0), group=vt)
        headers[vfe.index] = {'flags':0x200}
        objects = [section('.constdata_' + n, data, group=n) for n, data in
                   zip(names, (bytes(16), word(8,0,0), b'4Twig\0', word(8,0), b'4Leaf\0'))]
        table, info, _, base_info, _ = objects
        ids = [symbol(n, s.size, 'STT_OBJECT', s.index) for n,s in zip(names,objects)]
        for off, target in zip((0,12,28,40), (ids[0],ids[1],ids[3],ids[1])):
            edge(vfe, off, target)
        for sec, tag, string in ((info,'20__si_class_type_infoE',ids[2]), (base_info,'17__class_type_infoE',ids[4])):
            edge(sec, 0, symbol('_ZTVN10__cxxabiv1' + tag, 0, 'STT_OBJECT', 'SHN_UNDEF'))
            edge(sec, 4, string)
        parent = symbol('_ZTI5Other', 0, 'STT_OBJECT', 'SHN_UNDEF') if missing_base else ids[3]
        edge(info, 8, parent)
        # Authored synthetic A32: load AP literal, store it in receiver, return. No private bytes.
        kept = section('i.' + d1, word(0xe59f1004, 0xe5801000, 0xe12fff1e, 8), True)
        kept.mapping = [(0,'$a'), (12,'$d')]
        dead = section('i.' + d0, word(0xeafffffe), True)
        dead.mapping = [(0,'$a')]
        live_fn = symbol(d1, 12, 'STT_FUNC', kept.index)
        dead_fn = symbol(d0, 4, 'STT_FUNC', dead.index)
        edge(kept, 12, ids[0]); edge(dead, 0, live_fn, inplace.R_ARM_JUMP24)
        edge(table, 4, ids[1]); edge(table, 8, dead_fn if switched else live_fn)
        edge(table, 12, live_fn if switched else dead_fn)
        if extra_reference:
            edge(section('.unrelated', word(0)), 0, dead_fn)
        # Real SHT_GROUPs precede their members. The serializer appends three local
        # mapping symbols before our globals; compute signature indices from this ELF's symtab.
        raw = SimpleNamespace(sections=sections, symbols=symbols)
        elf = ELFFile(io.BytesIO(serialize_object(raw, headers=headers)))
        indices = {s.name: i for i, s in enumerate(elf.get_section_by_name('.symtab').iter_symbols())}
        for grp, s, n in zip(groups, objects, names):
            members = [s.index, vfe.index] if s is table else [s.index]
            data = word(1, *members)
            headers[grp.index] = {'type':17, 'flags':0, 'entsize':4, 'size':len(data), 'data':data,
                                  'link':elf.get_section_index('.symtab'),
                                  'info':indices[n]}
        payload = serialize_object(raw, headers=headers)
        obj = inplace.ObjectFile(Path('twig.o'), data=payload, input_kind='object', vfe_annotations=True)
        obj.fixture_bytes = payload
        mem = base.Memory(); mem.code = mem.mem; mem.bss = (0x200000, 0x201000)
        fn, tbl = base.BASE + 32, base.TABLE_AT
        mem.layout = SimpleNamespace(text=SimpleNamespace(address=base.BASE,size=128,mapped_size=128),
                                     rodata=SimpleNamespace(address=tbl,size=128),
                                     file_offset=lambda a: a - base.BASE)
        mem.write(fn, kept.data[:12] + word(tbl + 8)); mem.write(tbl, word(0,0,fn,0))
        funcs = {fn:{'address':fn, 'kind':'function', 'isa':'arm', 'size':16, 'code_ranges':[(fn,fn+12)]}}
        resolver = inplace.Resolver(funcs, {vt:{'address':tbl}, d1:{'address':fn}})
        return obj, inplace.InPlaceLinker(mem, funcs, resolver, mem.bss, MODEL)

    def test_exact_witness_and_negative_controls_without_owned_assets(self):
        obj, linker = self.fixture()
        linked = linker.link(obj); a, = linker.t3_members
        self.assertEqual(a['zeroed_offsets'], [4,12])
        self.assertEqual({r['section'] for r in a['rtti_sections']}, {
            '.constdata_' + tag + name for tag in ('_ZTI','_ZTS') for name in ('4Twig','4Leaf')})
        self.assertEqual(linked[a['table_section']][1], linker.image.read(base.TABLE_AT, 16))
        for kw,reason in [({'extra_reference':True}, 'another allocated reference'),
                          ({'missing_base':True}, 'base-type annotation'),
                          ({'switched':True}, 'nonadjacent D1/D0')]:
            obj, linker = self.fixture(**kw)
            with self.subTest(kw=kw), self.assertRaisesRegex(inplace.LinkError, reason):
                linker.link(obj)

    def test_possible_branchnop_is_an_absence_veto(self):
        obj, linker = self.fixture()
        linker.image.write(base.BASE + 28, struct.pack('<I', 0xe1a00000))
        with self.assertRaisesRegex(inplace.LinkError, 'possible retained placement'):
            linker.link(obj)

    def test_two_synthetic_full_receipts_require_the_same_owner_and_both_readbacks(self):
        # Use the existing tiny build harness; no real game build, packer or ledger write.
        fixture = build_fixtures.PerUnitU1BuildTest(); fixture.setUp(); self.addCleanup(fixture.doCleanups)
        obj, linker = self.fixture()
        mem = linker.image; mem.sha256 = build.sha256_bytes(mem.code)
        unit = {'source':'src/owner.cpp', 'profile':'game', 'functions':['_ZN4TwigD1Ev']}
        fixture.matches.write_text(json.dumps({'units':[unit]}))
        fixture.catalogue.update(image_sha256=mem.sha256, functions=list(linker.functions.values()))
        fixture.names.clear(); fixture.names.update(linker.resolver.names)
        (fixture.root/'tools').mkdir()
        for path in build.linker_models.V22_BUILD_HARNESS:
            (fixture.root/path).symlink_to(ROOT/path)

        def compile_input(profile, source, output, *, cache):
            self.assertFalse(cache)
            output.parent.mkdir(parents=True)
            output.write_bytes(obj.fixture_bytes)
            output.with_suffix('.d').write_text(f'{output}: {source}\n{output}: {fixture.root / "header.h"}\n')
            return False

        with patch.object(build.image_mod.Image, 'load', return_value=mem), \
             patch.object(build.toolchain, 'compile_source', side_effect=compile_input):
            receipts = [build.build(n, fixture.matches, jobs=1, linker_model=MODEL) for n in ('a','b')]
        for receipt in receipts:
            self.assertTrue(accept.build_receipt_scope_valid(receipt, MODEL))
            self.assertEqual(receipt['units'][0]['t3_authorization_count'], 1)
        self.assertEqual(accept.t3_identity(receipts[0]), accept.t3_identity(receipts[1]))
        for where, key in [('inputs','t3_stage'), ('unit','t3_actions'), ('unit','t3_witness_comparisons')]:
            forged = copy.deepcopy(receipts[0])
            del (forged['inputs'] if where == 'inputs' else forged['units'][0])[key]
            self.assertFalse(accept.build_receipt_scope_valid(forged, MODEL))
        for key, value in [('cache_hit', True), ('source_sha256', 'f'*64)]:
            forged = copy.deepcopy(receipts[1])
            forged['units'][0][key] = value
            if key == 'cache_hit':
                self.assertFalse(accept.build_receipt_scope_valid(forged, MODEL))
            else:
                self.assertNotEqual(accept.t3_identity(receipts[0]), accept.t3_identity(forged))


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
