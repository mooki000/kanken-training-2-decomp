"""V19 non-allocated COMDAT group signature deduplication (e.g. ARMCC .debug_frame groups)."""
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
MODEL = "armlink5-inline-branchnop-v19"


def _make_nonalloc_comdat_elf(path: Path, sig_name: str, *,
                              sym_val: int = 0, sym_size: int = 0,
                              sym_type: int = 1, sym_bind: int = 1,
                              group_flags: int = 1,
                              sec_flags: int = 0x200,
                              ref_from_text: bool = False) -> bytes:
    """Build a minimal valid EM_ARM ET_REL ELF with one .text function and one non-allocated
    SHT_GROUP COMDAT section (mirroring ARMCC 4.1's __ARM_grp_.debug_frame$* output)."""
    # Sections:
    # 0: NULL
    # 1: .text (SHF_ALLOC|SHF_EXECINSTR, 4 bytes: bx lr)
    # 2: .debug_frame (sec_flags, 8 bytes dummy DWARF)
    # 3: .group (SHT_GROUP, flags + member 2)
    # 4: .symtab
    # 5: .strtab
    # 6: .shstrtab
    # optional 7: .rel.text (if ref_from_text)
    shnames = [b"", b".text", b".debug_frame", b".group", b".symtab", b".strtab", b".shstrtab"]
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
    sig_off = len(strtab)
    strtab += sig_name.encode() + b"\x00"

    text_data = struct.pack("<I", 0xE12FFF1E)  # bx lr
    debug_data = b"\x00" * 8
    group_data = struct.pack("<2I", group_flags, 2)

    # Symbols:
    # 0: NULL
    # 1: func_name (STB_GLOBAL STT_FUNC in .text=1)
    # 2: sig_name (sym_bind/sym_type in .debug_frame=2)
    def sym_entry(name_off, val, size, bind, stype, shndx):
        return struct.pack("<IIIBBH", name_off, val, size, (bind << 4) | (stype & 0xf), 0, shndx)

    symtab = (
        sym_entry(0, 0, 0, 0, 0, 0)
        + sym_entry(func_off, 0, 4, 1, 2, 1)
        + sym_entry(sig_off, sym_val, sym_size, sym_bind, sym_type, 2)
    )
    rel_text = struct.pack("<II", 0, (2 << 8) | 2) if ref_from_text else b""  # R_ARM_ABS32 -> sym 2

    # Layout after 52-byte ELF header
    sections_payload = [
        (b"", 0, 0, 0, 0, 0, 0, 0, b""),
        (b".text", 1, 0x6, 0, 0, 4, 0, 0, text_data),
        (b".debug_frame", 1, sec_flags, 0, 0, 4, 0, 0, debug_data),
        (b".group", 17, 0, 4, 2, 4, 4, 0, group_data),  # sh_link=.symtab(4), sh_info=sym 2
        (b".symtab", 2, 0, 5, 1, 4, 16, 0, symtab),     # sh_link=.strtab(5), sh_info=1 (first global)
        (b".strtab", 3, 0, 0, 0, 1, 0, 0, bytes(strtab)),
        (b".shstrtab", 3, 0, 0, 0, 1, 0, 0, bytes(shstrtab)),
    ]
    if ref_from_text:
        sections_payload.append((b".rel.text", 9, 0, 4, 1, 4, 8, 0, rel_text))

    offset = 52
    shdrs = []
    body = bytearray()
    for name, stype, sflags, slink, sinfo, salign, sentsz, _, payload in sections_payload:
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
        1,   # ET_REL
        40,  # EM_ARM
        1,   # EV_CURRENT
        0, 0, shoff,
        0x05000000,  # EF_ARM_EABI_VER5
        52, 0, 0, 40, len(shdrs), 6,
    )
    return ehdr + bytes(body) + b"".join(shdrs)


class NonallocatedComdatSignaturesV19Test(unittest.TestCase):

    def test_v19_model_registration_leaves_frozen_models_unchanged(self):
        v18 = inplace.linker_model("armlink5-inline-branchnop-v18")
        v19 = inplace.linker_model(MODEL)
        for key, value in vars(v18).items():
            if key not in ("name", "nonallocated_comdat_signatures"):
                self.assertEqual(getattr(v19, key), value)
        self.assertFalse(v18.nonallocated_comdat_signatures)
        self.assertTrue(v19.nonallocated_comdat_signatures)
        self.assertTrue(all(not m.nonallocated_comdat_signatures for name, m in inplace.LINKER_MODELS.items() if name != MODEL))
        self.assertEqual(inplace.DEFAULT_LINKER_MODEL, "armlink5-inline-branchnop-v2")

    def test_v19_deduplicates_identical_nonallocated_comdat_signatures_while_v18_refuses(self):
        sig = "__ARM_grp_.debug_frame$__ARM_common_memcpy4_5"
        obj_a = inplace.ObjectFile(Path("a.o"), data=_make_nonalloc_comdat_elf(Path("a.o"), sig), input_kind="object")
        obj_b = inplace.ObjectFile(Path("b.o"), data=_make_nonalloc_comdat_elf(Path("b.o"), sig), input_kind="object")
        combined = inplace.ObjectFile.combine([obj_a, obj_b], ["a.c", "b.c"])
        # Frozen v18 still refuses in either order.
        with self.assertRaisesRegex(inplace.LinkError, "ambiguous supplied definitions"):
            combined.resolve_definitions(nonallocated_comdat_signatures=False)
        # V19 accepts identical nonallocated COMDAT group signatures in either order.
        resolved = combined.resolve_definitions(nonallocated_comdat_signatures=True)
        self.assertEqual(len(resolved.definition_namespace[sig]), 2)
        rev = inplace.ObjectFile.combine([obj_b, obj_a], ["b.c", "a.c"])
        resolved_rev = rev.resolve_definitions(nonallocated_comdat_signatures=True)
        self.assertEqual(len(resolved_rev.definition_namespace[sig]), 2)

    def test_v19_refuses_nonallocated_comdat_mismatches_and_allocated_references(self):
        sig = "__ARM_grp_.debug_frame$__ARM_common_memcpy4_5"
        good = inplace.ObjectFile(Path("a.o"), data=_make_nonalloc_comdat_elf(Path("a.o"), sig), input_kind="object")
        # 1. Non-zero size refuses
        bad_size = inplace.ObjectFile(Path("b.o"), data=_make_nonalloc_comdat_elf(Path("b.o"), sig, sym_size=4), input_kind="object")
        with self.assertRaisesRegex(inplace.LinkError, "ambiguous supplied definitions"):
            inplace.ObjectFile.combine([good, bad_size]).resolve_definitions(nonallocated_comdat_signatures=True)
        # 2. Non-zero value refuses
        bad_val = inplace.ObjectFile(Path("b.o"), data=_make_nonalloc_comdat_elf(Path("b.o"), sig, sym_val=4), input_kind="object")
        with self.assertRaisesRegex(inplace.LinkError, "ambiguous supplied definitions"):
            inplace.ObjectFile.combine([good, bad_val]).resolve_definitions(nonallocated_comdat_signatures=True)
        # 3. Wrong symbol kind (STT_FUNC instead of STT_OBJECT) refuses
        bad_type = inplace.ObjectFile(Path("b.o"), data=_make_nonalloc_comdat_elf(Path("b.o"), sig, sym_type=2), input_kind="object")
        with self.assertRaisesRegex(inplace.LinkError, "ambiguous supplied definitions"):
            inplace.ObjectFile.combine([good, bad_type]).resolve_definitions(nonallocated_comdat_signatures=True)
        # 4. Non-COMDAT group flags (flags=0) refuses
        bad_group = inplace.ObjectFile(Path("b.o"), data=_make_nonalloc_comdat_elf(Path("b.o"), sig, group_flags=0), input_kind="object")
        with self.assertRaisesRegex(inplace.LinkError, "ambiguous supplied definitions"):
            inplace.ObjectFile.combine([good, bad_group]).resolve_definitions(nonallocated_comdat_signatures=True)
        # 5. Allocated relocation targeting the non-allocated COMDAT signature refuses!
        bad_ref = inplace.ObjectFile(Path("c.o"), data=_make_nonalloc_comdat_elf(Path("c.o"), sig, ref_from_text=True), input_kind="object")
        with self.assertRaisesRegex(inplace.LinkError, "nonallocated COMDAT signature"):
            inplace.ObjectFile.combine([good, bad_ref]).resolve_definitions(nonallocated_comdat_signatures=True)
        # 6. Different group signature refuses
        diff_sig = inplace.ObjectFile(Path("d.o"), data=_make_nonalloc_comdat_elf(Path("d.o"), sig), input_kind="object")
        diff_sig.nonallocated_comdat_members = {2: ("other_group", ".debug_frame", "SHT_PROGBITS", 0x200)}
        with self.assertRaisesRegex(inplace.LinkError, "ambiguous supplied definitions"):
            inplace.ObjectFile.combine([good, diff_sig]).resolve_definitions(nonallocated_comdat_signatures=True)
        # 7. Malformed group_declaration_issues anywhere in build fails closed!
        good2 = inplace.ObjectFile(Path("b.o"), data=_make_nonalloc_comdat_elf(Path("b.o"), sig), input_kind="object")
        broken = copy.copy(good2)
        broken.group_declaration_issues = ["synthetic group issue"]
        with self.assertRaisesRegex(inplace.LinkError, "ambiguous supplied definitions"):
            inplace.ObjectFile.combine([good, broken]).resolve_definitions(nonallocated_comdat_signatures=True)
