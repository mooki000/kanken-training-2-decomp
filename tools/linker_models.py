"""Linker and literal model registry (docs/LINKER.md), free of disassembler dependencies.

`tools/inplace.py` implements the models; `tools/accept.py` only needs their names to record and
verify checkpoint selections, and `accept.py verify` must run in CI without capstone.
"""

from dataclasses import dataclass, replace

# Full-build receipt inputs, shared with the CI verifier without importing the linker.
BUILD_HARNESS = ("tools/build.py", "tools/inplace.py", "tools/linker_models.py", "tools/image.py",
                 "tools/toolchain.py", "tools/ctrfmt.py", "tools/denominator.py", "tools/match.py")
V22_BUILD_HARNESS = (*BUILD_HARNESS, "tools/vfe.py")


@dataclass(frozen=True)
class LinkerModel:
    """The armlink output optimisations an in-place link reproduces.

    The name is the version: a rule change is a new model, never an edited one, so the model name
    recorded in match results and build receipts says exactly which rules credited a function.
    """

    name: str
    inline: bool = False  # --inline: ARM BL to a 4/8-byte ARM function -> its instruction, or a NOP
    branchnop: bool = False  # --branchnop: relocated ARM B to the next instruction -> NOP
    removed_inline: bool = False  # v3: inline and eliminate candidate-only tiny function sections
    bounded_switches: bool = False  # v4: bounded ARM jump-table CFG with fail-closed endian state
    function_entry_aliases: bool = False  # v6: proven aliases plus independently bound legacy placement
    removed_unwind: bool = False  # v8: eliminate only complete, exclusive EHABI/group closures
    unreferenced_destructors: bool = False  # v9: witnessed, unbound D0 sections with no live references
    unreferenced_destructor_unwind: bool = False  # v10: U1 owners receive v8's exclusive own-unwind closure
    checked_destructor_removal: bool = False  # v11: complete allocated census, exact mappings/target identities
    complete_section_metadata: bool = False  # v12: unreduced ELF header and group/copy identity
    structural_companion_edges: bool = False  # v13: exempt exact own structural edges, never whole sources
    complete_symbol_resolution: bool = False  # v14: all supplied definitions, scoped refs and ABI-marker namespace
    single_object_u1: bool = False  # v15: one directly attested input; preserve original provenance separately
    per_unit_u1: bool = False  # v16: direct-unit U1 preparation, never aggregate U1 authorization
    closed_u1_composition: bool = False  # v17: complete all-copy group closure and positive unit evidence
    complete_group_declarations: bool = False  # v18: census every raw group, even empty/orphaned declarations
    nonallocated_comdat_signatures: bool = False  # v20: deduplicate identical unreferenced non-allocated COMDAT member symbols (e.g., .debug_frame)
    indirect_tail_calls: bool = False  # v21: frame-proven unconditional `bx rN` exits in R1 caller CFGs
    switch_index_extensions: bool = False  # v21: modeled SXTB/SXTH/UXTB/UXTH effects and exact-range index identity
    witnessed_vfe: bool = False  # direct T3 proof, foreign vetoes and aggregate witness readback
    arithmetic_nzcv: bool = False  # R1-F1: N, Z, C and V tracked separately; a definition is exactly what the instruction writes
    vtable_chain_annotations: bool = False  # v23 T3: every single-inheritance table annotation (no base, any depth, any order)
    receiver_copies: bool = False  # v23 T3: the vptr store may go through a plain unconditional `MOV rN, r0` copy of this
    alias_destructor_cells: bool = False  # v23 T3: a complete-destructor cell may name D2 when D1 is its exact alias
    typed_call_records: bool = False  # v23 T3: a call-record entry must relocate against a zero-value `_ZTI` STT_OBJECT
    record_only_type_references: bool = False  # v23 T3: a foreign reference to an erased `_ZTI` only from its call records is no veto
    conditional_arguments: bool = False  # v23 R1-C: an argument defined under the call's own condition, flags unchanged since
    unreferenced_functions: bool = False  # v23 U2: drop unbound, unreferenced function sections absent from the image


LINKER_MODELS = {m.name: m for m in (
    LinkerModel("strict-v1"),
    LinkerModel("armlink5-inline-branchnop-v2", inline=True, branchnop=True),
    LinkerModel("armlink5-inline-branchnop-v3", inline=True, branchnop=True, removed_inline=True),
    LinkerModel("armlink5-inline-branchnop-v4", inline=True, branchnop=True, removed_inline=True,
                bounded_switches=True),
    LinkerModel("armlink5-inline-branchnop-v6", inline=True, branchnop=True, removed_inline=True,
                bounded_switches=True, function_entry_aliases=True),
    LinkerModel("armlink5-inline-branchnop-v8", inline=True, branchnop=True, removed_inline=True,
                bounded_switches=True, function_entry_aliases=True, removed_unwind=True),
    LinkerModel("armlink5-inline-branchnop-v9", inline=True, branchnop=True, removed_inline=True,
                bounded_switches=True, function_entry_aliases=True, removed_unwind=True,
                unreferenced_destructors=True),
    LinkerModel("armlink5-inline-branchnop-v10", inline=True, branchnop=True, removed_inline=True,
                bounded_switches=True, function_entry_aliases=True, removed_unwind=True,
                unreferenced_destructors=True, unreferenced_destructor_unwind=True),
    LinkerModel("armlink5-inline-branchnop-v11", inline=True, branchnop=True, removed_inline=True,
                bounded_switches=True, function_entry_aliases=True, removed_unwind=True,
                unreferenced_destructors=True, unreferenced_destructor_unwind=True,
                checked_destructor_removal=True),
    LinkerModel("armlink5-inline-branchnop-v12", inline=True, branchnop=True, removed_inline=True,
                bounded_switches=True, function_entry_aliases=True, removed_unwind=True,
                unreferenced_destructors=True, unreferenced_destructor_unwind=True,
                checked_destructor_removal=True, complete_section_metadata=True),
    LinkerModel("armlink5-inline-branchnop-v13", inline=True, branchnop=True, removed_inline=True,
                bounded_switches=True, function_entry_aliases=True, removed_unwind=True,
                unreferenced_destructors=True, unreferenced_destructor_unwind=True,
                checked_destructor_removal=True, complete_section_metadata=True,
                structural_companion_edges=True),
    LinkerModel("armlink5-inline-branchnop-v14", inline=True, branchnop=True, removed_inline=True,
                bounded_switches=True, function_entry_aliases=True, removed_unwind=True,
                unreferenced_destructors=True, unreferenced_destructor_unwind=True,
                checked_destructor_removal=True, complete_section_metadata=True,
                structural_companion_edges=True, complete_symbol_resolution=True),
    LinkerModel("armlink5-inline-branchnop-v15", inline=True, branchnop=True, removed_inline=True,
                bounded_switches=True, function_entry_aliases=True, removed_unwind=True,
                unreferenced_destructors=True, unreferenced_destructor_unwind=True,
                checked_destructor_removal=True, complete_section_metadata=True,
                structural_companion_edges=True, complete_symbol_resolution=True, single_object_u1=True),
    LinkerModel("armlink5-inline-branchnop-v16", inline=True, branchnop=True, removed_inline=True,
                bounded_switches=True, function_entry_aliases=True, removed_unwind=True,
                unreferenced_destructors=True, unreferenced_destructor_unwind=True,
                checked_destructor_removal=True, complete_section_metadata=True,
                structural_companion_edges=True, complete_symbol_resolution=True,
                single_object_u1=True, per_unit_u1=True),
    LinkerModel("armlink5-inline-branchnop-v17", inline=True, branchnop=True, removed_inline=True,
                bounded_switches=True, function_entry_aliases=True, removed_unwind=True,
                unreferenced_destructors=True, unreferenced_destructor_unwind=True,
                checked_destructor_removal=True, complete_section_metadata=True,
                structural_companion_edges=True, complete_symbol_resolution=True,
                single_object_u1=True, per_unit_u1=True, closed_u1_composition=True),
    LinkerModel("armlink5-inline-branchnop-v18", inline=True, branchnop=True, removed_inline=True,
                bounded_switches=True, function_entry_aliases=True, removed_unwind=True,
                unreferenced_destructors=True, unreferenced_destructor_unwind=True,
                checked_destructor_removal=True, complete_section_metadata=True,
                structural_companion_edges=True, complete_symbol_resolution=True,
                single_object_u1=True, per_unit_u1=True, closed_u1_composition=True,
                complete_group_declarations=True),
    LinkerModel("armlink5-inline-branchnop-v20", inline=True, branchnop=True, removed_inline=True,
                bounded_switches=True, function_entry_aliases=True, removed_unwind=True,
                unreferenced_destructors=True, unreferenced_destructor_unwind=True,
                checked_destructor_removal=True, complete_section_metadata=True,
                structural_companion_edges=True, complete_symbol_resolution=True,
                single_object_u1=True, per_unit_u1=True, closed_u1_composition=True,
                complete_group_declarations=True, nonallocated_comdat_signatures=True),
    LinkerModel("armlink5-inline-branchnop-v21", inline=True, branchnop=True, removed_inline=True,
                bounded_switches=True, function_entry_aliases=True, removed_unwind=True,
                unreferenced_destructors=True, unreferenced_destructor_unwind=True,
                checked_destructor_removal=True, complete_section_metadata=True,
                structural_companion_edges=True, complete_symbol_resolution=True,
                single_object_u1=True, per_unit_u1=True, closed_u1_composition=True,
                complete_group_declarations=True, nonallocated_comdat_signatures=True,
                indirect_tail_calls=True, switch_index_extensions=True),
)}
_v22 = replace(LINKER_MODELS["armlink5-inline-branchnop-v21"], name="armlink5-inline-branchnop-v22",
               witnessed_vfe=True, arithmetic_nzcv=True)
LINKER_MODELS[_v22.name] = _v22
_v23 = replace(_v22, name="armlink5-inline-branchnop-v23", vtable_chain_annotations=True, receiver_copies=True,
               alias_destructor_cells=True,
               typed_call_records=True, record_only_type_references=True, conditional_arguments=True,
               unreferenced_functions=True)
LINKER_MODELS[_v23.name] = _v23
DEFAULT_LINKER_MODEL = "armlink5-inline-branchnop-v2"
# Names recorded by earlier artifacts whose rules are withdrawn: never run again (docs/LINKER.md).
RETIRED_LINKER_MODELS = {
    "armlink5-inline-branchnop-v1": "judged a callee defined in the candidate object by the candidate's own bytes, "
    "not the original's (review F01); superseded by armlink5-inline-branchnop-v2",
    "armlink5-inline-branchnop-v5": "reviewed 22cb05b refuses explicitly bound D1/D2 placements that v4 credits "
    "(func_001c6a68, func_001ef89c); superseded by v6, never adopted",
    "armlink5-inline-branchnop-v7": "permits partial removal of live COMDAT groups and accepts compact extab "
    "entries without their descriptor-list terminator (exidx-v7 review F01/F02); superseded by v8, never adopted",
    "armlink5-inline-branchnop-v19": "nested ObjectFile.combine() collided UNALLOCATED_ section keys and v19 "
    "collided with the declined 2026-10-25 Thumb v19 label (scratch/review/linker-v19/{claude,codex}/SEAL.json, FAIL); "
    "superseded by v20, never adopted",
}

LITERAL_MODELS = ("none", "anonymous-string-records-v1")
DEFAULT_LITERAL_MODEL = "none"
