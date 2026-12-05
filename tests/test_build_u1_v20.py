"""V20 non-allocated COMDAT member signature deduplication with injective nested-combine keys."""
from __future__ import annotations

import copy
import struct
import unittest
from pathlib import Path
from unittest.mock import patch

from tests import test_build_u1_v16 as fixture_module
from tests import test_build_u1_v18 as previous

accept = previous.accept
build = previous.build
inplace = previous.inplace
MODEL = "armlink5-inline-branchnop-v20"


def _make_nonalloc_comdat_elf(path: Path, sym_name: str, *,
                              group_sig: str | None = None,
                              sym_val: int = 0, sym_size: int = 0,
                              sym_type: int = 1, sym_bind: int = 1,
                              sym_vis: int = 0,
                              group_flags: int = 1,
                              sec_name: bytes = b".debug_frame",
                              sec_flags: int = 0x200,
                              include_group: bool = True,
                              ref_from_text: bool = False) -> bytes:
    """Build a minimal valid EM_ARM ET_REL ELF with one .text function and one non-allocated
    section optionally belonging to an SHT_GROUP (mirroring ARMCC 4.1/5.04's .debug_frame
    COMDAT group member alongside __ARM_common_memcpy4_5)."""
    gsig = group_sig if group_sig is not None else sym_name
    has_comdat_text = include_group and gsig != sym_name
    comdat_text_name = b"i." + gsig.encode() if has_comdat_text else b""
    shnames = [b"", b".text", sec_name]
    comdat_shndx = None
    if has_comdat_text:
        comdat_shndx = len(shnames)
        shnames.append(comdat_text_name)
    group_shndx = None
    if include_group:
        group_shndx = len(shnames)
        shnames.append(b".group")
    symtab_shndx = len(shnames)
    shnames.append(b".symtab")
    strtab_shndx = len(shnames)
    shnames.append(b".strtab")
    shstrtab_shndx = len(shnames)
    shnames.append(b".shstrtab")
    if ref_from_text:
        shnames.append(b".rel.text")

    shstrtab = bytearray()
    shname_off = {}
    for n in shnames:
        shname_off[n] = len(shstrtab)
        shstrtab += n + b"\x00"

    func_name = f"fn_{path.stem}".encode()
    strtab = bytearray(b"\x00")
    func_off = len(strtab)
    strtab += func_name + b"\x00"
    sym_off = len(strtab)
    strtab += sym_name.encode() + b"\x00"
    gsig_off = sym_off if gsig == sym_name else len(strtab)
    if gsig != sym_name:
        strtab += gsig.encode() + b"\x00"

    text_data = struct.pack("<I", 0xE12FFF1E)  # bx lr
    debug_data = b"\x00" * 8
    if include_group:
        members = (comdat_shndx, 2) if has_comdat_text else (2,)
        group_data = struct.pack(f"<{1 + len(members)}I", group_flags, *members)
    else:
        group_data = b""

    def sym_entry(name_off, val, size, bind, stype, vis, shndx):
        return struct.pack("<IIIBBH", name_off, val, size, (bind << 4) | (stype & 0xf), vis & 0x3, shndx)

    # Local symbols must precede globals in ELF symtab (sh_info = first global index).
    local_syms = [sym_entry(0, 0, 0, 0, 0, 0, 0)]
    global_syms = [
        sym_entry(func_off, 0, 4, 1, 2, 0, 1),                                  # unique func in .text
        sym_entry(sym_off, sym_val, sym_size, sym_bind, sym_type, sym_vis, 2),  # target in nonalloc sec
    ]
    if has_comdat_text:
        # Mirror real ARMCC: distinct group signature symbol in SHF_GROUP|SHF_ALLOC|SHF_EXECINSTR section.
        # For non-COMDAT group_flags != 1 negative tests, use STB_LOCAL so combine() reaches resolve_definitions().
        if group_flags == 1:
            global_syms.append(sym_entry(gsig_off, 0, 4, 1, 2, 2, comdat_shndx))
            group_sym_idx = len(local_syms) + len(global_syms) - 1
        else:
            local_syms.append(sym_entry(gsig_off, 0, 4, 0, 2, 2, comdat_shndx))
            group_sym_idx = len(local_syms) - 1
    else:
        group_sym_idx = len(local_syms) + 1  # sym_name
    target_sym_idx = len(local_syms) + 1
    first_global = len(local_syms)
    symtab = b"".join(local_syms + global_syms)
    rel_text = struct.pack("<II", 0, (target_sym_idx << 8) | 2) if ref_from_text else b""  # R_ARM_ABS32

    sections_payload = [
        (b"", 0, 0, 0, 0, 0, 0, b""),
        (b".text", 1, 0x6, 0, 0, 4, 0, text_data),
        (sec_name, 1, sec_flags, 0, 0, 4, 0, debug_data),
    ]
    if has_comdat_text:
        sections_payload.append((comdat_text_name, 1, 0x206, 0, 0, 4, 0, text_data))
    if include_group:
        sections_payload.append((b".group", 17, 0, symtab_shndx, group_sym_idx, 4, 4, group_data))
    sections_payload.extend([
        (b".symtab", 2, 0, strtab_shndx, first_global, 4, 16, symtab),
        (b".strtab", 3, 0, 0, 0, 1, 0, bytes(strtab)),
        (b".shstrtab", 3, 0, 0, 0, 1, 0, bytes(shstrtab)),
    ])
    if ref_from_text:
        sections_payload.append((b".rel.text", 9, 0, symtab_shndx, 1, 4, 8, rel_text))

    offset = 52
    shdrs = []
    body = bytearray()
    for name, stype, sflags, slink, sinfo, salign, sentsz, payload in sections_payload:
        if payload:
            pad = (-offset) % max(1, salign)
            body += b"\x00" * pad
            offset += pad
            sec_off = offset
            body += payload
            offset += len(payload)
        else:
            sec_off = 0
        shdrs.append(struct.pack(
            "<10I", shname_off[name], stype, sflags, 0, sec_off, len(payload),
            slink, sinfo, salign, sentsz
        ))

    shoff = offset
    ehdr = struct.pack(
        "<16sHHIIIIIHHHHHH",
        b"\x7fELF\x01\x01\x01" + b"\x00" * 9,
        1, 40, 1, 0, 0, shoff, 0x05000000, 52, 0, 0, 40, len(shdrs), shstrtab_shndx,
    )
    return ehdr + bytes(body) + b"".join(shdrs)


class NonallocatedComdatSignaturesV20Test(unittest.TestCase):
    def test_v20_registration_and_retired_v19(self):
        v18 = inplace.linker_model("armlink5-inline-branchnop-v18")
        v20 = inplace.linker_model(MODEL)
        for key, value in vars(v18).items():
            if key not in ("name", "nonallocated_comdat_signatures"):
                self.assertEqual(getattr(v20, key), value)
        self.assertFalse(v18.nonallocated_comdat_signatures)
        self.assertTrue(v20.nonallocated_comdat_signatures)
        self.assertTrue(all(not m.nonallocated_comdat_signatures
                            for name, m in inplace.LINKER_MODELS.items() if name != MODEL))
        self.assertNotIn("armlink5-inline-branchnop-v19", inplace.LINKER_MODELS)
        self.assertIn("armlink5-inline-branchnop-v19", inplace.RETIRED_LINKER_MODELS)
        self.assertEqual(inplace.DEFAULT_LINKER_MODEL, "armlink5-inline-branchnop-v2")

    def test_v20_deduplicates_identical_nonallocated_comdat_while_v18_refuses(self):
        sig = "__ARM_grp_.debug_frame$__ARM_common_memcpy4_5"
        grp = "__ARM_common_memcpy4_5"
        obj_a = inplace.ObjectFile(Path("a.o"), data=_make_nonalloc_comdat_elf(Path("a.o"), sig, group_sig=grp, sym_vis=2), input_kind="object")
        obj_b = inplace.ObjectFile(Path("b.o"), data=_make_nonalloc_comdat_elf(Path("b.o"), sig, group_sig=grp, sym_vis=2), input_kind="object")
        for pair in ([obj_a, obj_b], [obj_b, obj_a]):
            combined = inplace.ObjectFile.combine(pair)
            with self.assertRaisesRegex(inplace.LinkError, "ambiguous supplied definitions"):
                combined.resolve_definitions(nonallocated_comdat_signatures=False)
            resolved = combined.resolve_definitions(nonallocated_comdat_signatures=True)
            self.assertEqual(len(resolved.definition_namespace[sig]), 2)

    def test_v20_nested_combine_injective_keys_refuse_collisions(self):
        """Regression for linker-v19 F01 (claude + codex): nested ObjectFile.combine() must
        never allow an ungrouped or different-group nonallocated symbol to collide with a valid
        nonallocated COMDAT key."""
        sig = "__ARM_grp_.debug_frame$__ARM_common_memcpy4_5"
        valid_a = inplace.ObjectFile(Path("a.o"), data=_make_nonalloc_comdat_elf(Path("a.o"), sig, group_sig="grp_A"), input_kind="object")
        valid_b = inplace.ObjectFile(Path("b.o"), data=_make_nonalloc_comdat_elf(Path("b.o"), sig, group_sig="grp_A"), input_kind="object")
        ungrouped = inplace.ObjectFile(Path("u.o"), data=_make_nonalloc_comdat_elf(Path("u.o"), sig, include_group=False, sec_flags=0), input_kind="object")
        diff_group = inplace.ObjectFile(Path("d.o"), data=_make_nonalloc_comdat_elf(Path("d.o"), sig, group_sig="grp_B"), input_kind="object")

        # Valid nested combine succeeds
        nested_valid = inplace.ObjectFile.combine([inplace.ObjectFile.combine([valid_a]), valid_b])
        resolved = nested_valid.resolve_definitions(nonallocated_comdat_signatures=True)
        self.assertEqual(len(resolved.definition_namespace[sig]), 2)

        # Nested ungrouped vs valid COMDAT MUST refuse in every nesting order
        for combo in (
            inplace.ObjectFile.combine([inplace.ObjectFile.combine([valid_a]), ungrouped]),
            inplace.ObjectFile.combine([inplace.ObjectFile.combine([ungrouped]), valid_a]),
            inplace.ObjectFile.combine([inplace.ObjectFile.combine([valid_a]), inplace.ObjectFile.combine([ungrouped])]),
        ):
            with self.assertRaisesRegex(inplace.LinkError, "ambiguous supplied definitions"):
                combo.resolve_definitions(nonallocated_comdat_signatures=True)

        # Nested different COMDAT signature MUST refuse in every nesting order
        for combo in (
            inplace.ObjectFile.combine([inplace.ObjectFile.combine([valid_a]), diff_group]),
            inplace.ObjectFile.combine([inplace.ObjectFile.combine([diff_group]), valid_a]),
            inplace.ObjectFile.combine([inplace.ObjectFile.combine([valid_a]), inplace.ObjectFile.combine([diff_group])]),
        ):
            with self.assertRaisesRegex(inplace.LinkError, "ambiguous supplied definitions"):
                combo.resolve_definitions(nonallocated_comdat_signatures=True)

    def test_v20_visibility_binding_metadata_and_relocation_vetoes(self):
        sig = "__ARM_grp_.debug_frame$__ARM_common_memcpy4_5"
        grp = "__ARM_common_memcpy4_5"
        # All 4 visibilities x global/weak: equal accepted, mismatched refused
        for bind in (1, 2):
            for vis in range(4):
                a = inplace.ObjectFile(Path("a.o"), data=_make_nonalloc_comdat_elf(Path("a.o"), sig, group_sig=grp, sym_bind=bind, sym_vis=vis), input_kind="object")
                b = inplace.ObjectFile(Path("b.o"), data=_make_nonalloc_comdat_elf(Path("b.o"), sig, group_sig=grp, sym_bind=bind, sym_vis=vis), input_kind="object")
                self.assertEqual(len(inplace.ObjectFile.combine([a, b]).resolve_definitions(nonallocated_comdat_signatures=True).definition_namespace[sig]), 2)
                c = inplace.ObjectFile(Path("c.o"), data=_make_nonalloc_comdat_elf(Path("c.o"), sig, group_sig=grp, sym_bind=bind, sym_vis=(vis + 1) % 4), input_kind="object")
                with self.assertRaisesRegex(inplace.LinkError, "ambiguous supplied definitions"):
                    inplace.ObjectFile.combine([a, c]).resolve_definitions(nonallocated_comdat_signatures=True)

        good = inplace.ObjectFile(Path("a.o"), data=_make_nonalloc_comdat_elf(Path("a.o"), sig, group_sig=grp), input_kind="object")
        for label, kw in (
            ("size", dict(group_sig=grp, sym_size=4)),
            ("val", dict(group_sig=grp, sym_val=4)),
            ("type", dict(group_sig=grp, sym_type=2)),
            ("bind", dict(group_sig=grp, sym_bind=2)),
            ("flags", dict(group_sig=grp, group_flags=0)),
            ("diff_grp", dict(group_sig="other_grp")),
            ("diff_sec", dict(group_sig=grp, sec_name=b".debug_info")),
            ("diff_shflags", dict(group_sig=grp, sec_flags=0x210)),
            ("alloc_vs_nonalloc", dict(group_sig=grp, sec_flags=0x202)),
        ):
            with self.subTest(case=label):
                bad = inplace.ObjectFile(Path("b.o"), data=_make_nonalloc_comdat_elf(Path("b.o"), sig, **kw), input_kind="object")
                with self.assertRaisesRegex(inplace.LinkError, "ambiguous supplied definitions"):
                    inplace.ObjectFile.combine([good, bad]).resolve_definitions(nonallocated_comdat_signatures=True)

        # Allocated relocation referencing non-allocated COMDAT symbol refuses
        bad_ref = inplace.ObjectFile(Path("c.o"), data=_make_nonalloc_comdat_elf(Path("c.o"), sig, group_sig=grp, ref_from_text=True), input_kind="object")
        with self.assertRaisesRegex(inplace.LinkError, "nonallocated COMDAT signature"):
            inplace.ObjectFile.combine([good, bad_ref]).resolve_definitions(nonallocated_comdat_signatures=True)

        # Malformed group_declaration_issues fails closed on deduplication AND still vetoes allocated relocations (codex F05)
        good2 = inplace.ObjectFile(Path("b.o"), data=_make_nonalloc_comdat_elf(Path("b.o"), sig, group_sig=grp), input_kind="object")
        broken = copy.copy(good2)
        broken.group_declaration_issues = ["synthetic group issue"]
        with self.assertRaisesRegex(inplace.LinkError, "ambiguous supplied definitions"):
            inplace.ObjectFile.combine([good, broken]).resolve_definitions(nonallocated_comdat_signatures=True)
        broken_ref = copy.copy(bad_ref)
        broken_ref.group_declaration_issues = ["unrelated synthetic group issue"]
        with self.assertRaisesRegex(inplace.LinkError, "nonallocated COMDAT signature"):
            broken_ref.resolve_definitions(nonallocated_comdat_signatures=True)

    def test_v20_end_to_end_u1_build_and_accept_transition(self):
        # Verify v20 passes the full per-unit U1 build.py fixture end-to-end on real serialized
        # ELF objects carrying duplicate non-allocated COMDAT .debug_frame symbols across two
        # ledger units, while v18 and v20-with-flag-forced-off both fail (closes claude N01 / codex F07).
        from tests.elf_fixture import serialize_object
        f = fixture_module.PerUnitU1BuildTest()
        f.setUp()
        try:
            sig = "__ARM_grp_.debug_frame$__ARM_common_memcpy4_5"
            grp = "__ARM_common_memcpy4_5"
            for obj in (f.owner, f.empty):
                obj.sections[99] = inplace.Section(99, ".debug_frame", b"\x00" * 8, 8, False, False, False, comdat=grp)
                obj.symbols.append(inplace.Symbol(sig, 0, 0, "STT_OBJECT", "STB_GLOBAL", 99, "STV_HIDDEN"))
                obj.section_groups = [*getattr(obj, "section_groups", ()), (1, grp, {99})]

            original_compile = f.compile_source

            def compile_with_nonalloc(profile, source, output, **kwargs):
                original_compile(profile, source, output, **kwargs)
                output.write_bytes(serialize_object(f.objects[source.stem], headers={99: {"flags": 0x200}}))
                return False

            with patch.object(build.toolchain, "compile_source", side_effect=compile_with_nonalloc):
                # 1. Adopted v18 MUST refuse this build on the duplicate nonallocated COMDAT symbol
                with patch.object(fixture_module, "MODEL", "armlink5-inline-branchnop-v18"):
                    with self.assertRaisesRegex(inplace.LinkError, "ambiguous supplied definitions"):
                        f.run_build(name="v18-refuses-nonalloc-dup", bounded=False)

                # 2. Forcing v20's nonallocated_comdat_signatures flag off MUST also refuse
                v20_disabled = inplace.LinkerModel(**{**vars(inplace.linker_model(MODEL)),
                                                      "nonallocated_comdat_signatures": False})
                with patch.object(fixture_module, "MODEL", MODEL), \
                     patch.dict(inplace.LINKER_MODELS, {MODEL: v20_disabled}):
                    with self.assertRaisesRegex(inplace.LinkError, "ambiguous supplied definitions"):
                        f.run_build(name="v20-disabled-refuses", bounded=False)

                # 3. Genuine v20 MUST pass full U1 build + accept receipt validation
                with patch.object(fixture_module, "MODEL", MODEL):
                    receipt = f.run_build(name="v20-u1-e2e", bounded=False)
                    self.assertEqual(receipt["result"], "PASS")
                    self.assertEqual(receipt["inputs"]["linker_model"], MODEL)
                    self.assertTrue(accept.build_receipt_scope_valid(receipt, MODEL))
        finally:
            try:
                f.tearDown()
            finally:
                f.doCleanups()
