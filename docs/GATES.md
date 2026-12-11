# Gate design — frozen v1.25 (2026-12-11)

Revisions:
- **v1.25** (2026-12-11, adopted on top of frozen v1.24 between seq 43 and the next finalized
  checkpoint; implementation `386cecb49`, replayed on `main` as `3864ec0a1`..`9a6f7e838` with
  identical tool, test, GATES and LINKER content (the v1.24 doc-replay commit `8f6700b8a` was
  empty on `main`); sealed independent approvals of `386cecb49`:
  `scratch/review/linker-v23/claude-v23-a/SEAL.json` **PASS_WITH_QUALIFICATIONS** and
  `scratch/review/linker-v23/claude-v23-b/SEAL.json` **PASS_WITH_QUALIFICATIONS** (both
  Anthropic-family, single-family under `docs/rulings/2026-12-07-claude-opus-subagents.md`; open
  qualifications carried to the next model: no test pins the check that keeps U2 out of v22, nor
  U2's orphan-`.ARM.extab` guard; three foreign-unit checks of T3-D/T3-E are untested; wording —
  an R1 candidate-only callee can be removed by U2, the R1-C refusal is limited to definitions that
  may write a flag the call's condition tests, the T3-A annotation entry order follows the entries'
  mangled names rather than where the base is defined, and LINKER's R1-C condition breakdown sums
  to 214): opt-in `armlink5-inline-branchnop-v23` = adopted v22 plus
  seven rules, each behind its own `LinkerModel` flag that no earlier model sets, and nothing else:
  **R1-C** (an R1 argument may be defined under the removed call's own condition), **U2** (an
  unreferenced, unbound function section that the whole executable text provably lacks is
  dropped) and five refinements of **T3** (T3-A every single-inheritance table annotation form;
  T3-B a vptr store through a plain copy of `this`; T3-C a D2-named complete-destructor cell that
  is D1's exact alias; T3-D call-record entries only against zero-value `_ZTI` objects, answering
  `claude-v22r3-b` F01; T3-E a foreign `_ZTI` reference made only by function call records is no
  veto). It also corrects the R1-F1 path-end wording (`claude-v22r3-a` F01; the code was the
  sound one and is unchanged) and adds the two tests both v22 r3 seals asked for (a conditional
  non-call removed site, `claude-v22r3-b` F02; the flag walk ending at an unconditional call,
  `claude-v22r3-a` F02). `strict-v1`..`v22` are unchanged in behaviour (whole-catalogue R1
  census, per-unit links and ledger builds; `docs/LINKER.md`). Three requested rules were
  examined and are **not** proposed (both destructor cells null; null cells beside out-of-line
  inline virtuals; inlined `svc` wrappers): see "Items examined for v23 and not adopted" below.
  Implementation on branch `vfe-gate-v23` (`c597ecbdf`, `242400564`, `f2f1717b3`, on top of
  `72d28430b`, proposal text `386cecb49`), carrying the two seals above. No default, selection or credit changes.
- **v1.24** (2026-12-10, adopted on top of frozen v1.23 between seq 41 and the next finalized
  checkpoint; implementation `72d28430b`, replayed on `main` as `b6220adf9`..`07ff78b75` with
  identical tool, test and doc content; sealed independent approvals of `72d28430b`:
  `scratch/review/linker-v22-r3/claude-v22r3-a/SEAL.json` **PASS_WITH_QUALIFICATIONS** and
  `scratch/review/linker-v22-r3/claude-v22r3-b/SEAL.json` **PASS_WITH_QUALIFICATIONS** (both
  Anthropic-family, single-family under `docs/rulings/2026-12-07-claude-opus-subagents.md`; open
  qualifications carried to the next model: the per-flag paragraph below says a path ends at "a
  return" where the code ends it only at an *unconditional* return (the code is the sound one);
  call-record entries are matched by symbol name and are not yet required to be zero-value `_ZTI`
  objects, a form armcc never emits; no test yet pins a conditional non-call removed site or the
  end of the flag walk at an unconditional call): opt-in `armlink5-inline-branchnop-v22` = adopted v21 plus
  **T3** and the separate **R1-F1** per-flag NZCV data-flow correction below, and nothing else:
  every other R1, L1, U1, COMDAT, T1 and T2 rule, and the branch-to-next NOP (rule B1) that every
  `armlink5-inline-branchnop` model applies, is inherited unchanged. T3 can remove one provably
  absent primary virtual destructor and its exclusive RTTI/own-unwind closure. Every remaining
  byte still needs ordinary placement and comparison. No default, selection or credit changes.
  Revision r1 (`b1d3d8cd7`) failed both sealed reviews on tests and gates text (its logic and the
  frozen models were judged sound). Revision r2 (`1b5fa57dc`) failed one of its two:
  `scratch/review/linker-v22-r2/claude-v22r2-a/SEAL.json` **FAIL** (the per-flag walk ended the
  flags at a conditional call, so its not-taken path was never checked) and
  `scratch/review/linker-v22-r2/claude-v22r2-b/SEAL.json` **PASS_WITH_QUALIFICATIONS**.
  Revision r3 answers every finding of both and carries the two seals above; no earlier seal carries over.
- **v1.23** (2026-12-07, adopted on top of frozen v1.22 between seq 28 and the next finalized
  checkpoint; implementation `2fc99f3cb`, replayed on `main` as `f2b15bccd`..`f41e3bfb7` with
  identical tool, test and doc content; sealed independent approvals of `2fc99f3cb`:
  `scratch/review/linker-v21/claude-v21-a/SEAL-r3.json` **PASS** and
  `scratch/review/linker-v21/claude-v21-b/SEAL-r3.json` **PASS** (r1/r2 seals retained);
  both reviewers are Anthropic-family under `docs/rulings/2026-12-07-claude-opus-subagents.md`,
  so this approval is single-family under the conditional cross-family clause; Main full suite
  recorded in the adoption commit): adds the explicitly selected immutable model
  `armlink5-inline-branchnop-v21`, identical to adopted `armlink5-inline-branchnop-v20`
  (inheriting all adopted R1, L1, U1 and COMDAT rules and obligations verbatim) except for two
  fail-closed refinements of R1's original-code call-ABI CFG: **T1**, an unconditional `BX rN`
  (N in r0–r12) is a tail exit with no successor edge only when every path reaching it
  restores SP, r4–r11, s16–s31 and the entry return address in lr or rN, and rN is not
  PC-derived on any path; and **T2**, `SXTB`/`SXTH`/`UXTB`/`UXTH` have modeled effects (so
  a reachable extension no longer makes its whole caller unresolvable), and an unrotated,
  unconditional same-register extension of a bounded-switch index preserves it only when every
  admitted index lies in its identity range. Frozen `strict-v1`..`v20` are unmodified; defaults
  remain `v2`/`none`.
- **v1.22** (2026-12-05, adopted on top of frozen v1.20; sealed cross-family approvals at
  `51a18362a`: `scratch/review/linker-v20-r6/claude/SEAL.json` **PASS** and
  `scratch/review/linker-v20-r6/codex/SEAL.json` **PASS_WITH_QUALIFICATIONS**, Main full suite
  1,214 tests / 0 failed modules):
  adds the explicitly selected immutable model `armlink5-inline-branchnop-v20` (v19 / v1.21
  were retired/declined: the 2026-10-25 Thumb weak-call proposal was declined and commit
  `1cecd2e13`'s `v19` failed independent review on nested-combine key collisions in
  `scratch/review/linker-v19/{claude,codex}/SEAL.json`). `armlink5-inline-branchnop-v20` is
  identical to adopted `armlink5-inline-branchnop-v18` (inheriting all adopted R1 and U1 rules
  and obligations verbatim) except that `ObjectFile.resolve_definitions()` admits duplicate
  `STB_GLOBAL`/`STB_WEAK` `STT_OBJECT` symbols (`st_value == 0`, `st_size == 0`, identical
  binding and visibility) when every occurrence is defined in a non-allocated member section of
  an issue-free `GRP_COMDAT` (`flags == 1`) `SHT_GROUP` satisfying all checked header/reference
  invariants — `sh_size % 4 == 0`, `sh_flags == 0`, `sh_addr == 0`, zero or power-of-two
  `sh_addralign`, `sh_entsize == 4`, `sh_link == .symtab`, non-empty signature,
  `group_index < member` for every member, member `sh_addr == 0` and zero or power-of-two
  `sh_addralign`, and no outside-group section-header reference (`sh_link`, `SHF_INFO_LINK`
  `sh_info`, flagged `SHT_REL` `sh_info`, or `SHT_RELA` `sh_info`) targeting the member — with
  matching `(group_signature, section_name, sh_type, sh_flags)` (such as ARMCC 4.1 and ARMCC
  5.04 DWARF `__ARM_grp_.debug_frame$__ARM_common_memcpy4_5` symbols defined in non-allocated
  `.debug_frame` members of the `__ARM_common_memcpy4_5` COMDAT group across multiple
  translation units, regardless of compiler profile), and zero `group_declaration_issues` exist
  across the combined build. Unflagged (`sh_flags == 0`) `SHT_REL` sections outside `SHT_GROUP`
  whose `sh_info` targets a group member (as ARMCC 4.1 and 5.04 emit for `.rel.debug_frame` and
  `.rel.ARM.exidx`) are explicitly tolerated as unallocated debug/companion relocation tables;
  this rule enforces the enumerated invariants above rather than complete generic ELF gABI
  §3.9 validation. Per-symbol non-allocated COMDAT provenance (`symbol_nonalloc_comdat`) is
  carried by symbol object identity across arbitrary `ObjectFile.combine()` nesting without
  modifying `strict-v1`..`v18` section remapping or diagnostics. Allocated relocations targeting
  any non-allocated group member symbol (`symbol_nonalloc_group`) fail closed (`LinkError`),
  and all occurrences remain in `definition_namespace` so personality `R_ARM_NONE` exclusions
  remain unchanged. Frozen `v18` and all earlier models (`strict-v1`..`v18`) are unmodified;
  defaults remain `v2`/`none`.
- **v1.20** (2026-10-23): only the new, explicitly selected immutable model
  `armlink5-inline-branchnop-v18` permits U1 removal of an original-unbound, unrooted
  deleting-destructor D0 section witnessed by the same direct original object's retained
  catalogued D1 and a bound primary vtable with an agreeing D1 slot and null D0 slot.
  Optional exclusive own-exidx/frame-only extab removal requires the complete structural,
  reference, namespace and group/copy proof below. Every original SHT_GROUP declaration,
  including empty declarations and filtered/nonallocated members, enters a complete census
  before a local U1 decision; unavailable, malformed or unaccounted membership refuses.
  Positive authorization consumes one compile-attested direct non-nested object, never
  an aggregate or another unit's witness. The builder stages each own unit independently,
  applies original-input composition vetoes and compares every retained D1 after aggregate
  relocation. New prepares require positive full-image/BLZ receipt identity and equality,
  complete unit/action/witness/hash closure and frozen selection through prepare/history;
  bounded comparisons and summaries never authorize acceptance. Historical receipts retain
  their recorded era's optional fields. All earlier model algorithms, adopted R1/L1/v8
  obligations and defaults remain unchanged; v9–v17 and their drafts were never adopted.
  Activation is a distinct recorded revision on top of v1.19, only between closed checkpoints
  after independent implementation/exact-text approval and Main's integrated full suite.
  Implementation PASS alone, this text and private comparisons grant no credit.
- **v1.19** (2026-10-17): only the new, explicitly selected immutable model
  `armlink5-inline-branchnop-v8` permits an R1-removed helper's exclusive own EHABI index
  and supported frame-only extab to disappear with its complete removable allocated
  section-group/copy closure. V8 is corrected v6 plus this rule only. The active frozen
  strict-v1/v2/v3/v4/v6 rules remain unchanged; v5 and v7 remain retired, never adopted.
  V7's rejected rule permitted partial live-COMDAT-group removal and accepted compact extab
  without the required empty descriptor-list terminator; neither behavior is corrected
  under its recorded name. V8 requires every affected group's allocated member in every
  supplied copy to have an independent R1-code or own-companion removal proof; kept,
  unmodeled or unrepresented members and unsupported group semantics refuse removal.
  Out-of-line compact extab includes the complete unwind prefix plus exactly one final
  zero descriptor-list terminator, checked separately from encoded unwind-word count.
  Shared/combined metadata, kept-function keys, required original placement, other incoming
  references, unsupported relocations, scope descriptors and incomplete/trailing data fail
  closed. Selection, both fresh full receipts, prepare and history explicitly bind v8 and
  every eliminated companion; model transitions reopen every affected R1 caller. No function,
  helper, metadata, data or denominator credit follows from this implementation or draft.
- **v1.18** (2026-10-17): only the new, explicitly selected immutable linker model
  `armlink5-inline-branchnop-v6` permits proven full-section zero-size ELF `STT_FUNC` entry
  aliases to borrow a sibling's binding or satisfy R1 entry identity. Independently bound
  names retain the frozen placement and complete-extent checks without needing that borrowing
  proof. V6 composes the separately reviewed v4 bounded-switch CFG and fail-closed endian-state
  checks with the alias-identity and legacy-placement requirements below. Frozen strict-v1,
  v2 and v3 retain their exact original semantics; v4 retains its original alias policy.
  V5 is retired, never adopted: reviewed `22cb05b` refuses explicitly bound D1/D2 placements
  that v4 credits (`func_001c6a68`, `func_001ef89c`); it is superseded by v6, not edited in place.
  Every same-COMDAT member copy's binding is resolved before removal; mixed original-bound
  and removable copies, unsupported retained copies and contradictory removed copies refuse.
  Original-bound equality, all R3 roots/CFG/reference/dependency checks, unique emitted
  ownership, strict complete-function extent and R1 provenance qualifications remain mandatory.
  Selection, both fresh receipts, prepare and finalized history bind v6, and a transition
  reopens every affected R1 caller under existing model-review rules. No checkpoint, helper,
  data or denominator credit is granted by this draft or implementation.
- **v1.17** (2026-10-17): the new immutable model `armlink5-inline-branchnop-v4` may resolve
  R1's fully bounded unsigned ARM compiler jump-table forms described in condition 4.
  Frozen `armlink5-inline-branchnop-v3` retains its original CFG policy, caller decoding and
  return classification; this revision never broadens or reinterprets that identifier.
  V4 proves the same-index immediate bound, no guard bypass, complete owned table/default
  successors, and little-endian data interpretation on every path to an address-table load.
  Unknown, unbounded, escaping and other computed transfers remain refusals. The implementation
  accepts only explicit class/encoding effect models, refusing unknown writes/state restoration.
  Existing all-path incoming/outgoing ABI checks apply to the enumerated graph. Helper shape,
  rewriting, retention, bound-callee equality, full source/object closure and QUALIFIED
  provenance obligations are unchanged. V2 is unchanged. Both fresh receipts, prepare and
  history bind v4 explicitly; transitions reopen affected R1 callers. Cause: compiler switches
  in the 2,212-byte `func_001ab680` candidate, then independent F01/F02 and F03/F04 findings
  on the rejected same-name/endian- and effect-unproved predecessors. Prior forced-context
  and private MATCH evidence is not adoption or accepted credit. Adoption must follow c008-r3
  finalization, passing independent implementation/exact-text review, and the recorded revision.
- **v1.16** (2026-10-17): accepted credit follows stable function identities across
  explicitly recorded translation-unit moves. A candidate may declare
  `moves: [{function, from, to}]` and supplies each destination's complete credited
  function set and compilation profile. Prepare revises surviving old units,
  retires empty units, and recompiles the entire proposed ledger twice. Every
  previously accepted identity survives under exactly one owner. Every credited
  identity has exactly one emitted defining unit, its credited owner, including
  weak/COMDAT definitions and names-overlay aliases; byte-identical duplicate
  copies in other units are refused too. Uncredited COMDAT identities retain
  their existing duplicate/section-placement rules. Prepare and the hash-chained
  history seal checkpoint-bound move records and `removed_units`; historical
  ledger/prepare snapshots are not rewritten. Verify validates those snapshots
  and owner transitions without requiring historical source paths to remain
  unchanged or present after later accepted revisions. With an unchanged
  denominator, a pure move changes neither accepted function count nor accepted
  byte total. Candidates without moves remain addition-only. Cause: the native
  NW4C unit needed by `func_00185bb0` and later evidence-backed consolidation
  during readability work.
- **v1.15** (2026-10-17): G4 may use `armlink5-inline-branchnop-v3`
  (`docs/LINKER.md`, rule R1) for source-defined tiny callees that armlink can
  inline and subsequently remove. All v2 bound-callee equality/refusal checks
  remain mandatory, including for rooted/retained candidate definitions. R1
  excludes every retained/root/kept section, including `__tagsym$$used`.
  Removed helpers earn no catalogue credit; their defining sources, frozen
  profiles and objects remain in the prepared ledger/hash closure, including
  helper-only units with `functions: []`. Receipts expose every removed entity
  and per-call rewrite with `target: null`. G6 requires explicit QUALIFIED
  identity provenance, a visible `[INFERENCE]` source note and manual typed
  contract/control-flow review for each affected credited caller. A helper or
  shared-header revision reopens all dependent credited callers, even when
  their source and output bytes are unchanged. Prepare records added, changed
  and removed project headers as explicit G1 revisions, including in non-R1
  checkpoints; R1 dependency expansion is empty when no R1 caller is affected.
  Cause: ARM DUI0474K §4.12 performs inlining before unused-section elimination,
  while §4.3 separately requires retention of rooted/marked sections. R1 models
  a possible removed helper, not recovered historical call identity.
  Independent implementation review: `scratch/review/linker-v3-r3/REVIEW.md`,
  PASS_WITH_QUALIFICATIONS. R1 uses the v1.14 separately reviewed, frozen selector;
  both fresh builds, prepare and history bind the same explicit model. Model
  transitions reopen unchanged affected R1/L1 functions as described above.
- **v1.14** (2026-10-17): define L1, the independent, default-off
  `literal_model=anonymous-string-records-v1`, for qualified placement of complete anonymous
  compiler-marked candidate string sections. L1 proves every candidate record, its original
  referenced address, and every byte of one contiguous witnessed original span; it does not
  prove the original TU, original complete pool extent, sharing with uncompiled units, or
  armlink's ordering algorithm. External literal data earns no additional credit. Models and
  all pool mappings are visible in match/build records; prepare compares both model fields,
  records new/revised-unit mappings and all affected unchanged-source units on a model
  transition, and history retains the literal model. Independent implementation review:
  `scratch/review/literal-records/REVIEW.md`, PASS_WITH_QUALIFICATIONS. A separately reviewed
  checkpoint selector freezes both choices before prepare's gates/builds in `selection.json`,
  passes them explicitly and identically to both fresh builds, and binds the selection and
  complete receipt hashes in prepare/history. The reviewed L1 implementation originally had
  **no** prepare selector and always selected `none`; that review alone was not adoption.
  This selection change, its independent review and this gate revision must be frozen before
  any checkpoint can use L1. Private MATCH/build flags never authorize acceptance.
- **v1.13** (2026-10-17): G3 C++ class/struct/union identity is namespace-, nesting- and
  template-specialization-aware, replacing v1.7's flat-name assumption. Definitions are compared
  by fully qualified name, including enclosing classes and specialization arguments; primary
  templates and explicit/partial specializations are distinct. Unnamed namespaces are
  translation-unit-local, including definitions from included project headers. Different
  definitions of the same qualified class remain ODR failures, and a forward declaration of a
  header-defined qualified class still requires its defining header transitively. Aliases do not
  introduce class identities. C checks and the explicit unchecked-C++ waiver are unchanged. Cause:
  the licensed NW4C integration exposed false collisions between namespaced heaps, nested iterator
  types and `iterator_traits` specializations.
- **v1.12** (2026-10-17): G3 const-write check fix. Indexing through a pointer (`obj->ptr[i] = v`)
  writes the pointee, so the pointer's own constness (a pointer member of a const object) no
  longer makes it a const write; indexing an array member of a const object still is one. Cause: a
  false positive on c006's `func_00183bc8` (`const ArchiveReader *` whose `cache` array is
  writable). Regression tests in `tests/test_interfaces.py`.
- **v1.11** (2026-10-17): reviews add step 7 (`docs/REVIEWING.md`): the caller-contract audit
  `tools/argcheck.py` over the prepared ledger, every reported candidate adjudicated; the
  integrator runs the same audit before each prepare. Cause: c004-r2 and c005 both failed review on
  empty/wrapper/callback prototypes that dropped caller-evidenced arguments. Also: compiler profiles
  `sdk` and `middleware` (ARMCC 4.1 b791, `docs/COMPILER.md`) join `game`; a unit's ledger profile
  is the one its bytes match, and reviewers check that non-`game` units are plausibly SDK/middleware.
- **v1.10** (2026-10-17): G3 (`tools/interfaces.py`) implements the v1.9 source policy and two
  integration safeguards. (a) CP15 named-register variables (`register` storage, `__asm("cp15:...")`)
  are audited as ordinary declarations; `__asm` statements, blocks, assembly functions and
  core-register bindings (`__asm("r0")`) still fail. `__svc` declarations keep their ABI
  annotation. (b) The pinned compiler's standard C headers audit cleanly (`__nothrow`, format
  annotations, anonymous-union pragmas recognised; `__int64` normalised; `__softfp` kept); packing
  and unknown attributes/pragmas still fail closed. (c) A unit source containing an `INTEGRATOR:`
  marker comment (the authors' integration to-do marker) fails the audit. Shared declarations:
  `include/ctr/svc.h` (raw kernel ABI for every SVC that `__svc` can express; r4/r5 calls such as
  ControlMemory deliberately undeclared) and `include/ctr/cp15.h`. Cause: the ARMCC-extensions
  ruling, and c005's units that include <string.h> being marked unchecked.
- **v1.9** (2026-10-17): source policy follows the user ruling
  `docs/rulings/2026-10-17-armcc-extensions.md`: `__svc(N)` declarations, CP15 named-register
  variables and ARMCC intrinsics count as C (declared once in a shared header; each use a
  qualification on the function's review row); `__asm` statements/blocks and embedded-assembler
  functions stay refused. Reviewers apply it under G6 (`docs/REVIEWING.md` step 2). The G3
  interface parser does not yet accept named-register declarations (`__asm` raises an interface
  error), so no unit using them can pass prepare until a later revision adds that support.
  Also recorded: every subagent, both reviewers included, runs one model family
  (`docs/rulings/2026-10-17-reviewer-model-family.md`); the cross-family clause below remains
  "where possible".
- **v1.8** (2026-10-16): the linker model is part of acceptance. Builds use the armlink emulation
  `armlink5-inline-branchnop-v2` (`docs/LINKER.md`; independent review PASS_WITH_QUALIFICATIONS in
  `scratch/review/armlink-inline/REVIEW-v2.md`); `prepare` records `linker_model` and every
  emulated rewrite inside new or revised units (`linker_rewrites`), G4 requires both builds to use
  the same model, the history entry records the model, and reviewers check each rewrite's callee
  choice (`docs/REVIEWING.md` step 6).
- **v1.7** (2026-10-16): class/struct/union names are one project-wide namespace for C++ units.
  G3 compares every definition in a project header with same-named definitions in C++ units (ODR),
  and refuses a C++ forward declaration of a header-defined name in a unit that does not include
  that header (transitively). Cause: `c003-wave2-r2` review F01 — `include/game/screen.h`
  completed `struct Widget` as a 0x94-byte display object while accepted `game_heap.cpp` forward-
  declared a different 0x48-byte `Widget`; the v1.6 check read only `.cpp` text.
- **v1.6** (2026-10-16): (a) finalize is revision-aware — the drift check exempts exactly the
  prepare-declared `revised_units`/`revised_headers` (already pinned to their prepared hashes) and
  still refuses any other change to accepted files; before this, v1.4 revisions could never be
  finalized (`c003-wave2` review F02). (b) G3 refuses a local `extern "C"` declaration in a C++
  unit of an address-named symbol that a C unit or header also declares, or that two C++ units
  declare: shared symbols come from `include/` headers, because C++ declarations are not
  type-checked (`c003-wave2` F01, a C++ caller still using renamed types).
- **v1.5** (2026-10-16): a review binds exactly the prepared files — the current hashes of the
  sources and headers named in `prepare.json` — and lists headers added since prepare
  (`headers_added_since_prepare`) without being unbound by them. Finalize still requires the whole
  header tree to equal the prepared one. Cause: `c002-wave1-r2` — the integrator created two
  unrelated wave-2 headers while the second review ran, so its record hashed a different tree and
  finalize refused it (correctly under v1.4). r2 stays unfinalized; its successor gets fresh
  reviews. Integrator rule: no new files under `include/` while a checkpoint is under review.
- **v1.4** (2026-10-16): revised accepted material is reviewed again. `prepare` records
  `revised_units` (accepted units whose source differs from the last accepted entry) and
  `revised_headers`; G6 requires a verdict row for every function in a revised unit, as for new
  units. Cause: unifying wave 2 needed a correction to an accepted c001 prototype
  (`func_001795bc` takes no argument); without this, such an edit would be rebuilt but unreviewed.
- **v1.3** (2026-10-16): headers bound like sources. `prepare`, each review and the history entry
  record the SHA-256 of every project header (all files under `include/`, plus `.h/.hh/.hpp/.inc`
  under `src/`); G7 refuses a review bound to other header hashes or a header changed since
  prepare; G8 refuses an accepted header that changed or disappeared (new headers are allowed).
  Cause: `c002-wave1` review F02 — the shared `include/game/bss_0049ecf0.h` was unbound, so a
  header edit after review could have changed credited objects unnoticed.
- **v1.2** (2026-10-16): G0 clean tree. `prepare` refuses a working tree with any uncommitted or
  untracked non-ignored file and records the HEAD `commit`; reviews and finalize bind to that
  prepare. Cause: `c001-pilot-r3`'s suite ran against another agent's in-progress
  `tools/analyze.py` edit in the shared checkout and failed. Agents that edit tracked tools work
  in their own git worktree from now on. Test `tests/test_accept.py::test_prepare_refuses_a_dirty_tree`.
- **v1.1** (2026-10-16): `prepare.json` again records the per-gate `checks` map (v1 tooling dropped
  it through an editing error; gate logic and `result` were unaffected). Regression test
  `tests/test_accept.py::test_prepare_records_every_gate_result`. The defective record
  `accept/c001-pilot/` is kept unfinalized (see its DEFECT.md); the candidates were re-prepared as
  `c001-pilot-r2`.

Changing anything below needs a recorded revision here (new version, date, reason) **before** the
next checkpoint is prepared. A batch never runs under a gate design that changed mid-batch.

## Adoption sequencing and accepted text sources

The earlier revision entries and normative blocks preserve the final accepted text from:

- v1.14 L1 and its selector, v1.15 R1 and the same selector, and the mandatory adoption/reviewer
  checklist: `scratch/review/adopt-r1-l1-r2/REVIEW.md`, “Exact GATES text accepted”
  (PASS_WITH_QUALIFICATIONS, `84f0b3a11da06e8ab17504b057ce95027b59b9d2`).
- L1 conditions and witnessed-span qualification: `scratch/review/literal-records/REVIEW.md`,
  §6 (PASS_WITH_QUALIFICATIONS); the later selector review supplies the adopted selection text.
- R1 conditions 1–8, including mandatory F03 reviewer checks:
  `scratch/review/linker-v3-r3/REVIEW.md`, “Exact GATES text accepted”
  (PASS_WITH_QUALIFICATIONS, `d51d84e8badb1d5db90d7047f578f0add4959faf`).
- v1.16 rehoming entry, G2/G4/G6/G7/G8 rows and move-review obligations:
  `scratch/review/ledger-rehome-r2/REVIEW.md`, “Exact acceptable GATES text”
  (PASS_WITH_QUALIFICATIONS, `806b8575149b54469711b122fd491f224429e7bb`). Only that
  review's explicitly permitted revision-number change, v1.14 to v1.16, is made.
- v1.17 bounded-switch entry, R1 introduction and conditions 4 and 7:
  `scratch/review/r1-jumptables-r3/REVIEW.md`, “Exact acceptable GATES text”
  (PASS_WITH_QUALIFICATIONS, reviewed tip `5187259c427b8fc854642520ded03b7743320be6`);
  `SEAL.json` binds approved normative text SHA-256
  `7af3169709c57f170caf55c857d7eb9661bba67d5d87c7b7bf961d5faeb67066`.
  The sole sequencing update, c008-r2 to c008-r3, is explicitly approved by
  `scratch/review/models-v6/GATES-ACCEPTED.md`, Stage A.
- v1.18 v6 entry, adoption sequencing, model authorization, alias/legacy-placement boundary
  and remaining obligations: `scratch/review/models-v6/GATES-ACCEPTED.md`, Stage B
  (PASS_WITH_QUALIFICATIONS, reviewed tip `5bb20a9a3251e83cddc37d6b64a166679ebd8e51`);
  `scratch/review/models-v6/SEAL.json` binds accepted-text SHA-256
  `8527da3980abb976df18dfcaa9934e742c4e339916a2e3af083c3279573a5094`.
- v1.19 v8 entry, adoption boundary, R1 model-selection addition, complete own-unwind closure
  and G4/G6 reviewer additions: `scratch/review/exidx-v8/GATES-ACCEPTED.md`
  (PASS_WITH_QUALIFICATIONS, implementation `75c4aa51fdc2a00e82ce5b60a6552ff6904eb50b`,
  reviewed tip `7304f5c0a4ad891f0f3602a86c265b7fd2b57b46`); `scratch/review/exidx-v8/SEAL.json`
  binds accepted-text SHA-256
  `4886bfc5fe81c2349c044c216ef6814064d6d5763f06ba024569dbae1c095ea9`. The branch's later
  merge of main (`70fe237`) reconciles `docs/LINKER.md` status text only.

The v1.20 implementation was separately reviewed at `scratch/review/linker-v18/codex/`
(PASS, no findings; source `4a071371317fd0c0ac49074632f4c5316ecfea0f`, evidence/documentation
tip `fdc61f7ef6863e2eacde2d20fab4a5d861dbaf56`). Historically, that seal did **not** itself
approve exact v18 gate text or adoption; separate exact-text approval (bound to the committed
hashes in `scratch/integrator/linker-unref/GATES-v1.20-TEXT-r2.json`) preceded v1.20's recorded
adoption on 2026-10-23 (`docs/STATUS.md`).
The v11–v17 author drafts, including the unchanged v16-era `GATES-DRAFT.md`, remain
never-adopted historical evidence, not accepted v18 text.

The selector re-review requires the following integration order verbatim:

> **Required integration order:** finalize `c007` with pre-selector tooling as legacy sequence **7**, then merge this selector before preparing sequence **8** (`c008`). The fixed creation boundary is part of the safety argument, not an optional naming convention. This review does not authorize merging before that legacy finalization, retroactively selecting a checkpoint, or granting new function/data credit. The substantive R1 and L1 review qualifications remain mandatory.

Sequence 8 and every later checkpoint require the frozen selection binding regardless of
schema/model labels. Gate activation must precede the first relevant prepare and never occur
during a checkpoint's review. Historical prepared/finalized evidence is not rewritten.

### V4/v6 adoption sequencing

**Required integration order:** finalize and close `c008-r3` under its existing frozen
evidence and GATES v1.16; adopt the exact v4 edits below first; then adopt the distinct
v6 revision and boundary below before the first new prepare selecting v6. V5 is never
authorized. Do not edit an in-flight checkpoint or historical evidence. This review
performs no adoption and grants no source/helper/data/denominator credit.

V6 activation is permitted only after the `c008-r3` checkpoint has finalized and its
frozen evidence is closed, after the independently approved v4 implementation and exact gate
text have been adopted, and after this v6 implementation/exact-text proposal receives focused
independent re-review. Adopt v6 under a distinct recorded revision before the first new prepare
selecting it. Do not change gates during a checkpoint, rewrite historical selection/prepare/
receipt/history evidence, merge a stale feature parent, or reinterpret strict-v1/v2/v3/v4 or
retired v5 under another name. A private MATCH and passing checks grant no checkpoint,
function, helper, data or denominator credit.

### V8 adoption sequencing

Adopt this as a distinct recorded revision on top of frozen GATES v1.18. Preserve all
v1.17/v1.18 provisions and historical evidence; do not replace main with the author
branch GATES v1.16 file. Activation requires this passing independent implementation/
exact-text review, Main running the integrated full suite, and finalization and closure
of any active checkpoint under its existing frozen evidence before a new prepare selects
v8. Do not change gates during a checkpoint or retroactively select any checkpoint.
The inherited otherwise-v4/v6-only bounded-switch and function-entry-alias authorizations
also apply under explicit v8 selection; no older model identity or proof is changed.
Only the complete own-unwind exception below extends the v6 reference-removal boundary.
This approval performs no adoption and grants no source, helper, metadata, data or
denominator credit.

### V18 adoption sequencing

Adopt v1.20 as a distinct recorded revision on top of frozen v1.19, preserving all earlier
accepted provisions and historical selections/receipts. Activation requires the reviewed v18
implementation, separate passing independent review of these exact committed gate texts,
Main running the integrated full suite, and finalization and closure of every active
checkpoint under its existing frozen evidence. Record the revision only **between**
checkpoints and before the first new prepare selecting v18. Do not change an in-flight
checkpoint's gates/model or retroactively reinterpret any earlier selection.

The inherited otherwise-v4/v6/v8 bounded-switch, function-entry-alias, independent-binding,
R1 and complete own-unwind authorizations also apply under explicit v18 selection. Only
the narrowly witnessed U1 rule below extends the adopted elimination boundary; ordinary
R1 still requires its actual eligible inlined-call proof. Every model transition reopens
all affected R1 callers, together with existing L1/U1 owner and helper/header dependencies.
Strict/v2/v3/v4/v6/v8 algorithms remain frozen; selectable v9–v17 retain their historical
rules and are not adopted by this revision. Defaults remain v2 / literal `none`.

This text and its implementation review perform no adoption and grant no checkpoint,
function, helper, metadata, data or denominator credit. Private MATCHes, bounded comparisons,
focused tests and author audits cannot substitute for the recorded activation sequence.

### V20 adoption sequencing

Adopt v1.22 as a distinct recorded revision on top of frozen v1.20, preserving all earlier
accepted provisions and historical selections/receipts. Activation requires the reviewed v20
implementation, separate passing independent cross-family review of these exact committed gate
texts, Main running the integrated full suite, and finalization and closure of every active
checkpoint under its existing frozen evidence. Record the revision only **between**
checkpoints and before the first new prepare selecting `armlink5-inline-branchnop-v20`. Do not
change an in-flight checkpoint's gates/model or retroactively reinterpret any earlier selection.

The inherited v4/v6/v8/v18 bounded-switch, function-entry-alias, independent-binding, R1,
complete own-unwind, and witnessed U1 authorizations also apply under explicit v20 selection.
Only the narrow fail-closed non-allocated COMDAT member signature deduplication rule in v1.22
extends v18's duplicate-global check (admitting identical unreferenced zero-size `STT_OBJECT`
symbols in matching non-allocated `GRP_COMDAT` members when zero `group_declaration_issues`
exist; every allocated relocation targeting such a symbol refuses). Every model transition
reopens all affected R1 callers, together with existing L1/U1 owner and helper/header
dependencies. Frozen `strict-v1`..`v18` algorithms remain unchanged; selectable `v9`–`v17`
retain their historical rules and are not adopted; `v19` remains retired and never adopted.
Defaults remain `armlink5-inline-branchnop-v2` / literal `none`.

This text and its implementation review perform no adoption and grant no checkpoint,
function, helper, metadata, data or denominator credit. Private MATCHes, bounded comparisons,
focused tests and author audits cannot substitute for the recorded activation sequence.

### V21 adoption sequencing (adopted v1.23, 2026-12-07)

Adopt v1.23 as a distinct recorded revision on top of frozen v1.22, preserving all earlier
accepted provisions and historical selections/receipts. Activation requires the reviewed v21
implementation, separate passing independent cross-family review of these exact committed gate
texts, Main running the integrated full suite, and finalization and closure of every active
checkpoint under its existing frozen evidence. Record the revision only **between**
checkpoints and before the first new prepare selecting `armlink5-inline-branchnop-v21`. Do not
change an in-flight checkpoint's gates/model or retroactively reinterpret any earlier selection.
`tools/accept.py` accepts every registered model name, so this barrier is procedural: a
prepare that selects `armlink5-inline-branchnop-v21` before v1.23 is recorded as adopted is
invalid and must be discarded, not reviewed.

The inherited v4/v6/v8/v18/v20 bounded-switch, function-entry-alias, independent-binding, R1,
complete own-unwind, witnessed U1 and non-allocated COMDAT authorizations also apply under
explicit v21 selection. Only T1 and T2 in R1 condition 4 below extend the call-context CFG;
neither adds a helper shape, rewrite, placement, comparison or removal rule. A v20→v21
transition reopens every affected R1 caller with its helper/header dependencies, exactly as
earlier model transitions do. Frozen `strict-v1`..`v20` algorithms remain unchanged;
selectable `v9`–`v17` retain their historical rules and are not adopted; `v19` remains retired.
Defaults remain `armlink5-inline-branchnop-v2` / literal `none`.

This text and its implementation review perform no adoption and grant no checkpoint,
function, helper, metadata, data or denominator credit. Private MATCHes, bounded comparisons,
focused tests and author audits cannot substitute for the recorded activation sequence.

### V22 adoption sequencing (proposed v1.24, pending)

Do not select v22 in a checkpoint until two independent sealed reviews of the exact committed
implementation, tests and gates text pass under the existing reviewer/family rules, Main's
integrated suite passes, and v1.24 is recorded **between** closed checkpoints. Revision r1
(`b1d3d8cd7`) failed both reviews and r2 (`1b5fa57dc`) one of its two, so r3 is a new commit that
needs two new seals; no earlier seal carries over. The drafts and
private author comparisons are not adoption evidence. A premature prepare must be discarded;
never upgrade an in-flight prepare. Previously frozen models and receipts are not reinterpreted.
A selection change reopens all affected R1, L1 and U1 owners as before and every credited
function in a T3-owning unit, with its headers and evidence. A removed body earns no credit.

### V23 adoption sequencing (proposed v1.25, pending)

Do not select v23 in a checkpoint until two independent sealed reviews of the exact committed
implementation, tests and gates text pass under the existing reviewer/family rules, Main's
integrated suite passes, and v1.25 is recorded **between** closed checkpoints. A premature prepare
must be discarded; never upgrade an in-flight prepare. Previously frozen models and receipts,
v22 included, are not reinterpreted. A v22-to-v23 selection reopens every affected R1 caller (R1-C
admits 213 catalogued call contexts that v22 refuses), every credited function in a T3- or
U2-owning unit, and every unit whose header set changes, with their evidence. A removed body
earns no credit; the units this proposal was measured with (`docs/LINKER.md`) are evidence of the
rules, not credit, and enter the ledger only through an ordinary checkpoint.

## Author loop (no gate, private)

`tools/packet.py` → C/C++ → `tools/match.py --profile game` until `MATCH`. Per-function oracle:
compile with the frozen profile, strict in-place link (`tools/inplace.py`), byte compare over the
catalogued extent. Fails closed on: unresolved or unbound symbols, aliased or misaligned sections,
contradictory COMDAT copies, unsupported relocations, veneer needs, multi-function sections.

## L1 — qualified anonymous string-record placement

`--literal-model` is independent of `--linker-model`; its default is `none`. The immutable rule
`anonymous-string-records-v1` may permute a complete candidate `.conststring` or `.constwstring`
section only when all of the following hold:

1. The actual allocated ELF section is readonly, non-executable, non-BSS, relocation-free and
   non-COMDAT, with both SHF_MERGE and SHF_STRINGS. Character entity size is respectively 1 or 2;
   alignment is that entity size or 4. Every definition in the section is a local STT_SECTION
   symbol at offset zero. A familiar name without these flags, named object or exported alias
   is not eligible; ordinary `.constdata` and unmarked `.conststrlit` are not eligible.
2. The complete candidate section is positive-sized and at most 1 MiB, and parses into at most
   4,096 unique, nonempty, completely terminated records. Only zero alignment padding may
   separate records. Duplicate/empty/unterminated records and trailing padding fail closed.
3. Every candidate record has a placed incoming ABS32/TARGET1 relocation against its local
   section symbol with an addend exactly at the whole-record start. Every non-NONE incoming
   reference must satisfy that rule. Unplaced referring sections, unsupported relocations and
   interior/suffix references fail. Repeated references to a record must agree on one original
   address; every candidate record must have a witness.
4. Original record addresses come only from original values at the placed relocation positions.
   No image search, nearest-content lookup, names override, supplied address map or choice
   among equal-content hits is permitted. The addresses must form a bijection over one aligned,
   contiguous span of exactly the candidate section size, outside catalogued functions and BSS.
   Ordinary section-overlap checks apply within and across candidate units without exemption.
5. Candidate records plus their zero padding, reordered to those addresses, must reproduce every
   byte of that witnessed span exactly. No candidate record may be omitted; no original payload
   may be copied into output. Altered contents/padding, gaps, tail sharing, distinct-record
   aliasing or a changed extent fail. L1 proves completeness of the candidate section and this
   witnessed span, NOT completeness or ownership of the original compiler/linker pool: additional
   original records outside the span and sharing with uncompiled units are not established.
6. The complete catalogue extent of every credited function, including relocated pointers and
   all nonrelocated bytes, must still match exactly. L1 introduces no instruction rewriting,
   masking, scheduling change, relaxed function extent or denominator change. A separately
   selected branch model retains only its own already-reviewed rules and qualifications.

Each match/build records independent `linker_model` and `literal_model` fields. Every eligible
pool, including an identity permutation, has a `literal_rebindings` entry naming L1, object/TU
ownership, section/index, base/size, record/reference counts and every candidate/output record
offset and size. Receipts must not contain literal contents. Review the actual compiled metadata,
witness coverage, full-span equality and every record mapping. No literal data is added to
function credit; original pool extent/order/ownership and ordinary standalone all-source linking
remain qualifications. Natural source and interface review remain mandatory: no unused pool
seeding, artificial order-only declarations, section attributes, emitted byte blobs, inline
assembly or address-magic aliases are authorized by L1.

Acceptance remains default-off. Before a checkpoint can select L1, the separately reviewed,
recorded checkpoint-selection change below must be frozen and this gate revision adopted.
Freeze the choice before prepare's gates/builds, pass the identical explicit choice to both
fresh builds, bind it in prepare/history, and preserve all mappings in the full receipts.
Review every affected unit's use, including unchanged-source units when a model selection changes;
prepare's new/revised-unit summary alone is not an exhaustive use list. A private MATCH or build
flag is never acceptance adoption. Existing G3, G4, G5, G6 and G7 obligations remain unchanged.

### Checkpoint selection — normative addition with v1.14

1. `accept.py prepare --checkpoint NAME --candidates PATH --linker-model ID --literal-model ID`
   selects independent checkpoint-global models. Defaults are explicitly materialized as
   `armlink5-inline-branchnop-v2` / `none`, not inherited from the previous checkpoint.
   Unknown/retired identifiers are refused before creating the checkpoint. CLI/API arguments,
   not optional candidate-manifest overrides, are authoritative. This matches existing
   author/build identifiers and makes the opt-in visible at invocation without reinterpreting
   existing manifests. A model requiring an unadopted gate revision is not authorized merely
   because the selector accepts its identifier.
2. Before any prepare gate/build, exclusive `accept/NAME/selection.json` freezes both choices.
   Both calls to `build(..., fresh=True)` receive both exact identifiers explicitly. Failed
   preparations keep their chosen models and name; no retry or later mutation can opt in.
   Prepare compares both model fields across builds **and against the frozen choice**, so two
   identically wrong/substituted receipts still fail even when their output bytes agree.
3. Schema-2 `prepare.json` binds the selection hash, both choices, both complete receipt hashes,
   each build's model inputs, and the ordinary source/header/profile/catalogue/ledger closure.
   Full receipts preserve every mapping, identity permutation, rewrite and removed entity,
   including helper-only units' source/object/profile attribution. No payload is emitted.
4. `model_uses` exposes every current R1 caller, removed-helper unit, L1 owning unit and full
   mapping, not just new/revised sources. `model_changes` compares both models to the previous
   finalized choices (historical absent linker/literal fields mean the old v2 / `none`
   baseline for transition selection only). On either model transition, `model_reviews`
   reopens every current R1 caller and conservatively every credited function in each current
   L1 pool-owning unit, even with unchanged source/output hashes. This is a conservative review
   set, not proof of a recovered per-function string-use graph. R1 helper/COMDAT/header revision
   expansion remains independently mandatory even when the model selection stays unchanged.
5. Independent review covers all new/revised/dependency/model-transition functions. Review and
   finalize recheck selection and full receipt hashes; finalize rejects any missing, changed,
   nonfresh, failed, differently selected or output-divergent receipt. History binds both
   choices and selection hash through the prepare hash. `verify` rechecks that closure without
   private ROM inputs. Existing schema-1 checkpoints retain their frozen verification rules;
   no historical artifact is rewritten or retroactively selected.
6. The selector changes no source-policy, typed-interface, catalogue extent, denominator,
   result-qualification or independent-review obligation. Merely implementing this selector,
   obtaining a private MATCH or passing the suite is not adoption and grants no new credit.

### G4 selection/L1 requirements retained from v1.14

The following accepted v1.14 G4 row remains mandatory in addition to the v1.16 rehoming row
in the checkpoint table; the later row does not weaken selection, receipts or L1 obligations.
Verbatim from `scratch/review/adopt-r1-l1-r2/REVIEW.md`, “Replace G4's table row”:

```markdown
| G4 | Two fresh builds | `prepare` | either `tools/build.py` build (fresh: no object cache) fails, outputs differ, either independent model field (`linker_model`, `literal_model`) differs between the builds, or either differs from the frozen explicit selection. Each build: every credited function an ordinary catalogued function, exact size, equal to the original on its own before being written; every selected L1 pool satisfies L1 and is recorded; no overlapping sections across units; no duplicate global definitions; `code.bin` equal to the original; recompressed `.code` equal to the stored ExeFS `.code`. External data earns no additional credit. Selection and complete receipts remain bound through finalize/history verification |
```

Under explicit `armlink5-inline-branchnop-v20` selection (after v1.22's adoption sequence above),
the G4 "no duplicate global definitions" requirement (and v1.16 rehoming G4's "existing
duplicate-global checks" below) retains every existing refusal for allocated, non-COMDAT,
mismatched, or referenced globals, and permits **only** the narrow v1.22 exception: duplicate
`STB_GLOBAL`/`STB_WEAK` `STT_OBJECT` symbols (`st_value == 0`, `st_size == 0`, identical
binding and visibility) whose every occurrence is defined in a non-allocated member section of an
issue-free `GRP_COMDAT` (`flags == 1`) `SHT_GROUP` satisfying all checked v1.22 header/reference
invariants (`sh_size % 4 == 0`, `sh_flags == 0`, `sh_addr == 0`, zero or power-of-two
`sh_addralign`, `sh_entsize == 4`, `sh_link == .symtab`, non-empty signature,
`group_index < member` for all members, member `sh_addr == 0` and zero or power-of-two
`sh_addralign`, and no outside-group `sh_link`, `SHF_INFO_LINK` `sh_info`, flagged `SHT_REL`
`sh_info`, or `SHT_RELA` `sh_info` targeting the member; unflagged (`sh_flags == 0`) `SHT_REL`
`sh_info` such as ARMCC 4.1/5.04's `.rel.debug_frame` and `.rel.ARM.exidx` is explicitly
tolerated) with identical `(group_signature, section_name,
sh_type, sh_flags)` across a combined build with zero `group_declaration_issues`, and with no
allocated relocation targeting any non-allocated group member symbol (e.g. ARMCC 4.1/5.04 DWARF
`__ARM_grp_.debug_frame$__ARM_common_memcpy4_5` group-member symbols). All earlier models
(`strict-v1`..`v18`) retain their exact frozen behavior unchanged: `v14`..`v18` (which enable
`complete_symbol_resolution`) continue to refuse these non-allocated duplicates, while
`strict-v1`..`v13` retain their pre-v14 allocated-global resolution behavior.

### R1 — candidate-only inlined and removed callee

R1 is permitted only for a new checkpoint prepared after the applicable gate
revision and a passing independent implementation review, under the explicitly
recorded model `armlink5-inline-branchnop-v3` or, after adoption of the bounded-switch
revision below, `armlink5-inline-branchnop-v4`. Both fresh G4 builds, prepare and
finalized history must bind the same explicitly selected model. Existing
prepared/finalized checkpoints do not change gates or model. Author-loop opt-in
matches alone do not authorize acceptance; the acceptance build path must actually
select and record the chosen model.

The bounded-switch CFG proof policy is selected only by
`armlink5-inline-branchnop-v4`. Frozen `armlink5-inline-branchnop-v3` records
retain their original meaning; this revision does not broaden or reinterpret
that identifier. Selection, both fresh receipts, prepare and finalized history
bind the new identifier, and transition review reopens all affected R1 callers
as required by the existing selector. Strict/v2/v3 behavior is not changed.

R1's model-selection introduction and the v4-only bounded-switch authorization also admit the
distinct `armlink5-inline-branchnop-v6` identifier only after the v6 revision is independently
approved and frozen. V6 must satisfy all corrected v4 bounded-CFG, modeled-effect and owner-
state proof conditions, plus the entry-alias/legacy-placement conditions below. This adds a
separately selected composite; it does not change strict/v2/v3/v4 or resurrect retired v5.
The default remains v2. Selection, both fresh receipts, prepare and finalized history must
name v6 explicitly; the existing transition review reopens all affected R1 callers. No old
or in-flight checkpoint is retroactively selected or reinterpreted.

After this complete v8 implementation and exact text receive independent approval and this
revision is frozen, R1 also admits the distinct `armlink5-inline-branchnop-v8` identifier.
V8 inherits every approved v4 bounded-CFG/effect/state condition and corrected-v6 alias,
independent-binding, COMDAT, retention and placement condition. Its only exception to v6's
all-reference/unwind boundary is the complete own-companion rule below. V7 remains retired
with its historical failure reason; no old identity is broadened or silently reinterpreted.
Default selection remains v2 / literal `none`. Both fresh G4 builds, immutable selection,
prepare and finalized history must name v8 explicitly. Existing model-transition and
helper/header/COMDAT dependency reviews remain mandatory, including unchanged credited
callers and helper-only ledger units. A private MATCH is neither adoption nor acceptance.

After v1.20's separate implementation/exact-text approval and adoption sequence, R1 also
admits the distinct `armlink5-inline-branchnop-v18` identifier. It inherits all adopted
corrected-v4/v6/v8 R1, alias, retention, comparison, own-unwind and review obligations.
The U1 section below is a separate removal proof, not an R1 call-proof waiver,
general dead-section collector or permission to select any never-adopted v9–v17 draft.

After v1.22's separate independent cross-family approval and adoption sequence, R1 also admits
the distinct `armlink5-inline-branchnop-v20` identifier, inheriting all adopted
corrected-v4/v6/v8/v18 R1, alias, retention, comparison, own-unwind and review obligations
without reinterpreting any earlier model or resurrecting retired `v19`.

v1.23 (adopted 2026-12-07): after its separate independent approval and adoption
sequence, R1 also admits the distinct `armlink5-inline-branchnop-v21` identifier, inheriting all
adopted corrected-v4/v6/v8/v18/v20 R1, alias, retention, comparison, own-unwind and review
obligations, plus only the T1/T2 call-context refinements in condition 4.

v1.25 (proposed, not adopted): after its separate independent approval and adoption sequence, R1
also admits the distinct `armlink5-inline-branchnop-v23` identifier, inheriting every adopted v22
obligation, plus only the R1-C argument refinement in condition 4 (`R1-C` below). U2 and the T3
refinements are separate removal rules, not R1 call proofs.

A credited caller may use R1 only when all the following conditions hold:

1. The complete callee section is compiled from supplied source under a frozen
   profile in this candidate build, in the caller object or another supplied
   object. Its defining unit remains in the ledger and every receipt with
   source/object hashes even when `functions: []`. An external declaration,
   guessed library body, ROM bytes or fabricated original address is insufficient.
2. No function, alias or other binding gives the section an original address.
   Reserved address names remain reserved. Every binding overlapping a
   catalogue function, entry or extent takes the retained-callee path, retaining
   all v2 equality/refusal checks. Retention metadata never waives those checks
   or by itself proves calls should remain ordinary BLs. An uncatalogued bound
   address is refused. An R1 section is not entry/root/used/retain/exported,
   explicitly kept, first/last or otherwise required to survive removal.
   Unknown supplied retention metadata fails closed; explicit root selectors
   must resolve. Retention propagates to every copy/member of the COMDAT entity.
   Unexamined linker scripts/options are not evidence of removability.
3. The whole section is executable, word-aligned, wholly ARM code, non-NOBITS,
   exactly 4 or 8 bytes, with every function entry at offset zero spanning the
   complete section. Only nonreferencing `R_ARM_V4BX` markers are allowed. Its
   own compiled body satisfies unchanged I1–I3, including all PC/LR/control-
   transfer/exception/branch-NOP exclusions. The non-return instruction reads
   only r0–r3/flags and writes only r0–r3/r12/flags; SP and callee-saved registers
   are preserved. Aliases and identical COMDAT copies are one entity;
   contradictory copies are refused.
4. Every use is an actual compiler-produced relocated ARM BL/BLcond exactly to
   that entry, at catalogued original ARM code, satisfying unchanged I1–I3
   encodings/conditions. The original-code call-ABI CFG filter must pass. Each
   input is defined within the preceding four straight-line words on every
   incoming path, is an unmodified actual incoming caller argument, or is an
   unmodified actual r0/r1 result of a preceding unconditional call on every
   path. Conditional definitions/calls alone do not establish input provenance
   (v23 alone admits one conditional definition, under `R1-C` below).
   Entry forwarding does not waive the outgoing check. All decoded successors,
   including both conditional arms and every resolved branch/table target, are
   checked for reads of r1–r3/r12/flags before unconditional definitions up to
   calls/returns or decoded code-range ends. r0 may be a result and I1 requires
   no inputs. These checks do not prove the argument/result types,
   interprocedural liveness, or that the original source contained a call.

   Only explicitly selected v4 may resolve the following bounded ARM switch
   transfers as otherwise indirect table edges. Let A be the original instruction
   address and rM a non-PC index register. An unconditional immediate CMP rM, #N must guard
   ADDLS pc, pc, rM, LSL #2 (branch table) or
   LDRLS pc, [pc, rM, LSL #2] (absolute-address table).
   The unsigned LO forms are also allowed: LS enumerates exactly indices
   0..N, LO exactly 0..N-1, with at least one entry. The immediate uses ARM's
   decoded rotate encoding. Neither table contents nor apparent table length
   supplies a missing bound. Other predicates, signed comparisons, register
   bounds, scales/bases, writeback, subtractive indexing and unguarded or
   otherwise computed PC writes are not resolved.

   All words between compare and transfer must be contiguous modeled ordinary
   instructions that cannot change the index or NZCV. Conditional writes are
   possible writes. Only explicit instruction-class and validated A32-encoding
   allowlists may establish these effects. Decode architectural core destinations,
   paired/multiple-load destinations, base writeback and NZCV directly; missing
   decoder writes, update_flags or control-flow groups are never safety evidence.
   An unmodeled or invalid subencoding refuses the window. No call or other
   control transfer intervenes. No catalogue entry, direct B/BL/BLX target or
   otherwise-resolvable table target may enter after the compare through the
   transfer. Re-entry at the compare repeats the bound and is allowed.

   Every slot is at A + 8 + 4*i. A branch-table slot is an unconditional
   direct ARM B whose destination is decoded caller code; the CFG visits
   both the entry B and that destination. An address-table slot is a complete
   aligned absolute-address word in this caller's catalogued pool/literal
   data, and its destination is decoded caller code. Instructions and pool
   words are limited to their declared ranges clipped to the owning
   function's complete extent. Pool/data bytes cannot supply instructions,
   and code bytes cannot supply address-table words. Image search, neighboring
   owners, candidate relocations and arbitrary memory reads are not witnesses.
   Thumb, misaligned, data, undecoded and out-of-extent table destinations fail.

   For an LDR address table, little-endian data interpretation at the load must
   be established on every incoming path. A reachable SETEND or other unresolved
   change of data-endianness state is a refusal unless that state is independently
   proved little-endian at the load. A change before the comparison is subject to
   the same requirement; preserving the index and NZCV flags alone is insufficient.
   The target uses the little-endian public ARM ABI at catalogue entries and
   conforming call returns. Before either table form resolves, every decoded
   owner instruction, even unreachable, must pass the explicit effect allowlist:
   ordinary integer data-processing/immediate-shift, validated scalar/double/
   register-list memory with every destination/writeback, ordinary multiply,
   scalar VFP data/memory and explicit VMOV/FPSCR-VMRS/FMSTAT transfers, compiler NOP,
   or recognized branch/call/ordinary-return encodings. Each admitted subencoding
   must have modeled core/NZCV and processor-state effects; class membership
   alone is insufficient. Unsupported or invalid subencodings fail closed.
   Ordinary VFP writes to FP registers/FPSCR do not set core NZCV; FPSCR VMRS
   to APSR (FMSTAT) does. Calls retain the manual LE ABI-return contract.

   Generic coprocessor/exclusive instructions, including MRRC and LDREXD with
   any predicate, are not admitted by an empty write list. All RFE variants and
   other exception/status restores are unmodeled, unknown control flow and a
   refusal of the owner-state proof, even when the decoder omits PC/CPSR writes
   or branch groups. SETEND/MSR/MCR/CPS are likewise outside the allowlist.
   This rule includes instructions before the compare, on one predecessor or
   unreachable, and apparently LE-restoring instructions. Conservative false
   negatives are intentional; no interprocedural processor-state recovery is claimed.

   The not-taken successor at A + 4 is an unconditional direct branch to
   decoded caller code or an ordinary recognized return; it cannot fall into
   the table or leave the caller through an unexamined default branch. Ordinary
   recognized returns are BX lr, plain MOV pc, lr, and
   LDMIA sp!, {..., pc}/POP. Merely reading LR while writing PC, generic decoder
   return groups, exception-return encodings and arbitrary PC loads do not
   establish returns. Predicated recognized returns elsewhere retain their
   conditional fall-through paths. The CFG includes the default and every
   bounded slot; repeated address targets may share a successor but no
   distinct path may be omitted. Every reachable unknown indirect transfer,
   including any rejected table pattern, still fails closed. No function-name,
   address-specific, forced-consistent or other input-specific exception is
   permitted. This is bounded control-flow recovery, not evidence of a
   historical helper identity or an execution of armlink.

   v1.23 (adopted 2026-12-07): only explicitly selected v21 additionally applies:

   **T1 — frame-proven indirect exit.** An unconditional A1 `BX rN` with N in r0–r12, otherwise
   unknown flow, is a tail exit with no successor edge only when a forward must-analysis from
   every catalogued entry over the complete decoded CFG (fall-through, branches and every
   bounded table edge; unknown transfers have no successors) establishes on every path
   reaching it: SP equal to its entry value; r4–r11 and s16–s31 holding their entry values;
   the entry return address in lr or in rN; and rN not PC-derived. Core destinations come only
   from the explicit effect allowlist. SP may change only through SP-based LDM/STM and
   VLDM/VSTM, immediate pre-/post-indexed single SP-based loads/stores and `ADD`/`SUB sp, sp,
   #imm` without flags; any other or conditional SP change, or differing depths at a join, is
   unproven. A register regains an entry value only from a stack word still proven to hold it
   (not overwritten by any overlapping SP-based store, never below SP since) or a plain
   `MOV rd, rm`. Both readings of a VFP destination field count as written. Calls and
   removed-call sites clobber r0–r3, r12, lr and s0–s15; conditional instructions keep only
   what holds either way. A register is PC-derived, on any path, after a data-processing
   instruction whose Rn or register operand is PC or a PC-derived register, or after
   `LDR rd, [pc, #±imm]` whose literal word in the caller's own pool lies in its decoded code;
   any other write clears it, and calls and removed-call sites clear it for r0–r3, r12 and lr.
   The outgoing clobber walk still checks the BX's own register read, then ends that path as
   at a call. Conditional BX, `BX sp`/`BX pc` and every unproven candidate remain unknown and
   refuse.

   **T2 — extended switch indexes.** The effect allowlist also admits A1 non-accumulating
   `SXTB`/`SXTH`/`UXTB`/`UXTH` (condition field not `0b1111`, Rn field `0b1111`, bits 9:8
   zero, Rd/Rm not PC): one core destination, no NZCV. Under v4–v20 every reachable extension
   had unknown flow and refused its whole caller, with or without a switch; this admission
   alone is most of T2's effect (115 of the 128 measured newly resolved callers have no
   resolved table). In the guard window an extension writing the index is admitted only when
   unconditional, unrotated and same-register, and every index the writer admits (0..N−1 for
   LO, 0..N for LS) lies within the identity range of every such extension (`SXTB` ≤ 0x7F,
   `UXTB` ≤ 0xFF, `SXTH` ≤ 0x7FFF, `UXTH` ≤ 0xFFFF). Any other extension of the index is an
   index write and leaves the table unresolved; all other v4 table conditions apply unchanged.
   No current catalogue table has an index extension in its guard window.

   T1/T2 do not prove: the BX target or that it lies outside the caller (an in-function
   address reaching rN otherwise is not detected, for example: a register-offset PC load such as
   `ldr r1, [pc, r0, lsl #2]; bx r1`, a PC literal whose word is outside the supplied pool, a
   PC-derived value spilled to the stack, or moved through VFP or LDM, and reloaded, or a code
   address loaded through another base; and `BX r4`–`BX r11` holding the caller's entry value
   with lr intact is accepted); the tail exit's implicit argument reads; that callees return
   and preserve SP, r4–r11 and s16–s31 (assumed per the AAPCS at every
   call and removed-call site); paths that do not start at a catalogued entry (exception
   landing pads, jumps from other functions into shared code); the absence of saved-word
   aliasing through non-SP pointers or callees; or any historical helper identity. Reviewers
   discharge these as for ordinary calls and exits.
5. At least one call to each removed entity is inlined. No reference survives in
   any supplied allocated section, including otherwise unplaced sections. A
   pointer, tail B, dependency, interior/addended target, incompatible condition
   or invalid call context causes refusal. Only the now-unreferenced unrooted
   helper section is removed; there is no general dead-section elimination or
   credited zero-size helper.
6. Each rewrite records `removed_callee` identity, section, size and defining
   source/object with `target: null`. Match/build receipts list removed entities
   by defining unit. Prepared evidence exposes every relevant caller rewrite and
   binds the full helper definition closure. New/revised helper units, any
   identical COMDAT copy, and added/changed/removed shared-header contracts reopen
   all affected credited callers. Prepare's `dependency_reviews` names each
   caller/source and changed dependency; unchanged callers need explicit rows
   like new/revised functions. Review and finalize refuse missing rows or plain
   PASS provenance for R1 callers. Zero credit does not mean zero review.
7. Mandatory reviewer checks cover every incoming path and entry contract,
   setup dominance, outgoing successors and exits, implicit arguments at later
   calls/tail exits, predicate/flag dependencies, helper definitions and every
   declaration/shared-header use, argument types/widths/meanings, mutability and
   const contracts, memory effects, return/result semantics, and preserved
   original bugs. For preceding-call results, reviewers establish the actual
   return type and register width; BL alone does not prove r0/r1 are results.
   For every resolved switch, independently re-derive the same-index immediate
   comparison, decoded unsigned bound and exact entry count, preservation of
   index/flags, absence of alternate entries after the guard, every table slot
   and destination, the default edge and every subsequent path using only the
   original owner's catalogue code/pool ranges. Establish little-endian data
   interpretation on every incoming path to each LDR table, including changes
   before the guard or on only one predecessor, and the entry/call ABI state
   contract; index/NZCV stability alone is insufficient. Check architectural
   register-pair/list and base-writeback effects without trusting missing decoder
   writes, and explicitly refuse exception-return PC/CPSR restoration. Inspect
   incoming setup and outgoing liveness across all cases; no helper-free case,
   repeated target, loop, predication or other table may hide a bypass or read.
   Exercise public consumers for LDREXD/predicated LDREXD/MRRC, modeled pair/
   multiple loads and writeback into the index/base, and every ARM RFE addressing
   form with SP/r4 frames in the window, before the guard, on one predecessor
   and unreachable. Exercise the decoder-ID meta-test: every emitted class is
   explicitly allowlisted with validated effects or refused, including with absent
   access metadata. Retain missing/changed guard, index/flag, entry-bypass,
   endian/state, truncation, escaping-target/default and other computed-flow cases.
   Require frozen v3 refusal and selected v4 positives, all five accepted-function
   regressions under v2/v3/v4, the full suite, CLI/receipt/model-payload bindings
   and unchanged-R1 transition review. No mechanical result waives typed review.
   Argcheck must not invent an original callee edge for target: null; missing
   original-target evidence is a manual-review obligation, not an ABI-audit pass.
8. Every affected caller has a precise `[INFERENCE]` note at the use/helper
   declaration and an explicit QUALIFIED identity-provenance review row. Exact
   bytes establish the caller extent, not that the original source called this
   helper or that its identity/call graph is recovered. A matching original
   store/arithmetic instruction may have arisen without any helper call. Any
   helper selected to influence code generation still needs a defensible typed
   source-level contract and ordinary source-policy compliance; hand-emitted
   calls/instruction encodings and instruction-injection exceptions remain
   forbidden. Census hits, a clean CFG filter and an issue-free argcheck never
   waive these reviewer checks or qualifications.

## Checkpoint gates (`tools/accept.py`)

| # | Gate | Where | Fails when |
|---|---|---|---|
| G0 | Clean tree | `prepare` | any uncommitted or untracked non-ignored file; the HEAD commit is recorded |
| G1 | Denominator | `prepare` | `config/catalogue.json` is not the recorded denominator (`tools/denominator.py verify`) |
| G2 | Ledger composition | `prepare` | a candidate unit is already accepted without participating in an explicit move; a move does not name an accepted identity, its exact current `from` owner, and a different `to` owner whose complete unit lists it in candidates; repeated unit paths, duplicate function claims, duplicate/conflicting move rows, undeclared owner changes, or loss of any accepted identity. Subtract moved identities from old units and retire empty units; retired old sources must already be deleted. Existing destinations retain every previous identity except those explicitly moved elsewhere. Candidates without moves remain addition-only. |
| G3 | Interfaces | `prepare` → `accept/<cp>/interfaces.json` | any declaration/definition or struct-layout disagreement, const-contract violation or policy error across the **whole ledger**; C++ units unchecked unless `--allow-unchecked-cpp` (recorded; reviewers then check those units' interfaces by hand) |
| G4 | Two fresh builds | `prepare` | either fresh build of the complete proposed ledger fails, outputs differ, or linker/literal models differ. Recompile every new, moved and retained credited function, including old residual units, under its proposed unit's profile. Each credited function must be an ordinary catalogued function, exact size, and byte-equal to the original on its own before writing it; `code.bin` and recompressed ExeFS `.code` must equal their originals. Every credited identity must have exactly one emitted defining unit, its credited owner, including weak/COMDAT definitions and names-overlay aliases; identical copies in different units also fail. Inspect individual objects before combination/linking: removing an old credit claim never excuses a remaining old definition. Preserve the existing duplicate-global and section-placement checks for the rest of the ledger; uncredited COMDAT identities retain their existing rules. |
| G5 | Full suite | `prepare` | any module fails (`tools/test_suite.py`, sharded by module) |
| G6 | Review | `review` | the record fails the schema or lacks a destination-bound verdict row for any moved function, or a row for any other function in every new/revised unit. An accepted unit whose ledger entry changes is revised even when its source hash does not. Cover retained functions in old residual units and existing destinations. Retired units are listed in `removed_units`; moved functions are reviewed at their destinations, not twice. Keep unique finding ids, severities, methods and verdict consistency: a blocker or FAIL row requires FAIL; a QUALIFIED row or major finding forbids PASS; PASS_WITH_QUALIFICATIONS requires stated qualifications. |
| G7 | Finalize once | `finalize` | prepare is not PASS; fewer than `--min-reviews` bound passing reviews, any FAIL review, or any review bound to different prepared source/header hashes; prepared sources, headers, profiles, catalogue, proposed ledger or canonical base ledger changed; history is broken; prepared moves/removed units do not exactly describe the transition from the unchanged canonical base to the proposed ledger; or a retired source reappeared. Exempt only prepare-declared revised/retired sources and revised headers from prior accepted-file binding; bind every live proposed source/header to its prepared hash and leave all unrelated accepted files bound. Seal checkpoint-bound move records and removed units in the new history entry. |
| G8 | Ledger binding | `verify` (CI) | the history hash chain, a sealed historical ledger/prepare snapshot, or a ledger transition is invalid; any accepted identity disappears or changes owner without the same checkpoint-bound move in sealed prepare and history; removed-unit records disagree with the snapshots; canonical matches differ from the last finalized ledger; a live credited source differs from its accepted hash; an accepted header changed or disappeared; or credit exists without a finalized checkpoint. Validate historical snapshots and transitions, but compare current source hashes only for the latest ledger's live units: later reviewed revisions/moves may change or delete older source paths. |

For a checkpoint with moves, reviewers independently establish each old/new owner
and the complete destination unit/profile. Re-derive moved and retained byte
matches from both fresh whole-ledger receipts. Inspect individual emitted objects,
including weak/COMDAT symbols and names-overlay aliases, to confirm each credited
identity is defined only by its credited unit; no moved identity may remain
emitted by an old residual or unrelated unit, even with identical bytes. Confirm
retired old sources are deleted. Check linker rewrites involving moved identities,
including callers in unchanged units. Review rows cover exactly the functions in
`new_units` and `revised_units` at their proposed locations. Prepare and history
move records must agree and name this checkpoint. Historical checkpoint files
stay untouched. A pure move under the same denominator preserves the credited
identity set and byte total; only newly matched identities add credit.

The rehoming rows and move-review obligations are additional to the L1/R1 and frozen-selection
requirements above. Their new/revised-unit review locations do not exclude unchanged functions
required by `dependency_reviews` or `model_reviews`; those rows remain mandatory too.

Reviewer independence: the reviewer is never the integrator and never the author; at least one
review per checkpoint is from a model family other than the author's, where possible.

Records: `accept/<cp>/` (exclusive-create JSON; FAIL kept), `docs/progress-history.jsonl`
(hash-chained), `docs/denominator-history.jsonl` (hash-chained).

## Mandatory adoption/reviewer checklist

- Confirm the independently reviewed implementation commits and separately reviewed selector
  match the committed harness being prepared; record v1.14/v1.15 before the first relevant
  prepare. Preserve historical artifacts; record later gate revisions only through their
  adoption sequences above, never during a checkpoint.
- Inspect `selection.json`, `prepare.json`, both full receipts and finalized history: both
  explicit choices, fresh compilation, output equality, selection/receipt/prepare hashes,
  full mapping/rewrite/helper closure and source/object/profile attribution must agree.
  Two matching receipts are insufficient if they select a model other than the frozen choice.
- Review `model_uses`, `model_changes`, `model_reviews` and `dependency_reviews`, including
  unchanged-source units, helper-only units, identical COMDAT copies and shared-header changes.
  All required functions need independent rows. Summary selection is not an excuse to omit
  inspection of every mapping in both complete receipts.
- For L1, independently check all six conditions, actual ELF metadata, complete candidate
  parsing and witness coverage, bijection, every mapping and full witnessed-span equality.
  Explicitly retain unknown original pool extent, ownership, surrounding records, sharing,
  ordering algorithm and ordinary all-source linking as qualifications. No data credit.
- For R1, manually discharge items 7–8 on every affected caller. F03 is **mandatory**, not
  closed by the CFG filter, exact bytes or argcheck. Establish incoming and outgoing typed
  contracts, preceding-call result widths, all declarations and all control-flow paths.
  Require visible `[INFERENCE]` notes and QUALIFIED identity provenance. No recovered
  original helper identity/call graph is claimed.
- Preserve every bound-original equality/refusal and retention safeguard, including compiler
  `__tagsym$$used`, exported roots, KEEP selectors, data references and COMDAT propagation.
  The R3 review closes F01/F02/F08 only for its reviewed implementation; do not weaken it.
- For v18, distinguish the implementation PASS from exact-text approval. Bind the actual
  implementation and both committed gate-text hashes; close every active checkpoint,
  run Main's integrated full suite and record v1.20 on top of v1.19 before selecting v18.
  Never treat the v11–v17 drafts or the v16-era scratch draft as adopted text.
- For v20, follow the V20 adoption sequencing above: require independent cross-family approval
  of both the v20 implementation and these exact committed gate texts, run Main's integrated
  full suite, close every active checkpoint under its frozen evidence, and record v1.22 on top
  of frozen v1.20 between checkpoints before the first prepare selecting v20. Verify every
  non-allocated COMDAT duplicate satisfies the exact enumerated v1.22 predicate (zero
  `group_declaration_issues`, an issue-free `SHT_GROUP` declaration [empty per-group `issues`
  list, `flags == 1`, `len(words) >= 2`, `sh_entsize == 4`, `sh_link == .symtab`, non-empty
  signature, valid unique `SHF_GROUP` non-`SHT_GROUP` members], `sh_size % 4 == 0`,
  `sh_flags == 0`, `sh_addr == 0`, zero or power-of-two `sh_addralign`, `group_index < member`
  for all members, member `sh_addr == 0` and zero or power-of-two `sh_addralign`, no
  outside-group `sh_link`, `SHF_INFO_LINK` `sh_info`, flagged `SHT_REL` `sh_info`, or
  `SHT_RELA` `sh_info` targeting the member [unflagged `sh_flags == 0` `SHT_REL` `sh_info`
  tolerated], identical `(group_signature, section_name, sh_type, sh_flags)`, `STT_OBJECT`,
  zero value/size, identical binding/visibility, no allocated relocation targeting any
  non-allocated group member) and that retired `v19` remains unselectable.
- For v21 (v1.23, adopted 2026-12-07), reject any prepare recorded before the adoption commit
  that selected it. For every affected R1
  caller, inspect each proven `BX rN` exit: re-derive the restored SP depth, r4–r11/s16–s31 and
  return-address location on every incoming path from the original catalogue ranges; confirm
  the exit is a tail call or return of this function rather than an intra-function transfer
  (including targets reaching rN through memory, and `BX r4`–`BX r11` caller-value transfers);
  check the tail exit's implicit argument registers against the removed helper's clobbers;
  confirm no path into the caller starts outside a catalogued entry; and accept that callees
  preserve the AAPCS callee-saved state. For T2, note that most affected callers have no
  switch: there, review the extension as an ordinary data-flow instruction in the R1 walks. For
  any extension in a switch guard window (none in the current catalogue), re-derive the decoded
  bound, condition and every identity range.
- Inspect every original SHT_GROUP declaration and ownership witness, including empty,
  zero-sized and filtered/nonallocated cases. Establish each affected copy/member's own
  removal proof and complete metadata/target agreement; signatures, outer unit labels
  and an aggregate D1 cannot supply missing evidence. Preserve the no-positive-aggregate-U1
  boundary and verify every staged owner's retained D1 at its full relocated extent.
- For U1, establish the primary class/table binding from constructor-installed address
  points and real virtual consumers; inspect null-D0/retained-D1 evidence, every root and
  every allocated reference/dependency, including zero-sized/unplaced sources. Treat
  historical spelling, original linker options and global D0 nonexistence as unproved.
- For every new prepare, inspect positive full-receipt identity, whole-image and BLZ
  equality, complete unit/compiler/source/object/header provenance and exact action/witness
  dispatch in both fresh builds. Missing mode, bounded results, covered-span receipts or
  summaries cannot become full evidence by omission or relabelling. Retain historical
  era-specific optional fields without weakening modern evidence or rewriting records.
- Existing G3–G7, natural source/interface review, original bugs, and complete function extent
  equality remain mandatory. A model selector, private MATCH, suite pass or gate draft grants
  no credit by itself. No real armlink execution or standalone original link is claimed.

### Proven full-section function-entry aliases and independent bindings (v6 only)

1. Only explicit `--linker-model armlink5-inline-branchnop-v6` enables sibling-binding
   inheritance or the zero-size R1 entry representation. When relying on either extension,
   the actual allocated candidate ELF section must be executable, non-NOBITS and completely
   represented by candidate bytes. Every non-internal function symbol has the identical raw
   entry value, exactly zero for ARM or one for Thumb; each size is zero or the complete
   section size; at least one sibling records that complete size. ABI spelling alone is not
   proof. Interior entries, mixed ISA values, absent/partial full-size witnesses, data and
   untyped symbols cannot borrow identity or extent. Objects, symbols and candidate bytes
   are never patched or normalized.

   Independently supplied explicit bindings do not use that extension. If each function
   name has its own binding, ordinary frozen placement still checks catalogued section base,
   same-offset/same-placement consistency, global-definition binding, relocations, alignment,
   overlap and the entire section/catalogue extent. A D1 size excluding a trailing pool and
   a zero-size D2 may follow this legacy path when both are independently bound; no binding
   or extent is borrowed, no pool is discarded and R1 removal is not enabled by this case.
   An absent binding still requires the full-section proof; conflicting bindings or offsets
   still refuse. Every trailing pool byte remains part of equality. A short complete section
   is EXTENT, never MATCH or credit.

2. Either proven function-entry alias may supply the original binding for its own section.
   Every supplied function binding must agree and name a catalogued function start. This
   inference is strictly section-local; no binding is guessed for another COMDAT copy. Before
   selecting R1 removal, resolve every supplied copy's original bindings, including aliases
   and other named symbols. A same-COMDAT member mixing an original-bound copy and an R1-
   removable copy refuses even if identical. Unsupported/ineligible counterparts prevent
   partial removal. Every removed copy independently satisfies R1 and has identical complete
   bytes and ARM mapping. Contradictory copies cannot evade consistency checks by retention.

3. A bound identity never receives an R1 rewrite with `target: null`, directly or through
   another copy. Retained bound definitions keep all v2 original-body, size, eligibility and
   equality refusals. A wrong-sized original remains a refusal when deciding inlining even
   if only the caller is claimed or a root retains the helper. No address is invented for
   an unbound helper. Strict complete-section/catalogue comparison remains mandatory.

4. R3 retention is unchanged: roots through either alias, any same-COMDAT group copy/member,
   `__tagsym$$used`, exported/entry/KEEP/first/last selectors and uninterpreted metadata prevent
   removal. Unmatched explicit selectors fail closed. Retention keeps the section but never
   waives bound equality or proves a call stays BL.

5. V6 inherits the corrected v4 bounded-switch CFG/state proof without weakening it. Every
   guard-window instruction belongs to an explicitly modeled effect class; architectural
   core/NZCV changes are accounted for even if decoder write lists omit them. Empty access
   lists do not prove preservation. Before table recovery, every decoded owner instruction
   passes the approved explicit class/encoding effect model, including core/NZCV and state
   effects. This does not promise all owner NZCV values remain unchanged. Unsupported classes
   or subencodings refuse. Every RFE form is unknown control/state restoration, not ordinary
   fall-through or a recognized return; its presence vetoes owner-state proof even before the
   guard, on one predecessor or in an unreachable suffix. All incoming-path setup/entry/result
   contracts, outgoing-successor/liveness checks and unknown-control-flow refusals remain.
   Every allocated-section reference is censused, including otherwise unplaced sections:
   pointers, tail calls, dependencies, interior/addended targets and PREL31/unwind references
   are not discarded. Only unreferenced unrooted helpers with actual eligible inlined calls
   may be removed; no general dead-section elimination or exidx removal is authorized.

6. G4 unique emitted ownership remains mandatory before credit: each stable credited identity
   has exactly one emitted defining unit, its ledger owner, including bound zero-size aliases
   and weak/COMDAT copies. Identical duplicate credited definitions fail. A hidden unbound
   counterpart cannot bypass this through R1 because mixed bound/removable members fail before
   linking returns. Uncredited helpers earn no credit.

7. Match selects a bound proven alias under v6 and compares the whole emitted section against
   the whole catalogue function; independently bound legacy names retain the same complete-
   extent comparison. Receipts expose every removed copy/source/object and actual rewrite,
   with null targets only for genuinely unbound removed identities. Helper-only units remain
   in the ledger/hash closure. Existing helper/COMDAT/header dependency and model-transition
   reviews remain required, including unchanged credited callers and added/changed/removed
   headers.

8. Frozen R1 conditions 7–8 remain mandatory: manually establish every typed caller/helper
   contract and control-flow path; retain a precise visible `[INFERENCE]` source note and
   explicit QUALIFIED identity-provenance review row for each affected caller. No recovered
   helper identity, historical source call graph, genuine armlink execution or independent
   source-policy waiver is claimed.

The approved v4 qualifications remain mandatory. Explicit effects cover guard and owner-state
classification, not a complete architectural/interprocedural model of inherited helper shape,
input provenance or outgoing-liveness decoder metadata. Little-endian catalogue entries and
conforming call returns are manual ABI obligations; ordinary FP exceptions and arbitrary
external behavior are not newly proved. Conservative unsupported subencodings, including the
one-register scalar-LDR POP alias, remain refusals. Entry aliases do not authorize an instruction-
alias workaround, exidx removal or a broader v4 allowlist.

Except for distinct v6 authorization, full-section entry-alias representation and preservation
of independently bound legacy placements above, retain all approved v4 and frozen R1, selector,
L1, rehoming, source-policy, interface, ownership, extent and denominator obligations. Review
both fresh receipts and every helper-copy dependency in full; summary metadata is insufficient.
The old v5 accepted-text artifact remains historical and is not silently relabeled as v6 approval.

Stage B explicitly extends the adopted R1 introduction and otherwise v4-only authorization
to v6. The full-section zero-size entry representation is a v6-only exception to the
recorded-symbol-size requirement in R1 condition 3; every other R1 shape, root, binding,
reference and qualification requirement remains. Independently bound legacy placement
is not that exception: it neither borrows identity nor makes a helper removable.
No v5 normative text is adopted or mechanically renamed into v6 approval.

### Complete own-unwind closure (v8 only)

1. Only explicit v8 selection enables this exception. Select the code helper under every
   unchanged corrected-v6 R1 requirement first. The complete source-defined 4/8-byte ARM
   helper and every supplied identical removable COMDAT copy must remain original-unbound,
   unrooted and independently eligible. At least one actual admissible inlined call per
   entity is required, including the existing identical-used-copy rule. A metadata entry
   or apparently unused group cannot authorize general dead-code/data elimination. Bound
   aliases, mixed original-bound/removable copies, unsupported counterparts, contradictory
   copies and all existing call-ABI/CFG/reference failures remain refusals.
2. Each eliminated text section owns at most one eliminated index. It is complete readonly,
   allocated, non-executable, non-NOBITS `.ARM.exidx*`, type SHT_ARM_EXIDX, SHF_LINK_ORDER,
   with sh_link to that exact defining text section in that object. Combining objects remaps
   the linked index within object ownership. Size is exactly eight, alignment at least four,
   entry size zero/eight. Exactly one offset-zero R_ARM_PREL31 targets the helper's section/
   function entry, zero effective addend and bit 31 clear. Shared/combined/duplicate indexes,
   keys for kept code, interior keys and missing/unsupported metadata are refused; no entry
   is split out of a section or assigned an invented original address.
3. The second index word is CANTUNWIND (1), one-word compact personality 0 directly in exidx,
   or exactly one offset-four R_ARM_PREL31 to the start of one exclusive `.ARM.extab*`.
   Extab is complete readonly, allocated, non-executable, non-NOBITS SHT_PROGBITS, aligned
   at least four, without link-order/fixed-entry metadata. Only compact personalities 0/1/2
   followed by an **empty descriptor list** are modeled. The header/unwind prefix occupies
   four bytes for personality 0 and `4 * (1 + N)` bytes for personalities 1/2, where N is the
   encoded extra-unwind-word count. Exactly one additional zero word must follow that prefix.
   Validate its value independently of N and require the complete section size to be eight
   bytes for personality 0 or `4 * (2 + N)` for personalities 1/2. Missing/partial/nonzero
   terminators, missing/excess unwind words, nonempty scope descriptors, generic formats,
   trailing/combined entries and interior targets refuse removal. The direct one-word
   personality-0 representation inside exidx is distinct and remains unchanged.
4. Only the structural PREL31 references above and offset-zero R_ARM_NONE dependency markers
   to the matching undefined `__aeabi_unwind_cpp_pr0/1/2` are modeled in eliminated metadata.
   CANTUNWIND has no extra dependency. An extab-pointing index has exactly its two structural
   references, with personality dependence in extab. Every other relocation or dependency,
   misplaced/unknown NONE marker, descriptor relocation and V4BX in metadata is refused, not
   ignored on the assumption that it will disappear. Ordinary code's existing nonreferencing
   V4BX treatment is unchanged.
5. Both companions have no root, explicit retention, original binding or independent named/
   exported entity, and their COMDAT identity agrees with the described code. Only local
   zero-size offset-zero section/data-mapping symbols are allowed. Exidx has no incoming
   allocated reference; extab's sole incoming reference is its own index's offset-four
   PREL31. Census every supplied allocated section, including otherwise unplaced sections,
   and all link-order dependencies. Sharing, other incoming references and required original
   placement prevent elimination. Every other helper reference still passes unchanged R1;
   pointers, tail calls, dependencies, interior/addended targets and inadmissible calls cannot
   disappear through this exception.
6. **Complete allocated group/copy closure is mandatory before exempting any metadata
   reference.** Equal signatures alone are insufficient. For each affected COMDAT signature,
   inspect every supplied group's/copy's actual allocated membership and all same-signature
   allocated sections. Every member must already be selected v6-eligible R1 code or a fully
   validated own-exidx/extab companion. Any surviving catalogued caller/function, independently
   bound entity, ordinary placed or unplaced data/BSS, unsupported code or unrepresented
   allocated member prevents whole-group elimination. Preserve allocated membership witnesses
   even for zero-size sections omitted from frozen placement, and preserve/remap them through
   object combination. A missing/contradictory witness or member cannot be ignored. Non-COMDAT
   or unknown group semantics are unsupported by the exception and fail closed. No arbitrary
   unused member is swept into the removal set. Every selected code entity must still pass
   the unchanged actual-inlined-call requirement; closing a group does not waive it.
7. Never select an entry for a surviving function. Such a function's separate unwind index
   remains under the inherited hybrid-link qualification, not a new reconstruction claim.
   A companion binding or incoming reference requiring it in the original output refuses
   elimination. An unbound removed helper has no original address to encode as an original
   key. Do not invent one or alter original unwind bytes. The flat image has no section
   headers/authenticated original exidx bounds; absence of an identified original table stays
   explicitly [INFERENCE], not a stripping premise. V8 is not general exception-table
   placement/merging/stripping or proof of the original exception regime.
8. Each removed helper and per-call target-null rewrite records every eliminated companion's
   name/index, kind, full size and defining-object ownership in `unwind_sections`. Complete
   defining source/object/profile hashes remain bound in both full receipts and the ledger,
   including helper-only units. No helper or metadata earns catalogue/data credit; no payload
   or original disassembly is recorded. Existing selection/full-receipt/history closure and
   all helper/COMDAT/header dependency/model-transition reviews remain mandatory.
9. Exact full-function bytes/extents, every incoming/outgoing ABI/control-flow path, typed
   helper/caller contracts, little-endian/conforming-call obligations, visible [INFERENCE]
   source notes and explicit QUALIFIED identity-provenance review rows remain mandatory.
   Neither group closure, metadata framing nor an exact MATCH proves the helper's original
   existence, identity or historical call graph. No source-policy waiver or complete native
   armlink/all-source unwind/exception proof is claimed.

#### G4/G6 reviewer additions (v8)

G4's exactness, frozen selection and full-receipt obligations also require the complete v8
rule above in each fresh build. Every eliminated companion must appear in each full receipt.
Byte-identical output cannot waive a live group member, truncated entry, unsupported metadata
or required original placement.

Under G6 inspect actual ELF group membership/flags for all affected copies, including zero-size
allocated witnesses and object-local remapping; do not infer group discard from signatures or
helper-call removal alone. Independently establish every member's removal proof. Inspect
actual type/flags/sh_link, effective PREL31 targets, whole-section extent, encoded unwind-word
count and separate final zero descriptor terminator. Check all incoming references, ownership,
roots and original bindings. Establish that no kept function/group member or required original
entry is erased. Preserve every inherited typed-contract/ABI/QUALIFIED provenance obligation.

### Witnessed unreferenced deleting destructor and own-unwind closure (v18 and v20)

U1 is permitted only for a new checkpoint explicitly selecting
`armlink5-inline-branchnop-v18` (after the v1.20 adoption sequence) or
`armlink5-inline-branchnop-v20` (after v1.22's independent cross-family approval and adoption
sequence). All conditions below are mandatory; unsupported, missing or contradictory evidence
refuses. Both v18 and v20 include the adopted corrected-v8 baseline (and v20 adds only v1.22's
fail-closed non-allocated COMDAT member signature deduplication rule above), and no earlier
model or retired draft (`v9`–`v17`, `v19`) gains U1 authorization from this text. No removed
D0, companion or other external data earns catalogue credit.

1. **Direct original input.** Each positive U1 authorization consumes exactly one
   compile-attested direct, non-nested object. Preserve the actual reader origin of
   every section, symbol and original reference used by the proof. D0, retained D1
   and companions must belong to that same original object. Combined/nested objects,
   including a one-element wrapper, archive members, bundles and ambiguous inputs
   cannot lend witnesses or authorize U1. A common path, ledger owner or outer label
   is not original identity. Direct matcher/grid U1 comparisons refuse extra objects.
2. **Complete D0 section.** The full allocated section is readonly executable
   SHT_PROGBITS, non-NOBITS and not classified as a string-merge section
   (both SHF_MERGE and SHF_STRINGS set), without link-order or fixed-entry metadata,
   with power-of-two alignment at least four and complete candidate bytes. It defines
   exactly one STT_FUNC: a global/weak, nonzero-sized ARM Itanium-ABI `D0Ev` deleting
   destructor at offset zero under ARMCC's `i.<symbol>` split-section name. Its size
   is bounded by the complete section, which may include trailing owned bytes/pools.
   Accept only length-checked ordinary simple/nested identifier encodings, not
   templates, substitutions, thunks or inferred names. D1/D2/C1/C2 are not U1 owners.
   Other symbols are only permitted local section symbols and exactly represented
   local zero-size STT_NOTYPE ARM/Thumb/data markers. Mapping ranges are ordered,
   nonempty and bounded, with four-byte ARM and two-byte Thumb code/entry/extent
   alignment and the correct entry ISA. Malformed markers, aliases or independent
   symbols refuse.
3. **No original identity or root.** No section symbol may have a canonical,
   proposed-overlay or explicit per-link original binding or catalogued name/entry.
   An originally bound D0 retains ordinary placement/comparison; it is not U1.
   Entry/KEEP/export/used roots, uninterpreted retention metadata and retained
   group/copy members prevent removal. Retention never waives existing bound-body,
   extent, alias, reference or original-equality refusals.
4. **Same-object retained D1 and primary table.** The same encoded class emits a
   separate retained D1 in that direct original object, with agreeing section and
   symbol origins, explicitly bound to an ordinary catalogue function start.
   Address bindings of emitted D1/D2 functions in positive-sized allocated
   sections agree with that D1 start. The emitted retained D1 ISA agrees with
   the catalogue and primary-table entry. D2 aliases retain the inherited v6
   alias/independently-bound placement rules; U1 adds no separate emitted-D2
   ISA check. The primary `_ZTV` witness is explicitly bound,
   four-byte aligned and readable, outside catalogued function extents and BSS,
   without conflicting resolver evidence. Its header has zero offset-to-top,
   null RTTI or explicitly agreeing `_ZTI`, the retained D1 at offset +8 including
   ISA, and a null D0 slot at +12. No foreign/nested D1, arbitrary table search,
   secondary-table inference or missing/contradictory binding is supported.
   Retained D1 still passes ordinary complete-section/catalogue equality; an extent
   difference or mismatch is not MATCH or credit.
5. **Complete namespace and copy identity.** Inventory supplied definitions before
   classification, regardless of size/allocation/binding/type/storage, and resolve
   original references without mutating input identities. Locals remain scoped;
   only legal global/weak externs bind by name. Allocated-source relocations require
   supported reference/resolved-symbol kinds and compatible named bindings. Namespace
   resolution rejects named undefined locals except the inherited ordinary-code V4BX
   marker; unnamed NONE markers retain their namespace exception. COMMON storage,
   invalid allocated-definition extents and incomplete table/index evidence refuse.
   Contradictory/unproved duplicate globals refuse; identical full ABS identities
   and supported COMDATs retain their existing proof obligations (and under explicit
   v20 selection after v1.22 adoption, identical unreferenced zero-size `STT_OBJECT`
   symbols in matching non-allocated `GRP_COMDAT` members with zero
   `group_declaration_issues` follow the narrow v1.22 rule above).
   D0 copies and every affected allocated group copy agree in complete bytes,
   mappings, defined-symbol/visibility metadata, unreduced section/group header
   semantics and actual relocation-target identity. Equal local spellings or bytes
   do not prove equal definitions. Normalize only already-proved structural
   own-companion targets; unrepresented or contradictory targets/members refuse.
6. **Every group declaration before U1.** Preserve every original SHT_GROUP
   declaration, original count, signature/table provenance and complete raw member
   indices, including empty declarations, zero-sized allocated members and members
   filtered from placement or allocation. Group flags must have supported COMDAT
   semantics; canonical symbol-table/signature and entry-size evidence must agree.
   Missing flag/member words, partial words, duplicate/invalid membership, orphan
   SHF_GROUP flags, unavailable censuses and incomplete/contradictory metadata refuse.
   Combination/nesting preserves original counts, identities and issues; absence
   cannot silently become an empty safe census.

   Before any local U1 decision, the builder validates every original unit's census.
   Every affected allocated member across all supplied copies must already have its
   own U1, separately proved R1, or validated own-companion removal proof. Kept code,
   bound entities, data/BSS, unproved zero-sized or unrepresented members prevent
   whole-group elimination. In builder composition, every affected declaration must
   additionally represent at least one allocated member, all in that unit's own
   removal plan. The direct-unit stage has only its own U1 and companion proofs:
   it cannot borrow a later aggregate R1 proof or sweep in an arbitrary member.
   Equal signatures alone never prove complete copy closure.
7. **Exclusive own unwind only.** A U1 D0 may remove at most one exclusive own index
   under the v8 format/ownership conditions 2–5 and 7 above, replacing only the R1
   owner/call prerequisite with this U1 proof. It is readonly allocated
   SHT_ARM_EXIDX `.ARM.exidx*`, exactly eight bytes, with SHF_LINK_ORDER/sh_link to
   that exact D0 section and one zero-effective-addend entry-key PREL31. The second
   word is CANTUNWIND, direct compact personality 0, or the structural PREL31 to the
   start of one exclusive readonly frame-only compact `.ARM.extab*`. Out-of-line
   personalities 0/1/2 require their full encoded prefix and one separate final
   zero descriptor-list terminator. Shared/combined/truncated/kept-function metadata,
   roots, original bindings, independent entities, unsupported relocations,
   descriptors and required original placement refuse.

   Only the exact own-index LINK_ORDER/key PREL31 and optional own-extab structural
   PREL31 edges are exempt. A personality NONE dependency must remain a matching
   undefined global/weak NOTYPE/FUNC marker with zero value/size and default
   visibility after the complete supplied-definition census. Any same-name supplied
   definition, including local, ABS, COMMON, zero-sized or nonallocated storage,
   denies that external-marker exception. CANTUNWIND has no extra dependency;
   an extab-pointing index has exactly the two structural references. Other
   relocation/LINK_ORDER/INFO_LINK edges refuse, even to the same owner or another
   removal candidate; nonzero INFO_LINK is not structural. Metadata V4BX is not
   ignored. No original unwind key/address or table bounds are invented.
8. **All-reference census, not dead-cycle inference.** Census all positive- and
   zero-sized allocated code/data/tables, retained/dependency sources, aliases,
   foreign unwind, unresolved D0 names, relocations and link/info dependencies,
   placed or unplaced. Before a companion exemption, establish complete independent
   group/owner/format proof. Exidx has no other incoming allocated reference;
   extab's sole incoming reference is its own index's structural PREL31.
   Every remaining D0/companion reference refuses, including self/peer cycles and
   foreign supplied references; apparent mutual deadness is not proof.
   Ordinary nonreferencing V4BX is allowed only in executable, non-link-ordered
   PROGBITS code. Direct-link early census precedes placement and its final census
   follows actual R1 removal proofs; the builder retains the separate original-input
   censuses/vetoes in condition 9. Provisional candidates never authorize credit.
9. **Per-unit build, negative composition only.** Compile all ledger units fresh
   and inspect original objects for unique emitted credited ownership before
   pruning. After the all-original group census, authorize each U1 plan only on
   that unit's own direct object. Prepared views remove only its proved U1 owners
   and companions while preserving definitions/reference provenance. Separate
   original-input composition checks veto foreign references, supplied personality
   definitions, incomplete affected groups and contradictory copies; they cannot
   add a removal or loan a witness. The remaining aggregate performs ordinary
   placement/relocation/R1 and never authorizes U1; escaped unprocessed U1 candidates
   refuse. Compare every staged retained D1 against its full catalogue extent
   after aggregate relocation, even in a zero-credit owning unit.
10. **Explicit actions and complete input closure.** Record
    `rule: unused_deleting_destructor`, `target: null`, D0 symbols, full section
    name/index/size, original object, ledger unit, input kind and table/D1 witness.
    Each eliminated own companion appears in `unwind_sections` with its original
    name/index/kind/full size/ownership. Unit `linker_section_rewrites` and
    `removed_special_members` remain distinct from per-function branch rewrites.
    Source/object/compiler/profile, fresh dependency/header, original image/layout,
    catalogue, canonical/proposed names/config/model and every decision/reporting
    harness input are hash-bound. Match/grid/build/prepare carry all U1 actions or
    refuse; collection without a per-comparison action receipt refuses U1.
    No original/candidate payload buffers or disassembly dumps are serialized.
    U1 section actions contain no instruction encodings; inherited per-function
    branch rewrite records retain their modeled replacement `word` metadata.
    Every surviving comparison, exact extent, overlap and unique
    credited emitted-owner obligation remains mandatory.
11. **Positive full receipts, never bounded substitution.** Every new prepare
    requires two fresh PASS full build receipts with `schema_version: 2`,
    `record_kind: build-receipt`, `mode: full`, matching input/output complete
    image and BLZ hashes and positive credited/whole-image/BLZ equality checks.
    Coherent units, credited function counts, compiler/source/object/profile/flags,
    config/harness hashes and selected model evidence are present, not inferred
    from absent fields. V18 and V20 additionally require
    `u1_stage: per-unit-direct-before-aggregation`, an explicit per-unit authorization
    count and action/member/witness lists, including empty lists/count zero.
    Actions correspond exactly to members; each removed D0 has the full expected
    positive D1 extent and a matching candidate/original hash witness. Dependency
    manifests and headers remain bound. Missing fields, altered witness sizes,
    covered-span evidence, bounded results and summaries cannot pass by omission
    or relabelling. Bounded mode emits only covered metadata, no hybrid image/BLZ
    output or recompression, and never authorizes a checkpoint.
12. **Frozen selection, review and historical binding.** Freeze the selected U1 model
    (`v18`, or `v20` after v1.22 adoption) and the independent literal choice before
    either fresh build; both receipts agree with that selection. Prepare binds the
    complete receipts/actions, selection, source/header/config/ledger hashes and modern
    evidence version. Review, finalize and history re-open the complete hash-bound
    receipts; summaries cannot replace them. Expose every U1 owner through
    `model_uses`, including zero-credit units. Model transitions reopen affected R1
    callers, all current L1 owner functions and credited U1-owner functions;
    helper/COMDAT/header revisions retain existing dependency review. Historical records
    and selections are never rewritten. Explicitly allowed historical schema-1
    default-v2 receipts predating producer `linker_model` reporting may omit rewrite
    dictionaries; later historical and all modern receipts still require them.
    Historical full image/BLZ evidence stays mandatory and this era rule never weakens
    new prepare.

U1's null-D0/retained-D1 witness is consistent with virtual-function elimination followed
by unused-section removal, not proof of original linker options, historical class spelling,
global D0 nonexistence, native armlink execution or an authenticated original unwind regime.
Those remain explicit [INFERENCE]/manual-policy boundaries. No similar-byte search,
general dead-code/data elimination, source-policy waiver or invented original identity
is authorized. All inherited R1 typed-contract/CFG/ABI/QUALIFIED provenance requirements,
L1 qualifications and G0–G8 ownership/extent/review obligations remain unchanged.

#### G4/G6 reviewer additions (v18 and v20)

G4 requires the direct-unit stage, original-input composition vetoes, every retained D1's
full relocated comparison and the complete positive full-receipt identity above in both
fresh builds. Inspect every action/companion and zero-credit owner in both complete
receipts; output equality, a summary or a bounded PASS cannot waive any condition.

Under G6 inspect the original ELF declarations, membership/flag/table evidence, all
original identities, complete copy contents/targets, roots and placed/unplaced references.
Independently establish each U1/companion proof and each retained D1 comparison. Validate
the primary class/table binding against constructor-installed address points and actual
virtual-call consumers, not mangling/null cells alone. Preserve every existing manual
source/typed-contract/ABI obligation; affected R1 callers still require their precise
visible [INFERENCE] notes and explicit QUALIFIED provenance rows. This text grants no
credit and does not itself activate v18 or v20.

### R1-F1 — per-flag NZCV data flow after a removed call (v22 only)

In the original-code CFG's successor walk (models `v3`..`v21`) the condition flags are one unit:
an unconditional instruction defines **all** of NZCV if and only if the decoder lists CPSR among
its writes, and every conditional instruction or CPSR read needs all four defined. Capstone 5.0.7
lists CPSR among the writes of only `ADC/SBC/RSC` (with or without S), `CMP`, `CMN`, `TST`, `TEQ`
and `VMRS APSR_nzcv` (FMSTAT), and among the reads of only `ADC/SBC/RSC` (with or without S):
`SUBS/ADDS/RSBS`, the flag-setting logical, move and shift instructions and the multiplies write
flags with no CPSR entry, and an RRX operand or offset reads the carry with none. v22
(`arithmetic_nzcv`) decides from the 32-bit A32 encoding, never from the decoder's lists, and
tracks N, Z, C and V **separately**:

- *Needed* before an instruction executes: the flags its condition tests (EQ/NE: Z; HS/LO: C;
  MI/PL: N; VS/VC: V; HI/LS: C, Z; GE/LT: N, V; GT/LE: Z, N, V), the carry of ADC/SBC/RSC, and the
  carry an RRX operand rotates in (a data-processing operand or a single load/store register offset).
- *Defined*, only by an unconditional instruction and only on the path that executed it, with the
  S bit set: ADD/ADC/SUB/SBC/RSB/RSC/CMP/CMN define N, Z, C and V; AND/EOR/TST/TEQ/ORR/MOV/BIC/MVN
  and the shift aliases define N and Z, and C only when the shifter produces a carry-out (a rotated
  immediate, or any shift or rotate by an immediate other than LSL #0; LSR/ASR #32 and RRX
  included), never V; multiplies define N and Z (C and V are unchanged on ARMv5 and later);
  `VMRS APSR_nzcv` defines all four. A predicated instruction defines nothing and every other
  instruction defines no flag. A flow containing an instruction outside the modeled class set is
  still refused first as `unresolved_control_flow`.
- Each path carries the set of flags already defined. A needed flag outside it refuses
  (`reads_flags`); a definition on one incoming path does not discharge another. A path ends at a
  call (a `BL`/`BLX`, or another candidate site of the same caller whatever its instruction), an
  **unconditional** return, a frame-proven tail exit, or once every caller-saved register **and** all
  four flags are defined. A *conditional* return is an ordinary conditional instruction: it needs
  the flags its condition tests, and its not-taken successor continues with the path's registers
  and flags (v1.25 corrects the v1.24 text, which said "a return"; the v22 code always ended only
  unconditional returns, and nothing changes). One exception: a *conditional* call reached before
  all four flags are defined does not end the flags. On the path where it is not taken it changes
  no flag, so every flag this path has not defined still holds what the removed call left; the walk
  continues past it with the flags this path defined, and a later read of any other flag refuses.
  Registers are not followed past any call, conditional or not, exactly as in every older model.
- *Assumption, inherited from v21.* `VMRS APSR_nzcv` counts as defining all four flags whatever
  FPSCR holds (v21 credits it through the decoder's CPSR write). AAPCS32 does not preserve the
  FPSCR condition flags across a public interface, so such a `VMRS` with no `VCMP`/`VCMPE` after
  the removed call could copy flags that call left. The rule does not track FPSCR. The census
  below finds 109 accepted contexts that take a flag from a `VMRS`, every one of them after an
  unconditional `VCMP`/`VCMPE` on the same path; G6 inspects any accepted path whose flags a
  `VMRS` supplies.

Exact change relative to v21 (argument and register proof, helper identity and shape, replacement
instruction, CFG recovery and byte comparison are untouched; `strict-v1`..`v21` keep the
whole-register rule bit for bit):

1. *Accepts more.* `SUBS/ADDS/RSBS` and the flag-setting logical, `MOV/MVN`, shift and multiply
   instructions now define the flags they write (v21 credited none of them). A conditional
   instruction needs only the flags its condition tests, and `ADC/SBC/RSC` (with or without S)
   only C, instead of all four.
2. *Accepts less.* Two kinds of read that v21 passed although the flag read still held what the
   removed call left are now refused:
   - `TST`/`TEQ` define N and Z, and C only with a shifter carry-out: no longer V, no longer an
     arbitrary C. A path whose only definition is such a compare, followed (directly, or past a
     conditional call that is not taken) by an instruction that needs V (GE/LT/GT/LE/VS/VC) or
     the undefined C (HS/LO/HI/LS, `ADC/SBC/RSC`, an RRX operand or offset), is refused.
   - Carry readers the decoder lists no CPSR read for: a data-processing instruction whose
     shifter operand is RRX (the `RRX` alias itself, `ADD rd, rn, rm, RRX`, `CMP rn, rm, RRX`
     and the rest of the class) and an `LDR/STR/LDRB/STRB` register offset shifted by RRX, in
     every addressing mode. v21 needed no flag for them; v22 needs C defined first.
3. Nothing else differs. `CMP`, `CMN`, `ADCS/SBCS/RSCS` and FMSTAT still define all four (a
   `CMP`/`CMN` with an RRX operand now needs C first, item 2). `ADC/SBC/RSC` without S define
   none in v22; v21's decoder-listed write had no effect, because v21 already needed all four
   before them. The not-taken fall-through of a conditional call adds no separate difference: a
   v21 path reaches a conditional call only with all four flags defined in v21's sense, and v22
   continues past it only when its own set lacks a flag that item 2 says v21 credited.

Catalogue census of the delta (`docs/LINKER.md` has the method and samples): over every `BL`/`BLX`
site of the 4,536 catalogued ARM functions with four argument sets and the v21 policies (83,036
contexts), 2,009 contexts that v21 refuses as `reads_flags` become `consistent`, 67 become
`reads_arguments`, 1 stays `reads_flags`, and **no** context that v21 accepts is refused: no
catalogued path has a `TST`/`TEQ`-only definition before a V or undefined-C read, or an RRX carry
read. Item 2 is therefore a rule change with no catalogued instance; a v21-to-v22 selection still
re-runs R1 for every affected owner. The not-taken fall-through changes none of the 83,036
contexts (r2 and r3 agree on all of them). Credited with no flag, `VMRS APSR_nzcv` would turn
109 accepted contexts into refusals; credited only on a path with an unconditional
`VCMP`/`VCMPE` after the removed call, it changes none.

Inspect the actual read/definition order under G6. The typed two-getter `func_001b5214`
(352 bytes) is the motivating owner, not a special case.

### T3 — absent virtual destructor in a primary table (v22 only; proposed v1.24)

**Authorization.** First try ordinary placement with no T3 (including R1-F1). Otherwise,
on one fresh compiler object (not a combined object, archive or explicit placement override),
admit one primary table
and **one** otherwise-live `R_ARM_ABS32` destructor relocation in a retail null cell. Remove the
relocation, leaving its existing zero word; omit its *entire* sole-function section. Never patch
the surviving instructions, invent a definition, choose an address from the null, or copy image
bytes into the candidate. The following conditions are conjunctive:

1. Complete v20 symbol, group and section provenance; independently bound `_ZTV` in read-only
   image storage; table symbol owns the whole aligned, read-only COMDAT. Its `.arm_vfe_header`
   and same-group `.arm_vfe_vtableinfo` identify that exact table and its size in words. Only
   the observed 56-byte single-base producer form with table, derived/base/derived identities is
   decoded; unknown encodings are refused. Offset to top is zero, every remaining word has
   one zero-addend `ABS32`, no holes, secondary tables
   or interior targets. Exactly one same-class adjacent D1/D0 pair has exactly one surviving
   entry. Every other virtual pointer must match a separate bound callable; no second null
   virtual slot. Number slots from the address point at table+8, not the ELF symbol.
2. Independent binding, ISA and full catalogue extent of the surviving destructor agree. Its
   original ARM entry prefix loads a candidate-relocated literal for this table+8 and stores it
   at offset zero of the still-unmodified `this` register, r0 itself (a store through any other
   base, the stack or a copy of `this` does not count); no branch, conditional instruction
   or intervening register clobber can supply the evidence. Recompare its complete section,
   including literals, **and** the complete transformed table with retail.
3. The removed member is an unbound whole A32 function section with verified mapping (no name of
   any erased section, its section and mapping symbols included, may be bound), no other
   entry/alias except an exact D2 alias of D1, no roots and no other allocated use (including
   headers, dependency-only sections, interior references, address-taking, and dead-to-dead
   edges not explicitly allowed below), and no retained virtual call of its slot. The
   `.arm_vfe_vcallinfo` record of every function that stays (a zero 16-byte header whose last
   word counts the entries; per called type a zero type pointer, a word count n, n bitmap words
   and two zero words; bit k is virtual slot k from the address point) is decoded, and so is the
   object's `.arm_vfe_global_vcallinfo` record, the slots its virtual member-function-pointer
   constants (`&C::f`) name (a zero 12-byte header whose last word counts the same entries, and
   no owning function, so it always stays). A record naming this class or an ancestor on its
   single-base `_ZTI` chain with the erased slot's bit set refuses, as does one naming any type
   with that bit set while the object does not describe the whole chain; an unrecognized record
   shape refuses T3. A function's record of the removed function goes with it. Only a function's
   record may name an erased `_ZTI` (condition 4); a member-pointer record naming one refuses.
   Reject any possible aligned placement in **the entire executable mapping, including its page
   padding**, not merely known starts, callers or symbolized functions. Compare only
   invariant words: a word is a wildcard when its instruction reads PC, is a branch or call, or
   carries any relocation. The one exception is a zero-addend unconditional `B` relocation
   **to the retained witness destructor** (a bound ARM entry): it is matched as either the
   ordinary `B` to that entry or, when that entry is the next word, the branch-to-next NOP
   (`MOV r0, r0`, rule B1, which every `armlink5-inline-branchnop` model applies; it is not a
   v21 addition). Every other relocated word is a wildcard that matches any value. If any
   placement survives, refuse. This proves no surviving instance of *this compiled body under
   the model*, not the historical identity or absence of an arbitrarily different compilation.
   Lack of direct xrefs alone is never sufficient.
4. A null RTTI header is a **separate proof**, never evidence that RTTI is normally zero: require
   the exact class `_ZTI`, exclusive whole COMDAT descriptors of class/single-public-base ABI shape,
   exact ABI vptr/addend, corresponding `_ZTS` and acyclic fully supplied base chain. Every
   exact encoded NUL-terminated type name must be absent from the whole image. No independent
   binding, retained use or foreign owner; reject shared, external-base, VMI, malformed,
   cyclic, partially live or unrecognized closures. A nonnull header must match its own binding.
   Only a v18-validated own-unwind companion, closed RTTI edges, the proved slot/header, and
   structural nonallocated compiler/debug evidence may reference an erased entity. No other
   allocated use, root, incomplete affected COMDAT or unexplained nonallocated reference.
5. **Composition is veto-only.** Authorize on the fresh original owning object and preserve its
   section identities. Before coalescing, inspect every other original input; reject overlapping
   affected COMDAT declarations, foreign references/definitions of the erased entities or
   either witness, a foreign definition expected to stay external by the proof, and any foreign
   `.arm_vfe_vcallinfo` or `.arm_vfe_global_vcallinfo` record (read even from an input with no
   table) that may call the erased slot under condition 3's rule, has an unrecognized shape, or
   sits in an input without the recognized annotation header. The aggregate
   can never grant T3. Recompare both witnesses at their exact *owner/input-section*, address
   and complete extent after ordinary aggregate relocation; an equal copy elsewhere cannot help.

**G4/G6.** Bind the compiler/profile/headers, names, image, catalogue and harness including
`tools/vfe.py`; report per-unit counts (including zero), section removals, slot/index, zeroed
offsets, vptr writer, text-search evidence, RTTI and unwind closures and the two independent
aggregate comparisons with sizes and original/output hashes. Two fresh full receipts must agree
on these proofs; bounded/private receipts do not qualify. Independently re-derive table bounds,
class ownership, actual calls (including each retained function's virtual-call record against
the erased slot), original bindings (not circular slot guesses), unused function and RTTI
evidence, foreign vetoes and both readbacks. Retain all ordinary source/ABI/credit checks.
Reject steering declarations. No table, RTTI, metadata, erased function or data credit follows.

**Primary source and limit.** The [Arm Compiler 5 armlink User Guide, `--vfemode=mode`](https://support.arm.com/documentation/dui0474/m/linker-command-line-options/--vfemode-mode)
and [Elimination of unused virtual functions](https://support.arm.com/documentation/dui0474/m/linker-optimization-features/elimination-of-unused-virtual-functions)
describe compiler VFE information and whole-section elimination of unused virtual functions and
RTTI. `force_no_rtti` is not a reason to remove virtual functions. The manual does not identify
this title's command line or prove a particular zero cell: T3 is the narrower image-tested model.

### R1-C — an argument defined under the removed call's own condition (v23 only; proposed v1.25)

R1 condition 4 accepts an input only from an unconditional definition in the preceding four
straight-line words on every incoming path. v23 (`conditional_arguments`) adds exactly one case,
for a candidate `BL` whose condition c is not AL: on an incoming path, an instruction of that
window that writes the input register and carries **exactly** c counts as its definition on that
path when neither it nor any instruction between it and the site **may** write a flag c tests.
"May write" is read from the A32 encoding as in R1-F1, whatever the instruction's own condition
(a predicated `ADDSLS` may write all four); an instruction outside the modelled classes may write
any flag (it already refuses the caller's CFG as `unresolved_control_flow`). Then c has the same
value at the definition and at the call, so whenever the call executes the definition executed
before it; when c fails neither runs, and R1's replacement carries c as before. Everything else is
v22: the window, the per-path walk (a path that skips the definition, or enters the window past it,
still refuses), the successor walk with R1-F1, the replacement, helper identity and comparison.
An unconditional call, another condition, a flag-setting definition or any possible writer of a
tested flag in between refuses as before. A flag write that c does not test changes nothing.

Census (`docs/LINKER.md`): of 83,036 catalogued call contexts, 213 that v22 refuses as
`arguments_not_materialised` become `consistent` and 1 becomes `reads_arguments`; no context any
model accepted changes, and `strict-v1`..`v22` agree with the base tree on all 102,388 contexts of
every policy. A v22-to-v23 selection reopens the affected R1 callers. The motivating owner is
`SequenceTrack::NoteOn` (784 bytes), whose inlined one-instruction setter runs under the same
condition that set its argument.

### U2 — an unreferenced, unbound function section absent from the image (v23 only; proposed v1.25)

**Authorization.** Only after ordinary placement with no T3 or U2 fails (T3 is still tried first
when the unit has a table candidate), on one fresh direct compiler object with complete v20
provenance and no explicit address override (never a combined object, archive, bundle or the
aggregate). The object defines a function that no binding names. Roots are every allocated section
of the object that is neither such an unbound function section nor an unwind table; from the
roots follow every relocation (not `R_ARM_V4BX`), every `SHF_LINK_ORDER` and `SHF_INFO_LINK`
dependency, and the unwind tables of every reached section. An unbound function that is reached
keeps its ordinary unresolved-symbol error; an R1 candidate-only callee stays R1's. Each unreached
unbound function section is removed whole only when all of the following hold:

1. It is a sole A32 function section `i.<name>`: the named function at offset zero, other function
   symbols only zero-size aliases at offset zero, otherwise only local section and mapping symbols;
   mapping `$a`, or `$a` then `$d` exactly at the end of the instruction extent; size a multiple of
   four; executable, allocated, `SHT_PROGBITS`, not writable, no link order or entry size,
   alignment at least four, flags exactly `AX` (plus `GROUP` in a COMDAT group), no address, link
   or info. U1's destructor-mapping check passes. It is not a retention root and no catalogued
   function or entry carries any of its names.
2. **Absence.** T3 condition 3's whole-text search, with no exemption: at every 4-aligned address of
   the entire executable mapping, page padding included, the body's instruction words must differ
   from the image in at least one word that does not read PC, is not a branch or call and carries
   no relocation. Any surviving placement refuses. This proves no surviving instance of this
   compiled body under the model; it does not identify what the original source contained.
3. Its own unwind entries go with it under the v8/v18 own-unwind closure; every COMDAT group it
   belongs to lies wholly inside the removed closure; no section that stays references the
   closure by relocation or dependency.
4. A non-allocated relocation may name the removed closure only as the function's own
   `.debug_frame` FDE (a zero word relocated against its section, with an address range from one
   byte to its size) or as the owner word of its own `.arm_vfe_vcallinfo` record. Any other
   non-allocated reference, or one the census cannot classify, refuses.
5. **Composition is veto-only.** Before coalescing, every other original input is inspected: a
   linker directive or ELF entry, a COMDAT declaration overlapping a removed group, a reference to
   or definition of a removed name, or a definition of a name the removed unwind entries take as
   external (their personality routine) refuses. A
   removed body's own calls are wildcards of its absence proof and expect nothing external. The
   aggregate never grants U2.

**G4/G6.** Receipts carry per unit `u2_authorization_count` and `u2_actions` (including zero):
section, size, index, symbols, owning object and input kind, the absence proof (text address and
size, alignment, instruction prefix, invariant word count, zero surviving placements) and the
removed unwind sections; inputs carry `u2_stage: direct-absence-proof-foreign-veto`, and both fresh
builds must agree on them (`t3_identity` includes them when present). Reviewers re-derive the
reachability, the absence search and the foreign vetoes. No credit follows for the removed body;
a unit's other functions are compared as usual. The cases this exists for are compiler-emitted
copies nothing calls: a member the compiler expanded into every caller and still emitted out of
line, and a non-virtual thunk no table or call uses.

### T3 under v23 (proposed v1.25)

v23 keeps every v22 T3 condition and changes exactly the following, each behind its own flag:

- **T3-A, `vtable_chain_annotations` (condition 1).** Every single-inheritance
  `.arm_vfe_vtableinfo` form is decoded: a zero word relocated against the table, the table's
  word count, an entry count, then entries that are exactly the suffixes of one chain from the root
  class to the table's class, in any order; each type is a zero word relocated (zero-addend
  `R_ARM_ABS32`) against a zero-value `_ZTI` object, followed by `(0, 1)` when another type follows
  and by `(1, 2, 0)` at the class. The chain must end at the table's own class and repeat no type.
  armcc 4.1 and 5.04 emit the class-first 56-byte form for a base defined elsewhere, the base-first
  56-byte form for a base defined in the same unit, and a 28-byte form for a class with no base;
  the immediate base must equal the RTTI descriptor's base pointer, and a class with no base needs
  the 8-byte no-base descriptor. Multiple-inheritance and any other shape still refuse.
- **T3-B, `receiver_copies` (condition 2).** The vptr may be stored through a register an
  unconditional plain `MOV rN, rM` (register, no shift, no S, N below 13) copied from the entry
  `r0` or from such a copy before either was written; any other write removes a register from
  that set, and `r0` may then be reloaded (armcc 4.1 writes `mov r5, r0; ldr r0, =vt+8;
  str r0, [r5]`). Every other v22 restriction of the store stands.
- **T3-C, `alias_destructor_cells` (conditions 1 and 3).** The complete-object cell may name D2
  when D1 is an exact alias of it (same section, offset zero, function symbol): armcc 4.1 names
  such sections `i.<D2>` and sizes D2. The cell's name must be bound to the retained entry as a D1
  cell's must, both names are erased together when the D2-named destructor is the absent one,
  and a `B` to either name is the witness branch of the absence search.
- **T3-D, `typed_call_records` (condition 3; `claude-v22r3-b` F01).** Every type entry of a call
  record must be relocated against a zero-value `_ZTI` object (`STT_OBJECT`); any other target
  makes the record unrecognized, which refuses. Records are decoded at any bitmap length, so a
  function record that names an erased type only for slots T3 keeps is a structural reference
  (v22 refused such a long-form record unread).
- **T3-E, `record_only_type_references` (condition 5).** An undefined `_ZTI` reference in another
  input that names an erased descriptor no longer vetoes when every use of it there is a type entry
  of that input's **function** call records (read under condition 3, so a record that may call the
  erased slot still vetoes) and no allocated or dependency relocation names it. A member-pointer
  record, a definition, an allocated reference, a reference with no record, an unrecognized record
  or a missing annotation header still veto. This is the shape that kept the RenderContext
  destructor (0x1c6440) from linking: another unit's call record names the base type for another slot.

### Items examined for v23 and not adopted

- **Both destructor cells null** (the `MmlParser` class whose `CommandProc` is 3,428 bytes,
  `Channel::Disposer`, `DisposeCallback`). Erasing both cells needs both bodies proved absent,
  and these bodies are one instruction (`bx lr`) or a single relocated branch: the whole-text search
  treats a relocated branch as a wildcard and finds the return-only word at over a thousand aligned
  addresses, several of them branch targets of other functions. No image fact separates an
  eliminated copy from a retained one, so the proof is unsound and the rule is dropped. The
  `CommandProc` body itself matches when the unit declares the destructor without defining it (so it
  emits no table; fable-lane2's `.nokey` experiment); whether that source shape may land is a source
  ruling, not a linker rule.
- **Null cells beside out-of-line copies of in-class inline virtuals** (`MemoryFileStream` and the
  file-stream tables near it). Both destructor cells of these tables are null too, so the same
  absence problem applies; dropped. A probe of the sound-archive destructor (a table that keeps one
  destructor) reaches T3 under v23 and stops at its source: the probe's empty destructor compiles
  to a bare return where the image stores the vptr first.
- **Inlining the SDK's one-instruction `svc` wrappers.** No C or C++ spelling under the frozen
  profiles yields the two-word `svc` stub (armcc's `__svc` form saves and restores a register, and
  assembly sources are outside the ledger), and an `svc` reads registers no decoder list states,
  so R1's argument proof would be vacuous without an external per-call table. Dropped.

## Primary sources and review qualifications

- [ELF gABI section flags](https://gabi.xinuos.com/elf/03-sheader.html#section-flags):
  SHF_MERGE/SHF_STRINGS evidence supports candidate record identity, not original pool extent
  or armlink permutation.
- [ARM Compiler v5.05 armlink User Guide, DUI0474K §§4.3, 4.12–4.14](https://documentation-service.arm.com/static/5ea19ea09931941038de96d2):
  inlining precedes unused-section elimination, while roots are separately retained. The
  manual history identifies issue J with v5.04; no actual armlink run is claimed.
- R3 expressly did not close or reverify inherited F10 source/header drift. This draft does
  not reconcile or rewrite those checkpoints. The selector preserves historical verification;
  any current history verification result must be reported from its actual execution.

## Scale plan for the Windows desktop (Shiren lessons 15–22)

| Lesson | Status here |
|---|---|
| 15 mechanical checks before review | G3 (interfaces). UB lint (signed-shift overflow, out-of-bounds index) not yet automated |
| 16 fixed review schema | G6, frozen in v1 |
| 17 detached long jobs | `tools/jobs.py run --name … -- …` (exit marker in `scratch/jobs/<name>/exit`) |
| 18 parallel build, sharded suite, object cache | `build.py` compiles in parallel (`--jobs`, default CPU count); `tools/test_suite.py` shards by module; exact-input object cache (`.cache/objcache`, keyed by compiler hash, flags, include path, source and every header from `--depend`); acceptance builds are `--fresh` |
| 18a queue time vs runtime | `test_suite.py` and `jobs.py` record wall time per module/job; no semaphore yet (single-host, light jobs) |
| 19 native toolchain | armcc.exe is a 32-bit Windows PE: native on the desktop, wibo + Rosetta on the Mac. Cross-host byte identity to be proven by the desktop re-run of c001 |
| 20–21 compressed evidence, safe pruning | not needed yet (evidence is small JSON); before any pruning tool exists, nothing outside `scratch/` is deleted |
| 22 freeze gates before a batch | this file |

Next speedups when the function count grows: shard `tests/test_analyze.py` (it alone sets the
suite floor, ~45 s, by analysing the real image twice), and cache match results keyed by object
hash + catalogue + image + harness hashes.
