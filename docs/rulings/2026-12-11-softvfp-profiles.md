# Ruling 2026-12-11 — soft-float ARMCC 4.1 profiles may be proposed for adoption

**Owner decision (2026-12-11):** go ahead with adding two frozen compiler profiles, ARMCC 4.1 with
`--fpu=softvfp` on the frozen `middleware` (`-O3`) and `sdk` (`-O2`) flag sets, working names
`middleware-softvfp` and `sdk-softvfp`. This revisits the earlier decision to keep the frozen
profiles unchanged: the compiler/settings grid behind that decision varied the ARMCC build and the
optimisation level, never `--fpu`.

Conditions, all required before any checkpoint may credit a unit under these profiles:

1. **Evidence package.** A census of every catalogued function's best source under the two new
   cells, showing which functions match only under them, that no credited function changes, and
   where the new matches lie (SDK and middleware libraries, not game code). Game-code matches count
   against the proposal.
2. **Gates revision.** The profiles, their exact command lines and their selection rule (a unit
   selects one only when its bytes require it, per unit, as today) are written into
   `docs/COMPILER.md` and a `docs/GATES.md` revision, with tests.
3. **Two sealed reviews** of the implementing commit, as for linker models, then adoption recorded
   between two finalized checkpoints.

Trigger: fable-lane1 round 5 found 10 recorded near misses byte-exact under these cells with their
sources unchanged, and 42 more closer at exact size (`scratch/workers/fable-lane1/out/round5/softvfp/`).
