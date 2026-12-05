"""V20 non-allocated COMDAT member signature deduplication with per-symbol identity and ELF gABI validation."""
from __future__ import annotations

import itertools
import re
import struct
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

from tests import test_build_u1_v16 as fixture_module
from tests import test_build_u1_v18 as previous
from tests.elf_fixture import serialize_object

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
                              group_shflags: int = 0,
                              group_after_members: bool = False,
                              orphan_shf_group: bool = False,
                              sec_name: bytes = b".debug_frame",
                              sec_flags: int = 0x200,
                              include_group: bool = True,
                              ref_from_text: bool = False) -> bytes:
    """Build a minimal valid EM_ARM ET_REL ELF mirroring ARMCC 4.1/5.04's .debug_frame
    COMDAT group member alongside __ARM_common_memcpy4_5. By default emits ELF gABI-valid
    SHT_GROUP (sh_flags == 0 and group_index < every member index)."""
    gsig = group_sig if group_sig is not None else sym_name
    has_comdat_text = include_group and gsig != sym_name
    comdat_text_name = b"i." + gsig.encode() if has_comdat_text else b""

    # Section layout:
    #   0: null
    #   1: .text (unique per-object function)
    #   If include_group and not group_after_members: .group BEFORE its members (valid ELF gABI)
    #   nonalloc sec (sec_name)
    #   optional comdat_text (i.<gsig>)
    #   If include_group and group_after_members: .group AFTER its members (malformed ELF gABI)
    #   optional .orphan_grp (SHF_GROUP without any SHT_GROUP owner -> parse-time group_declaration_issues)
    #   .symtab, .strtab, .shstrtab, optional .rel.text
    shnames = [b"", b".text"]
    group_shndx = None
    if include_group and not group_after_members:
        group_shndx = len(shnames)
        shnames.append(b".group")
    nonalloc_shndx = len(shnames)
    shnames.append(sec_name)
    comdat_shndx = None
    if has_comdat_text:
        comdat_shndx = len(shnames)
        shnames.append(comdat_text_name)
    if include_group and group_after_members:
        group_shndx = len(shnames)
        shnames.append(b".group")
    orphan_shndx = None
    if orphan_shf_group:
        orphan_shndx = len(shnames)
        shnames.append(b".orphan_grp")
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
        members = (comdat_shndx, nonalloc_shndx) if has_comdat_text else (nonalloc_shndx,)
        group_data = struct.pack(f"<{1 + len(members)}I", group_flags, *members)
    else:
        group_data = b""

    def sym_entry(name_off, val, size, bind, stype, vis, shndx):
        return struct.pack("<IIIBBH", name_off, val, size, (bind << 4) | (stype & 0xf), vis & 0x3, shndx)

    local_syms = [sym_entry(0, 0, 0, 0, 0, 0, 0)]
    global_syms = [
        sym_entry(func_off, 0, 4, 1, 2, 0, 1),
        sym_entry(sym_off, sym_val, sym_size, sym_bind, sym_type, sym_vis, nonalloc_shndx),
    ]
    if has_comdat_text:
        if group_flags == 1:
            global_syms.append(sym_entry(gsig_off, 0, 4, 1, 2, 2, comdat_shndx))
            group_sym_idx = len(local_syms) + len(global_syms) - 1
        else:
            local_syms.append(sym_entry(gsig_off, 0, 4, 0, 2, 2, comdat_shndx))
            group_sym_idx = len(local_syms) - 1
    else:
        group_sym_idx = len(local_syms) + 1
    target_sym_idx = len(local_syms) + 1
    first_global = len(local_syms)
    symtab = b"".join(local_syms + global_syms)
    rel_text = struct.pack("<II", 0, (target_sym_idx << 8) | 2) if ref_from_text else b""

    sections_payload = [
        (b"", 0, 0, 0, 0, 0, 0, b""),
        (b".text", 1, 0x6, 0, 0, 4, 0, text_data),
    ]
    if include_group and not group_after_members:
        sections_payload.append((b".group", 17, group_shflags, symtab_shndx, group_sym_idx, 4, 4, group_data))
    sections_payload.append((sec_name, 1, sec_flags, 0, 0, 4, 0, debug_data))
    if has_comdat_text:
        sections_payload.append((comdat_text_name, 1, 0x206, 0, 0, 4, 0, text_data))
    if include_group and group_after_members:
        sections_payload.append((b".group", 17, group_shflags, symtab_shndx, group_sym_idx, 4, 4, group_data))
    if orphan_shf_group:
        sections_payload.append((b".orphan_grp", 1, 0x200, 0, 0, 4, 0, debug_data))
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


def _append_valid_nonalloc_comdat(elf_bytes: bytes, grp_sig: str, sym_name: str) -> bytes:
    """Append an ELF gABI-valid SHT_GROUP (sh_flags == 0, group_index < member) and a
    non-allocated .debug_frame (SHF_GROUP) section plus its global symbol onto a serialized
    ET_REL ELF without mutating any existing section index."""
    e_shoff, = struct.unpack_from("<I", elf_bytes, 32)
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", elf_bytes, 46)
    shdrs = [list(struct.unpack_from("<10I", elf_bytes, e_shoff + i * e_shentsize)) for i in range(e_shnum)]
    sec_data = [b"" if (h[1] in (0, 8) or h[5] == 0) else elf_bytes[h[4]:h[4] + h[5]] for h in shdrs]

    shstr_idx = e_shstrndx
    symtab_idx = next(i for i, h in enumerate(shdrs) if h[1] == 2)
    strtab_idx = shdrs[symtab_idx][6]

    shstr = bytearray(sec_data[shstr_idx])
    grp_shname = len(shstr)
    shstr += b".group\x00"
    dbg_shname = len(shstr)
    shstr += b".debug_frame\x00"
    sec_data[shstr_idx] = bytes(shstr)
    shdrs[shstr_idx][5] = len(sec_data[shstr_idx])

    strtab = bytearray(sec_data[strtab_idx])
    grp_sym_off = len(strtab)
    strtab += grp_sig.encode() + b"\x00"
    dbg_sym_off = len(strtab)
    strtab += sym_name.encode() + b"\x00"
    sec_data[strtab_idx] = bytes(strtab)
    shdrs[strtab_idx][5] = len(sec_data[strtab_idx])

    grp_sec_idx = len(shdrs)
    dbg_sec_idx = grp_sec_idx + 1

    # Insert STB_LOCAL signature symbol before sh_info (first global) and STB_GLOBAL target at end.
    first_global = shdrs[symtab_idx][7]
    sym_blob = sec_data[symtab_idx]
    local_part = sym_blob[:first_global * 16]
    global_part = sym_blob[first_global * 16:]
    # Update any REL/SHT_GROUP symbol indices >= first_global by +1 (since we insert 1 local)
    grp_sym_idx = first_global
    for i, h in enumerate(shdrs):
        if h[1] == 9:  # SHT_REL
            rel_out = bytearray()
            for off in range(0, len(sec_data[i]), 8):
                r_off, r_info = struct.unpack_from("<II", sec_data[i], off)
                r_sym, r_type = r_info >> 8, r_info & 0xff
                if r_sym >= first_global:
                    r_sym += 1
                rel_out += struct.pack("<II", r_off, (r_sym << 8) | r_type)
            sec_data[i] = bytes(rel_out)
        elif h[1] == 17 and h[7] >= first_global:  # existing SHT_GROUP sh_info
            h[7] += 1

    new_local = struct.pack("<IIIBBH", grp_sym_off, 0, 0, (0 << 4) | 1, 2, dbg_sec_idx)
    new_global = struct.pack("<IIIBBH", dbg_sym_off, 0, 0, (1 << 4) | 1, 2, dbg_sec_idx)
    sec_data[symtab_idx] = local_part + new_local + global_part + new_global
    shdrs[symtab_idx][5] = len(sec_data[symtab_idx])
    shdrs[symtab_idx][7] = first_global + 1

    # Append .group (index grp_sec_idx, sh_flags=0) BEFORE .debug_frame (index dbg_sec_idx, sh_flags=0x200)
    shdrs.append([grp_shname, 17, 0, 0, 0, 8, symtab_idx, grp_sym_idx, 4, 4])
    sec_data.append(struct.pack("<2I", 1, dbg_sec_idx))
    shdrs.append([dbg_shname, 1, 0x200, 0, 0, 8, 0, 0, 4, 0])
    sec_data.append(b"\x00" * 8)

    body = bytearray(elf_bytes[:52])
    for h, payload in zip(shdrs, sec_data):
        if payload:
            pad = (-len(body)) % max(1, h[8])
            body += b"\x00" * pad
            h[4] = len(body)
            body += payload
        elif h[1] != 8:
            h[4] = 0
    pad = (-len(body)) % 4
    body += b"\x00" * pad
    new_shoff = len(body)
    for h in shdrs:
        body += struct.pack("<10I", *h)
    struct.pack_into("<I", body, 32, new_shoff)
    struct.pack_into("<H", body, 48, len(shdrs))
    return bytes(body)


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
            with self.assertRaisesRegex(inplace.LinkError, rf"global '{re.escape(sig)}' has ambiguous supplied definitions"):
                combined.resolve_definitions(nonallocated_comdat_signatures=False)
            resolved = combined.resolve_definitions(nonallocated_comdat_signatures=True)
            self.assertEqual(len(resolved.definition_namespace[sig]), 2)

    def test_v20_nested_combine_symbol_identity_refuses_collisions(self):
        """Regression for linker-v19 F01 & codex-v20-r2 F03: nested ObjectFile.combine() tracks
        non-allocated COMDAT provenance by symbol identity without mutating pre-v19 shndx."""
        sig = "__ARM_grp_.debug_frame$__ARM_common_memcpy4_5"
        valid_a = inplace.ObjectFile(Path("a.o"), data=_make_nonalloc_comdat_elf(Path("a.o"), sig, group_sig="grp_A"), input_kind="object")
        valid_b = inplace.ObjectFile(Path("b.o"), data=_make_nonalloc_comdat_elf(Path("b.o"), sig, group_sig="grp_A"), input_kind="object")
        ungrouped = inplace.ObjectFile(Path("u.o"), data=_make_nonalloc_comdat_elf(Path("u.o"), sig, include_group=False, sec_flags=0), input_kind="object")
        diff_group = inplace.ObjectFile(Path("d.o"), data=_make_nonalloc_comdat_elf(Path("d.o"), sig, group_sig="grp_B"), input_kind="object")

        nested_valid = inplace.ObjectFile.combine([inplace.ObjectFile.combine([valid_a]), valid_b])
        resolved = nested_valid.resolve_definitions(nonallocated_comdat_signatures=True)
        self.assertEqual(len(resolved.definition_namespace[sig]), 2)

        for combo in (
            inplace.ObjectFile.combine([inplace.ObjectFile.combine([valid_a]), ungrouped]),
            inplace.ObjectFile.combine([inplace.ObjectFile.combine([ungrouped]), valid_a]),
            inplace.ObjectFile.combine([inplace.ObjectFile.combine([valid_a]), inplace.ObjectFile.combine([ungrouped])]),
            inplace.ObjectFile.combine([inplace.ObjectFile.combine([valid_a]), diff_group]),
            inplace.ObjectFile.combine([inplace.ObjectFile.combine([diff_group]), valid_a]),
            inplace.ObjectFile.combine([inplace.ObjectFile.combine([valid_a]), inplace.ObjectFile.combine([diff_group])]),
        ):
            with self.assertRaisesRegex(inplace.LinkError, rf"global '{re.escape(sig)}' has ambiguous supplied definitions"):
                combo.resolve_definitions(nonallocated_comdat_signatures=True)

    def test_v20_visibility_binding_metadata_gabi_and_parse_time_vetoes(self):
        sig = "__ARM_grp_.debug_frame$__ARM_common_memcpy4_5"
        grp = "__ARM_common_memcpy4_5"
        for bind in (1, 2):
            for vis in range(4):
                a = inplace.ObjectFile(Path("a.o"), data=_make_nonalloc_comdat_elf(Path("a.o"), sig, group_sig=grp, sym_bind=bind, sym_vis=vis), input_kind="object")
                b = inplace.ObjectFile(Path("b.o"), data=_make_nonalloc_comdat_elf(Path("b.o"), sig, group_sig=grp, sym_bind=bind, sym_vis=vis), input_kind="object")
                self.assertEqual(len(inplace.ObjectFile.combine([a, b]).resolve_definitions(nonallocated_comdat_signatures=True).definition_namespace[sig]), 2)
                c = inplace.ObjectFile(Path("c.o"), data=_make_nonalloc_comdat_elf(Path("c.o"), sig, group_sig=grp, sym_bind=bind, sym_vis=(vis + 1) % 4), input_kind="object")
                with self.assertRaisesRegex(inplace.LinkError, rf"global '{re.escape(sig)}' has ambiguous supplied definitions"):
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
            # ELF gABI SHT_GROUP validity checks (codex-v20-r2 F01):
            ("group_nonzero_shflags", dict(group_sig=grp, group_shflags=0x2)),
            ("group_after_members", dict(group_sig=grp, group_after_members=True)),
            # Parse-time unrelated orphan SHF_GROUP issue (claude-v20-r2 F01):
            ("parse_time_orphan_issue", dict(group_sig=grp, orphan_shf_group=True)),
        ):
            with self.subTest(case=label):
                bad = inplace.ObjectFile(Path("b.o"), data=_make_nonalloc_comdat_elf(Path("b.o"), sig, **kw), input_kind="object")
                with self.assertRaisesRegex(inplace.LinkError, rf"global '{re.escape(sig)}' has ambiguous supplied definitions"):
                    inplace.ObjectFile.combine([good, bad]).resolve_definitions(nonallocated_comdat_signatures=True)

        # Even if BOTH objects have the same malformed group_shflags or group_after_members, MUST refuse (codex-v20-r2 F01)
        for label, kw in (
            ("both_nonzero_shflags", dict(group_sig=grp, group_shflags=0x2)),
            ("both_after_members", dict(group_sig=grp, group_after_members=True)),
        ):
            with self.subTest(case=label):
                m1 = inplace.ObjectFile(Path("m1.o"), data=_make_nonalloc_comdat_elf(Path("m1.o"), sig, **kw), input_kind="object")
                m2 = inplace.ObjectFile(Path("m2.o"), data=_make_nonalloc_comdat_elf(Path("m2.o"), sig, **kw), input_kind="object")
                with self.assertRaisesRegex(inplace.LinkError, rf"global '{re.escape(sig)}' has ambiguous supplied definitions"):
                    inplace.ObjectFile.combine([m1, m2]).resolve_definitions(nonallocated_comdat_signatures=True)

        # Allocated relocation referencing non-allocated COMDAT symbol refuses cleanly,
        # AND still refuses at parse time when an unrelated orphan SHF_GROUP issue exists (codex-v20 F05 / claude-v20-r2 F01)
        bad_ref = inplace.ObjectFile(Path("c.o"), data=_make_nonalloc_comdat_elf(Path("c.o"), sig, group_sig=grp, ref_from_text=True), input_kind="object")
        with self.assertRaisesRegex(inplace.LinkError, "nonallocated COMDAT signature"):
            inplace.ObjectFile.combine([good, bad_ref]).resolve_definitions(nonallocated_comdat_signatures=True)

        parse_orphan_ref = inplace.ObjectFile(
            Path("o.o"),
            data=_make_nonalloc_comdat_elf(Path("o.o"), sig, group_sig=grp, ref_from_text=True, orphan_shf_group=True),
            input_kind="object",
        )
        self.assertTrue(parse_orphan_ref.group_declaration_issues)
        with self.assertRaisesRegex(inplace.LinkError, "nonallocated COMDAT signature"):
            parse_orphan_ref.resolve_definitions(nonallocated_comdat_signatures=True)

    def test_v20_end_to_end_u1_build_and_accept_transition(self):
        # Verify v20 passes the full per-unit U1 build.py fixture end-to-end on real ELF gABI-valid
        # serialized objects carrying duplicate non-allocated COMDAT .debug_frame symbols across two
        # ledger units, while v18 and v20-with-flag-forced-off both fail on that exact symbol.
        f = fixture_module.PerUnitU1BuildTest()
        f.setUp()
        try:
            sig = "__ARM_grp_.debug_frame$__ARM_common_memcpy4_5"
            grp = "__ARM_common_memcpy4_5"
            original_compile = f.compile_source

            def compile_with_nonalloc(profile, source, output, **kwargs):
                original_compile(profile, source, output, **kwargs)
                raw = serialize_object(f.objects[source.stem])
                output.write_bytes(_append_valid_nonalloc_comdat(raw, grp, sig))
                return False

            with patch.object(build.toolchain, "compile_source", side_effect=compile_with_nonalloc):
                err_pat = rf"global '{re.escape(sig)}' has ambiguous supplied definitions"
                with patch.object(fixture_module, "MODEL", "armlink5-inline-branchnop-v18"):
                    with self.assertRaisesRegex(inplace.LinkError, err_pat):
                        f.run_build(name="v18-refuses-nonalloc-dup", bounded=False)

                v20_disabled = inplace.LinkerModel(**{**vars(inplace.linker_model(MODEL)),
                                                      "nonallocated_comdat_signatures": False})
                with patch.object(fixture_module, "MODEL", MODEL), \
                     patch.dict(inplace.LINKER_MODELS, {MODEL: v20_disabled}):
                    with self.assertRaisesRegex(inplace.LinkError, err_pat):
                        f.run_build(name="v20-disabled-refuses", bounded=False)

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

    def test_v20_real_armcc_carriers_refuse_under_v18_and_resolve_under_v20(self):
        # Automated real-ARMCC 4.1 + 5.04 carrier regression (codex-v20-r2 F04 / claude-v20 N01).
        profiles = build.toolchain.load_profiles()
        carriers = (
            (Path("src/checkpoint11/func_001c7fa0.cpp"), "game"),
            (Path("src/nw4c/snd_WaveSoundFileReader.cpp"), "middleware"),
            (Path("src/retries/func_001f2700.c"), "sdk"),
        )
        for src, prof in carriers:
            if not src.exists():
                self.skipTest(f"carrier source moved or absent: {src}")
            try:
                exe = build.toolchain.armcc_exe(profiles[prof].compiler)
            except Exception as exc:
                self.skipTest(f"ARMCC toolchain unavailable: {exc}")
            if not exe.exists():
                self.skipTest(f"ARMCC binary unavailable: {exe}")

        sig = "__ARM_grp_.debug_frame$__ARM_common_memcpy4_5"
        with tempfile.TemporaryDirectory() as td:
            objs = []
            for src, prof in carriers:
                out = Path(td) / (src.stem + ".o")
                build.toolchain.compile_source(profiles[prof], src, out)
                objs.append(inplace.ObjectFile(out, input_kind="object"))
            for perm in itertools.permutations(objs):
                combined = inplace.ObjectFile.combine(list(perm))
                with self.assertRaisesRegex(inplace.LinkError, rf"global '{re.escape(sig)}' has ambiguous supplied definitions"):
                    combined.resolve_definitions(nonallocated_comdat_signatures=False)
                resolved = combined.resolve_definitions(nonallocated_comdat_signatures=True)
                self.assertEqual(len(resolved.definition_namespace[sig]), 3)
