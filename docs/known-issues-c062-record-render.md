# Known issues — `c062-record-render`

Seven additions (1,036 B). No header, symbol, profile or model changes. No new helper,
static, guard or data credit. The two native methods retain the pinned NW4C notices
and the existing C++ interface qualification. No other methods from the same libraries
or display controllers are included.

## Study records

- `func_00166778` (112 B) counts both bit 0 and bit 4, independently, in each byte of
  all twelve 0x640-byte rows. `func_001dc918` sets the corresponding even and odd flags;
  the marks set by `func_001dc744` do not count. The three calls in `func_001ec1b8`
  pass -1 to the existing signed parameter and display the total at slot 4. The body
  ignores the argument. [INFERENCE] The storage, row and count helpers affect output;
  their original boundaries are unknown.
- `func_00170298` (100 B) uses the panel owned by `RecordScene::onInit` (`001ed874`).
  It skips absent slots, clears four fields of each present slot without releasing
  the previous object, then calls `func_001702fc` for slot/table pairs (1, 5) and
  (3, 10). The last transfer at +0x60 is the existing `branchnop` rule for an adjacent
  target. [INFERENCE] Keeping the slot lookup, reset and loop separate affects output.
  The caller’s three removed initializers remain separate evidence, not new credits.

## Native rendering methods

- `func_0014d1ec` (64 B; `middleware`) is the non-const `Material::GetBlendModePtr()`.
  The four offset helpers use the material capacities, not the current counts. The
  distinct const twin `001f165c` is unchanged. `0014ab30` uses `Material::SetBlendMode`
  on the actual native type; the existing unchecked material access remains there.
- `func_001307b8` (232 B; `game`) is `RenderContext::SetModelMatrixForModel(Model*)`,
  called from the non-skeletal path in `00123e70`. No debug assertions. The inline
  world-matrix upload uses three vectors from the existing `Matrix34` storage; no
  new static or cast to a different matrix type. The normal matrix comes from the
  model, which is cached last. `game/matrix.h` already uses `__forceinline` for
  `matrix34Identity` with the same static and guard as `0010dd88` and `00180234`.
  [INFERENCE] The `inline_nop` at +0x6c is consistent with guard release at `00215ec4`;
  the erased call alone does not establish its historical identity.
- The renderer uses the existing unsigned-word command cursor
  `__cb_current_command_buffer` at `00242fc8`. Ten existing units access the same
  address as the byte cursor `data_00242fc8`. The 64-byte advance agrees, but the
  pointer types differ. The new method does not declare the byte view or define the
  storage. Byte equality does not establish a single portable declaration.

## User selection and setup

`func_001c3218`, `func_001c38ac` and `func_001c4340` (176 B each) consume borrowed
`AssetSlot **` arrays. Selection uses three top slots; setup uses nineteen top and
eighteen bottom slots. Each descriptor array has one more entry than its slot owner.
The bottom-tested loops visit exactly the slots, skipping absent or already populated
ones, and never consume the terminal default descriptor. The upper helpers use screen 3,
the lower helper screen 4. [INFERENCE] The helper split and loop form affect register
allocation and need not reflect historical source.

**ORIGINAL BUG:** neither factory helper checks descriptor allocation. A positive
name count also assumes creation returned a usable object. This does not establish a reachable failure in play. These are not the grade targets. No grade singleton,
destructor name, alternate writer or grade storage is introduced here.

## Review boundaries

OpenAI GPT-6.3 Astra handled the integration, study and user-page proposals. The
native methods retain the existing NintendoWare4Ctr attribution and earlier source
credits in the manifest. No cross-family review is claimed for Astra work; see the
[reviewer-family ruling](rulings/2026-10-17-reviewer-model-family.md) and the
[December 12 amendment](rulings/2026-12-07-claude-opus-subagents.md).

Both independent OpenAI reviewers returned `PASS_WITH_QUALIFICATIONS` on all seven
functions. They checked the C++ contracts manually. The two argument-detector notes
at `00170298` concern the same conditional call; neither review found a scoped
argument error. Inherited diagnostics and unresolved indirect calls remain out of
scope. The suite's two skipped tests are not passes. Full-image comparisons retain
original regions outside the matched spans.
