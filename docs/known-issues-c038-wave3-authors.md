# Known Issues — `c038-wave3-authors`

## Scope & Summary

`c038-wave3-authors` is staged on main `e425bc01c` (finalized seq 31, `c037-snd-native-providers-r2`; the
commit was first staged on seq 30 `3c9176b93` and replayed without conflicts). It is composed and gated over
`config/matches.json` (seq 31: `3,144` functions / `417,256 B`) plus this checkpoint's candidates, under the
live models **`armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`**. It packages the third wave of
author matches (`scratch/claude-int/INTAKE.md` rows of claude-scene-nearmiss, claude-small-nm2,
claude-small-fresh, claude-small-nm, and the `matched` entries of claude-small-fresh2's manifest at packaging
time), the open minors of the seq 29/30 reviews, one seq 31 notice correction (claude-c037r2-a F01) and the
swapped save-worker names.

It lands **`12`** brand-new Phase 2 functions, **`+3,952 B`** (per-function sizes from `config/catalogue.json`).
If finalized after seq 31 as prepared, progress would move from `3,144 / 4,545` functions (`69.17%`) and
`417,256 / 1,120,082 B` (`37.25%`) to **`3,156 / 4,545` (`69.44%`)** and **`421,208 / 1,120,082 B`
(`37.61%`)**. These are projected candidate totals, not LIVE progress; the packager's candidate build
`pk-c038-wave3-authors-r31-try1` reports exactly these credited totals (see Gates).

**Review footprint: `84` functions** = `12` new + `16` revised existing functions (`3,168 B`) + `56` reopened
unchanged R1 callers (`23,060 B`).

### New functions

| Function | Size | Profile | Source | Author | Name |
| --- | ---: | --- | --- | --- | --- |
| `func_001be68c` | 2,444 B | `game` | `src/game/scenes/scene_03_enter.cpp` | claude-scene-nearmiss | `UserSetupScene::onEnter()` |
| `func_00113c0c` | 104 B | `game` | `src/sdk/nim/nim_connect_service.cpp` | claude-small-nm2 | `func_00113c0c` |
| `func_001c5bc0` | 64 B | `game` | `src/sdk/math/math_atan_fidx.c` | claude-small-nm2 | `func_001c5bc0` |
| `func_001c5c00` | 124 B | `game` | `src/sdk/math/math_sin_fidx.c` | claude-small-nm2 | `func_001c5c00` |
| `func_00194680` | 144 B | `game` | `src/engine/graphics/gfx_matrix44_ortho.c` | claude-small-nm2 | `func_00194680` |
| `func_001cd9d8` | 200 B | `game` | `src/nw4c/lyt_Pane__SetAnimationEnable.cpp` | claude-small-nm2 | `nw::lyt::Pane::SetAnimationEnable(AnimTransform*, bool, bool)` |
| `func_00173e48` | 172 B | `game` | `src/engine/layout/selection_set_two_cells_active.c` | claude-small-fresh | `func_00173e48` |
| `func_001266e4` | 72 B | `middleware` | `src/sdk/fs/fs_service_result_filters.cpp` | claude-small-fresh | `func_001266e4` |
| `func_0012672c` | 148 B | `middleware` | `src/sdk/fs/fs_service_result_filters.cpp` | claude-small-fresh | `func_0012672c` |
| `func_001f49b0` | 124 B | `game` | `src/sdk/font/nnfont_res_font_base_char_widths.cpp` | claude-small-fresh | `func_001f49b0` |
| `func_001f4a2c` | 256 B | `game` | `src/sdk/font/nnfont_res_font_base_char_widths.cpp` | claude-small-fresh | `func_001f4a2c` |
| `func_0017e858` | 100 B | `game` | `src/sdk/snd/ndsp_aux_set_enable.cpp` | claude-small-nm | `func_0017e858` |
| **Total (12)** | **3,952 B** | | | | |

### Profiles (tested, not assumed)

Every new unit and the revised `func_00180d10` unit was also compiled under the two other frozen profiles
(`game`, `middleware`, `sdk`) with the same models:

- **Profile-ambiguous:** `func_001c5bc0` also MATCHes under `middleware` (not `sdk`). `game` is kept
  (`[INFERENCE]`): its accepted siblings `func_00181ff4` (cosine, `math_cos_fidx.c`), `func_0014b2b0`
  (`math_sin_idx.c`) and the new `func_001c5c00` are `game`; only the caller `func_001c5c7c` is `sdk`.
- **FS unit:** `middleware` is the only profile under which all three functions match. Under `sdk`
  `func_001266e4` and `func_0012672c` match but the translator `func_0019e81c` does not (`+0x8`); under `game`
  only `func_001266e4` matches.
- **All other units** MISMATCH under both other profiles: `func_001be68c`, `func_00113c0c`, `func_001c5c00`,
  `func_00194680`, `func_001cd9d8`, `func_00173e48`, `func_001f49b0`/`func_001f4a2c`, `func_0017e858`, and the
  revised `func_00180d10` (`middleware`, its accepted profile). `func_001cd9d8` is `game` like the accepted
  `lyt_Pane__BindAnimation.cpp` and `lyt_Pane__FindMaterialByName.cpp` (the other Pane members are
  `middleware`).

## Held-Contract Residue Discharged (`docs/rulings/2026-10-25-held-contract-residue.json`)

Five new functions are on the ruled residue list. Each is reopened through this ordinary checkpoint with the
evidence below; no rule is relaxed. Private pointer records that are absent from this checkout are named as
such, and conclusions about them are `[INFERENCE]`.

- **`func_001266e4`, `func_0012672c` (`SERVICE-RESULT-FILTERS`, c012 holds 10/11, `docs/known-issues-c016.md`
  rows).** Blocker: "both filters match in isolation, but their genuine co-emitted `func_0019e81c` translator
  still mismatches; no passing subset … is imported" (callers depend on same-unit visibility of the translator).
  The translator has since been credited (`c018-zero-header-mega-harvest-r8`), and the complete atom now matches
  as one `middleware` unit: translator plus both filters, each filter calling the translator as a same-unit
  callee (lr-only prologue). No subset, no shortened translator. The unit is moved to a new path (below).
- **`func_001f49b0` (`FONT-SLOTS`, `docs/known-issues-c015.md`).** Blocker: "the complete 18-member FONT-SLOTS
  provider/cache/GlyphWidths owner transaction is unproved; guessed callable slots or an appended cache model
  are not admitted", plus the c033 drop of `func_001f4a2c` ("two ResFontBase vtable families are bound to one
  native class while accepted providers/callers use the C `FontResource` view"). This unit adds no callable
  slot (the intentionally incomplete `FontVTable` in `include/game/font.h` is untouched and never called
  through), uses the canonical embedded cache (`FontResource::cached_code`/`cached_index`, `mutable` in C++,
  `font.h:54-60`) and returns the canonical `struct GlyphWidths`, and binds no native name at `0x001f49b0` or
  `0x001f4a2c` (both are credited as `extern "C"` `func_` definitions over the C `FontResource` model). This is
  the model of the accepted NW4C twin `func_001efd08` (`src/nw4c/font/font_get_char_widths_nw.c`, credited in
  `c022` although it is also a FONT-SLOTS member). `func_001f4a2c` is not on the held list (ladder residue).
- **`func_00113c0c` (`contract-waves/WAVES.json#/stable_residue_candidates/45`, private, absent).** The author's
  one-row residual was a dead failure-bit temporary in `r2` instead of `r1`, which disappears once
  `func_0019edcc` returns the one-word `struct Result` (`[INFERENCE]` that this was the recorded blocker). The
  contract change is consistent with every caller: the accepted C++ callers `func_0010b628`
  (`Result code(func_0019edcc())`) and `func_00112558` (`Result result = func_0019edcc()`) already treat the
  value as a `Result`; `func_0012ef30` and `func_0019edbc` ignore it; the three C callers read `.value`.
  A one-word struct is returned in `r0` (AAPCS), so no caller's bytes change, and all re-MATCH.
- **`func_00173e48` (`wave-w2/WAVES-disposition.json#/gated_package_residue_candidates/1`, private).** Same
  package-level disposition as `func_001c3670` (credited in c036): the wave whose gate failed as a package; no
  tracked record names a function-specific blocker (`[INFERENCE]`). The unit adds no type, cast or declaration:
  it implements the accepted prototype `void func_00173e48(struct SelectionSet2 *panel, int active)`
  (`include/game/selection.h:148`) over the canonical `SelectionSet2`/`SelectionCell`
  (`selection_collections.h`), called by the accepted `func_001a2fc4` (`scene_09_controller.cpp`) and the
  uncredited `func_00178154`.

The other new functions were ladder residue (`docs/RESIDUE-TABLE.md` "Required ladder exhausted"), not held:
`func_001be68c`, `func_0017e858` (its `canonical_header` tag is the missing shared `func_00180d10` declaration,
added here), `func_001c5bc0`, `func_001c5c00`, `func_00194680`, `func_001cd9d8`, `func_001f4a2c`.

## Reopened Scope: Revised Units, Move, Headers, Names

### Revised existing functions (`16` functions, `3,168 B`, all re-MATCH)

| Function | Size | Source | Change |
| --- | ---: | --- | --- |
| `func_0016f55c` | 56 B | `src/game/common/ui_transform_cache_set.c` | parameters reordered to `(group, index, value, x, y, count, flags)` (the `TransformEntry` order); same code |
| `func_001bb8e4` | 208 B | `src/game/scenes/scene_02_dtor.cpp` | `func_0016f55c` call in the new argument order |
| `func_001ba280` | 184 B | `src/game/scenes/scene_02_exit_impl.cpp` | same |
| `func_001c0d54` | 240 B | `src/game/scenes/scene_03_dtor.cpp` | same |
| `func_001be180` | 200 B | `src/game/scenes/scene_03_exit_impl.cpp` | same |
| `func_001c395c` | 24 B | `src/wave17/func_001c395c.cpp` | parameter `W17Panel395c *` -> `struct AssetSlot **` (what `func_001be68c` passes: `UserSetupScene::slots19`); unused by the body |
| `func_001c43f0` | 24 B | `src/wave17/func_001c43f0.cpp` | parameter `W17Panel43f0 *` -> `struct AssetSlot **` (`slots18`); unused by the body |
| `func_001137c4` | 296 B | `src/sdk/hid/hid_initialize_service.c` | `func_0019edcc().value` |
| `func_0012e7f8` | 92 B | `src/sdk/misc/cfg_connect_service.c` | `func_0019edcc().value` |
| `func_00142764` | 184 B | `src/sdk/snd/ndsp_initialize.c` | `func_0019edcc().value` |
| `func_00180d10` | 140 B | `src/wave15/func_00180d10.c` | receiver `union DriverContext *` (unit-local) -> `struct ServiceCoordinator *`; parameter block = `voice_parameters[completion_slot]`; `__forceinline` helper -> plain `static` |
| `func_001c5c7c` | 276 B | `src/sdk/math/math_atan2_fidx.c` | local `extern` of the now credited `func_001c5bc0` -> `#include "game/matrix.h"` |
| `func_001bbc50` | 388 B | `src/game/dictionary/idiom_dict_search_and_refresh.c` | comment only: unreachable `ORIGINAL BUG:` claim removed (claude-c035r2-a F03) |
| `func_0019576c` | 264 B | `src/nw4c/ut/ut_float_color_to_pica_u32.cpp` | comment only: `Clamp` placement recorded as output-shaping (claude-c035r2-a F02) |
| `func_0019e81c` | 584 B | `src/sdk/fs/fs_service_result_filters.cpp` | moved, body unchanged (below) |
| `func_00140a08` | 8 B | `src/nw4c/snd_SoundArchiveFileReader__GetItemFileId.cpp` | comment only (claude-c037r2-a F01): the notice no longer says the pinned commit "defines no SoundArchiveFileReader member" (upstream `snd_SoundArchiveFileReader.h` defines the destructor and six getters inline); it now says the pinned commit has no out-of-class definition of any member and none of `GetItemFileId`. Its non-R1 rewrite row equals `accept/c037-snd-native-providers-r2/prepare.json` |

`interfaces.py` reported the local `func_001c5bc0` declaration in `math_atan2_fidx.c` as an
`inline-declaration` policy finding once the function is credited; with the prototype in `game/matrix.h` the
composed ledger has `0` policy findings.

### Move (`1`)

`func_0019e81c` moves from `src/sdk/fs/fs_translate_service_result.cpp` (removed; git rename) to
`src/sdk/fs/fs_service_result_filters.cpp`, which adds `func_001266e4` and `func_0012672c` after it. The
translator text is byte-identical; the unit stays `middleware`. Composition (`accept.compose_units`) records the
single move and the removed old unit.

### Headers (`8` modified, `0` new, `0` removed; no `include/nw/...` header changed)

- **`include/game/functions.h`:** `func_0016f55c(int group, int index, unsigned value, float x, float y,
  unsigned count, unsigned flags)`. Core and VFP argument registers are allocated independently, so the callee
  and the four existing callers produce the same code; the order decides argument evaluation order, which places
  `UserSetupScene::onEnter`'s literal pool as in the original (author finding).
- **`include/game/scene_enter_decls.h`:** `[INFERENCE]` declarations of the uncredited getters
  `struct AssetSlot **func_001c37b8(void)` / `func_001c424c(void)` (function-local statics: guard, allocate and
  return a static table, `bss_00291068` for `func_001c37b8`; `onEnter` stores the results to `slots19`/`slots18`), of the two accepted
  `func_001c395c`/`func_001c43f0(struct AssetSlot **)`, and `extern const MemberCallback data_00218adc;`
  (passed to `func_00177b10` like the other scene `onEnter` callbacks).
- **`include/game/display_groups.h`:** removed the now unused `W17Panel395c`/`W17Panel43f0` forward
  declarations; the `func_001c2c44` comment now attaches "not yet matched" to `func_001c2c44`, not to
  `func_001c21c8` (claude-c035r2-b F03 wording nit).
- **`include/game/scene_classes.h`** (layout-preserving):
  - `UserSetupScene::option` `int` -> `unsigned` (`+0xb8`): `onEnter` writes it through
    `func_001db964(int, int, unsigned *, float *, float *)` (`selection.h:177`); every other use is a zero
    test (`if (option)`, `option != 0`). All `UserSetupScene` units re-MATCH
    (`scene_03_ctor/init/dtor/exit_impl/enter.cpp`).
  - `ExamScene`: `int stages[7]` (`+0x94..+0xaf`) -> `int stages[3]` (`+0x94`), `int previous_stages[3]`
    (`+0xa0`) and `float elapsed` (`+0xac`), the `MyKankenScene` pattern (claude-c035r2-a F01). Evidence:
    `onInit` (`0x001a0250`) stores `-1` as three words at `+0xa0/+0xa4/+0xa8` and `vstr s16, [r4, #0xac]`
    (`0x001a02d0`, `s16` = `0.0f` from the pool), then `-1` at `+0xb0`; `func_00163770` copies the current
    stage to `+0xa0` depth-indexed (`add r0, r4, depth, lsl #2; ldr r1, [r0, #0x94]; str r1, [r0, #0xa0]`,
    `0x0016389c..0x001638a4`). Every credited use indexes `stages[depth]` or `stages[1]`
    (`scene_07_sub_update.cpp`, `scene_07_scroll_arrows.cpp`, R1 callers `func_00172e00`, `func_001a00f8`);
    all `ExamScene` users re-MATCH. Roles `[INFERENCE]`.
- **`include/game/service_availability.h`:** `struct Result func_0019edcc(void)` (was `int`), and
  `#include "game/result.h"`.
- **`include/game/audio_dsp.h`:** `AudioDspSettings::reserved24[0x14]` -> `reserved24[4]`,
  `short aux_bus_enable[2]` (parent `+0x28`, `[INFERENCE]` name), `reserved2c[0x0c]`; layout unchanged. Width
  evidence: the only original access found is `strh` in `func_00180d10` (`add r1, block, #4; add r1, r1,
  bus, lsl #1; strh r6, [r1, #0x24]`, `0x00180d48..0x00180d50`). A scan of every catalogued function that loads
  the `completion_slot` offset `0x1322` from its pool found no other access to parent `+0x24..+0x2b`; the
  per-channel records of the uncredited `func_00180fe0` start at parent `+0x2c`.
- **`include/game/input_runtime.h`:** `int func_00180d10(struct ServiceCoordinator *coordinator, int bus,
  short enabled)` (no declaration existed; the accepted unit used a unit-local `union DriverContext`).
- **`include/game/matrix.h`:** `float func_001c5bc0(float ratio)`.
- None of these headers defines an explicit `*VTable` struct.

Reopened unchanged sources that use the changed contracts and were re-run (all MATCH; not required rows):
`func_0010b628`, `func_00112558`, `func_0012ef30`, `func_0019edbc`, `func_0010b8b8` (caller of
`func_00113c0c`); `func_001be248`, `func_001c0d30` (`UserSetupScene`); `func_001632ac`, `func_0016337c`,
`func_001a29f4`, `func_001a2a18`, `func_001a0200`, `func_00163488`, `func_001732b4` (`ExamScene`);
`func_00192ab0` (FS filters); `func_0014c930`, `func_0015343c`, `func_001534e0` (callers of `func_0017e858`),
`func_00180d9c`, `func_00180e14` (`audio_dsp.h`); `func_001a2fc4` (caller of `func_00173e48`).

### `config/names.json`

`+2` names, `0` renames, `4` key/address swaps, `5` removals. All additions `[INFERENCE]`; each cited cell or
call site was re-read from the original image.

- **Added** `_ZN14UserSetupScene7onEnterEv` (`0x001be68c`): slot[2] of `_ZTV14UserSetupScene` (`0x00223744`),
  cell `0x00223754` = address point `0x0022374c` + `0x08`, its only reference; table
  `{0x001c0d54, 0, 0x001be68c, 0x001be248, 0x001bf018, 0x001be180, 0}` agrees with the bound D1, `onInit` and
  `onExit` names.
- **Added** `_ZN2nw3lyt4Pane18SetAnimationEnableEPNS0_13AnimTransformEbb` (`0x001cd9d8`): its only references
  are the cells `0x002241c4`, `0x002242bc`, `0x00224344`, `0x002243c4`, `0x0022444c`; each is `+0x18` from a
  cell holding the bound `Pane::BindAnimation` (`0x001cd7ec` at `0x002241ac`, `0x002242a4`, `0x0022432c`,
  `0x002243ac`, `0x00224434`) and `+0x14` from the bound `Pane::UnbindAnimation` (`0x001cd8a0`): six slots after
  `BindAnimation` in the upstream `lyt_Pane.h` virtual order. Class identity of the five tables `[INFERENCE]`.
- **Swapped** (PortContent finding, re-derived from the original): `SaveFsWorker_WriteItem` now names
  `0x00111570` (kind-0 item: open mode 1 at `0x001116dc`, then open mode 6 = write|create at `0x00111848` and
  writes through `0x0018ff34`), `SaveFsWorker_ReadItem` names `0x0011122c` (kind-1 item: open mode 1 only at
  `0x00111298`, reads through `0x0019000c`), `SaveFsWorker_SubmitWrite` names `0x00181cd4` (stores kind `0` at
  `0x00181d3c`), `SaveFsWorker_SubmitRead` names `0x00145bbc` (stores kind `1` at `0x00145c24`); the
  `SaveFsWorker_ThreadMain` evidence now says write/read. The dispatch is `func_0010af8c` (`kind == 0` ->
  `0x00111570` at `0x0010b054`, `kind == 1` -> `0x0011122c` at `0x0010b068`). No source or header names these
  labels (all four are uncredited `unmatched_function` labels); the open-mode encoding is `[INFERENCE]`.
- **Removed** stale readability labels at credited addresses: `ExamScene_SubDispatch` (`0x001632ac`,
  claude-c035r2-b F07), `NameEditScene_Enter` (`0x001e489c`), `NameEditScene_Update` (`0x001e5194`),
  `TrainingScene_Prepare` (`0x001a40bc`) (claude-c036-b F10) and `UserSetupScene_Enter` (`0x001be68c`,
  credited here). The mangled names' evidence now says which label they replace; no source, header or doc
  outside `accept/` used the removed labels.

## Reopened Removed-Helper (R1) Callers

Every header change reopens every credited R1 caller (`accept.linker_review_summary` over-binds revised
headers). The composed ledger has **`56`** R1 callers (`23,060 B`), all **reopened unchanged**: caller and
helper sources are byte-identical to main `e425bc01c`, and their rewrite rows in
`pk-c038-wave3-authors-r31-try1` equal `accept/c037-snd-native-providers-r2/prepare.json` `linker_rewrites`
(the same 56 rows as c036). No new function or revised unit adds an R1 row.
Of the changed fields, `func_00172e00` and `func_001a00f8` read/write `ExamScene::stages[depth]` and
`func_001c09e8` includes the revised `UserSetupScene` (it does not access `option`).

**Qualification for every R1 row (`[INFERENCE]`):** the selected `armlink5-inline-branchnop-v20` R1 rewrites
establish the surviving instructions only, not the historical existence, identity or outlining of the removed
candidate-only helpers named in each row. No helper receives credit; every caller carries a visible
`[INFERENCE]` note.

| Function | Size | Profile | Caller source | Removed helper(s) (R1 rows) | Helper source(s) | Notes |
|---|---:|---|---|---|---|---|
| `func_0010be58` | 60 B | `game` | `src/models/func_0010be58/func_0010be58.c` | `result_failure_bits` (1 `inline_insn`) | `src/models/func_0010be58/result_failure_bits.c` |  |
| `func_00112628` | 36 B | `sdk` | `src/models/linear_buffer/func_00112628.c` | `InitializeLinearBufferAllocator` (1 `inline_insn`) | `src/models/linear_buffer/linear_buffer_allocator.c` |  |
| `func_00112b5c` | 36 B | `sdk` | `src/models/linear_buffer/func_00112b5c.c` | `InitializeLinearBufferAllocator` (1 `inline_insn`) | `src/models/linear_buffer/linear_buffer_allocator.c` |  |
| `func_001131d4` | 36 B | `sdk` | `src/models/linear_buffer/func_001131d4.c` | `InitializeLinearBufferAllocator` (1 `inline_insn`) | `src/models/linear_buffer/linear_buffer_allocator.c` |  |
| `func_00134190` | 124 B | `game` | `src/wave20/func_00134190.cpp` | `destroy_text_writer_copy` (1 `inline_nop`) | `src/engine/scene/helpers/destroy_text_writer_copy.c` |  |
| `func_0013f06c` | 164 B | `middleware` | `src/models/func_0013f06c/func_0013f06c_unbound.cpp` | `frame_heap_release_lock`, `frame_heap_release_unlock` (2 `inline_nop`) | `src/models/func_0013f06c/frame_heap_unbound_hooks.c` |  |
| `func_0015f890` | 44 B | `game` | `src/models/func_0015f890/func_0015f890.cpp` | `completeTextResourceDestruction` (1 `inline_nop`) | `src/models/func_0015f890/text_base_destruction.c` | installs explicit `ItemPageVTable` `data_00223508` |
| `func_0015f8f0` | 500 B | `game` | `src/game/scenes/scene_12_question_setup.cpp` | `r41279_item_identifier`, `tier4_page_count`, `tier4_panel_set_answer_id` (4 `inline_insn`) | `src/game/common/item_page_count_accessor.c`, `src/game/common/panel_answer_id_setter.c`, `src/models/func_001ddde4/item_identifier.c` |  |
| `func_00161650` | 168 B | `game` | `src/game/scenes/scene_12_exit_impl.cpp` | `release_choice_transient` (1 `inline_nop`) | `src/engine/scene/helpers/release_choice_transient.c` |  |
| `func_00167284` | 88 B | `game` | `src/wave19/func_00167284.c` | `register_animation_state_cleanup` (1 `inline_nop`) | `src/models/object_registration/animation_state.c` | plus 1 non-R1 `inline_nop` (bound callee) |
| `func_001686dc` | 748 B | `game` | `src/game/scenes/scene_11_question_setup.cpp` | `r41279_item_identifier`, `tier4_item_hint_id`, `tier4_page_count`, `tier4_panel_set_answer_id` (5 `inline_insn`) | `src/game/common/item_page_count_accessor.c`, `src/game/common/panel_answer_id_setter.c`, `src/game/common/question_hint_accessor.c`, `src/models/func_001ddde4/item_identifier.c` |  |
| `func_00168d14` | 168 B | `game` | `src/models/func_00168d14/func_00168d14.c` | `set_character_panel_minimum` (1 `inline_insn`) | `src/models/func_00168d14/character_panel_minimum.c` |  |
| `func_00169018` | 144 B | `game` | `src/models2/training_visibility/func_00169018.c` | `r41279_item_category` (1 `inline_insn`) | `src/models/func_001ddde4/item_accessors.c` |  |
| `func_001690a8` | 592 B | `game` | `src/game/question/question_handwriting_refresh_item.c` | `tier4_item_hint_detail_text`, `tier4_item_hint_id`, `tier4_item_name_count` (7 `inline_insn`) | `src/game/common/question_hint_accessor.c`, `src/game/common/question_item_accessors.c` | added by c036 (helper unit `question_item_accessors.c`) |
| `func_0016e270` | 144 B | `game` | `src/wave12/func_0016e270.cpp` | `register_prompt_manager_cleanup` (1 `inline_nop`) | `src/models/object_registration/prompt_manager.c` | plus 1 non-R1 `inline_nop` (bound callee) |
| `func_00171208` | 96 B | `game` | `src/game/menu/my_kanken_fade_out_start.cpp` | `set_scene_index` (1 `inline_insn`) | `src/models/func_00171208/scene_index_setter.c` | added by c035 |
| `func_00171994` | 96 B | `game` | `src/game/training/training_fade_out_start.cpp` | `set_scene_index` (1 `inline_insn`) | `src/models/func_00171208/scene_index_setter.c` | added by c035 |
| `func_00172e00` | 96 B | `game` | `src/models/func_00172e00/transition-qualified-removed.cpp` | `set_completion` (1 `inline_insn`) | `src/models/func_00172e00/transition-C-setter.c` | writes `ExamScene::stages[depth]` |
| `func_00173078` | 116 B | `game` | `src/checkpoint12/intake-r29/final_func_00173078/func_00173078.cpp` | `item_page_kind` (1 `inline_insn`) | `src/checkpoint12/intake-r29/final_func_00173078/item_page_kind.c` |  |
| `func_001730ec` | 116 B | `game` | `src/models/func_001730ec/func_001730ec_removed.c` | `w19_item_category`, `w19_item_value` (2 `inline_insn`) | `src/models/func_001730ec/item_accessors.c`, `src/models/func_001730ec/item_value.c` |  |
| `func_00176e24` | 608 B | `game` | `src/engine/scene/scene_release_components.c` | `release_deferred_list16`, `release_deferred_list20` (2 `inline_nop`) | `src/engine/scene/helpers/release_deferred_lists.c` |  |
| `func_001819f4` | 88 B | `game` | `src/wave18/func_001819f4.c` | `register_drawing_input_cleanup` (1 `inline_nop`) | `src/models/object_registration/drawing_input.c` | plus 1 non-R1 `inline_nop` (bound callee) |
| `func_00185bfc` | 92 B | `game` | `src/wave7/func_00185bfc.c` | `register_stream_manager_cleanup` (1 `inline_nop`) | `src/models/object_registration/stream_manager.c` | plus 1 non-R1 `inline_nop` (bound callee) |
| `func_00185d1c` | 88 B | `game` | `src/wave4/func_00185d1c.c` | `register_object_manager_cleanup` (1 `inline_nop`) | `src/models/object_registration/object_manager.c` | plus 1 non-R1 `inline_nop` (bound callee) |
| `func_001916e8` | 88 B | `game` | `src/wave7/func_001916e8.c` | `register_stream_manager_cleanup` (1 `inline_nop`) | `src/models/object_registration/stream_manager.c` | plus 1 non-R1 `inline_nop` (bound callee) |
| `func_001a00f8` | 264 B | `game` | `src/models/func_001a00f8/func_001a00f8.c` | `r4040_transition_active` (1 `inline_insn`) | `src/models/func_001a00f8/transition_active.c` | reads/writes `ExamScene::stages[depth]` |
| `func_001a2814` | 480 B | `game` | `src/models/func_001a2814/func_001a2814_tu.cpp` | `tu441_update_secondary` (1 `inline_nop`) | `src/models/func_001a2814/tu441_removed_helpers.c` |  |
| `func_001a3ee0` | 412 B | `game` | `src/models/func_001a2814/func_001a2814_tu.cpp` | `tu441_transition_active` (1 `inline_insn`) | `src/models/func_001a2814/tu441_removed_helpers.c` |  |
| `func_001a40bc` | 764 B | `game` | `src/game/scenes/scene_09_init.cpp` | `initialize_category_panel`, `initialize_handle_panel`, `initialize_selector` (3 `inline_nop`) | `src/models/func_001ed874/category_initializers.c`, `src/models/func_001ed874/handle_panel_initializer.c`, `src/models/func_001ed874/selector_initializer.c` | added by c036 |
| `func_001a8048` | 412 B | `game` | `src/models/transition_setters/func_001a8048_value_setter.c` | `transition_active` (1 `inline_insn`) | `src/models/transition_setters/transition_active.c` |  |
| `func_001a8224` | 700 B | `game` | `src/game/scenes/scene_08_init.cpp` | `initialize_category_panel`, `initialize_handle_panel`, `initialize_selector` (3 `inline_nop`) | `src/models/func_001ed874/category_initializers.c`, `src/models/func_001ed874/handle_panel_initializer.c`, `src/models/func_001ed874/selector_initializer.c` |  |
| `func_001ab680` | 2,212 B | `game` | `src/game/scenes/scene_10_flow.cpp` | `tier4_pageset_set_content` (2 `inline_insn`) | `src/game/common/item_pageset_set_content.c` |  |
| `func_001ac040` | 448 B | `game` | `src/game/scenes/scene_10_init.cpp` | `initialize_category_panel`, `initialize_handle_panel`, `initialize_selector` (3 `inline_nop`) | `src/models/func_001ed874/category_initializers.c`, `src/models/func_001ed874/handle_panel_initializer.c`, `src/models/func_001ed874/selector_initializer.c` |  |
| `func_001b0978` | 956 B | `game` | `src/game/scenes/scene_04_init.cpp` | `initialize_category_panel`, `initialize_handle_panel` (2 `inline_nop`) | `src/models/func_001ed874/category_initializers.c`, `src/models/func_001ed874/handle_panel_initializer.c` |  |
| `func_001b48c8` | 88 B | `game` | `src/checkpoint10/func_001b48c8.c` | `register_sound_resource_cache_cleanup` (1 `inline_nop`) | `src/models/object_registration/sound_resource_cache.c` | plus 1 non-R1 `inline_nop` (bound callee) |
| `func_001b8424` | 1,252 B | `game` | `src/game/dictionary/kanji_dict_detail_step.c` | `tier4_menu_row_selected` (2 `inline_insn`) | `src/game/common/menu_row_accessors.c` | added by c035; direct `__forceinline` |
| `func_001b8908` | 664 B | `game` | `src/models/func_001b8908/func_001b8908_removed.cpp` | `L034_get_selected`, `L034_set_input_enabled` (4 `inline_insn`) | `src/models/func_001b8908/panel_accessors.c` | direct `__forceinline` |
| `func_001b9f18` | 700 B | `game` | `src/models/func_001b9f18/func_001b9f18.cpp` | `scene_drawing_state` (1 `inline_insn`) | `src/models/func_001b9f18/drawing_state.c` |  |
| `func_001ba338` | 640 B | `game` | `src/game/scenes/scene_02_init.cpp` | `initialize_user_geometry` (1 `inline_nop`) | `src/engine/scene/helpers/init_user_geometry.c` |  |
| `func_001bbfc4` | 604 B | `game` | `src/game/scenes/scene_16_detail_update.cpp` | `tier4_menu_row_selected` (2 `inline_insn`) | `src/game/common/menu_row_accessors.c` |  |
| `func_001bd68c` | 696 B | `game` | `src/models/func_001bd68c/func_001bd68c.cpp` | `r41262_drawing_state` (1 `inline_insn`) | `src/models/func_001bd68c/drawing_state.c` | revised in c035 (`query[0]`), unchanged since |
| `func_001bdc7c` | 252 B | `game` | `src/game/scenes/scene_17_init.cpp` | `initialize_handle_panel`, `initialize_selector` (2 `inline_nop`) | `src/models/func_001ed874/handle_panel_initializer.c`, `src/models/func_001ed874/selector_initializer.c` | direct `__forceinline` |
| `func_001c09e8` | 840 B | `game` | `src/game/user/user_setup_name_input_update.c` | `scene_drawing_state` (1 `inline_insn`) | `src/models/func_001b9f18/drawing_state.c` | direct `__forceinline`; includes the revised `UserSetupScene` |
| `func_001c21c8` | 184 B | `game` | `src/game/menu/menu_calendar_view_get_instance.cpp` | `register_display_collection_cleanup` (1 `inline_nop`) | `src/models/object_registration/display_collection.c` | added by c035-r2 (new helper unit); plus 1 non-R1 `inline_nop` (`func_00215ec4`, guard release) |
| `func_001ddde4` | 464 B | `game` | `src/models/func_001ddde4/func_001ddde4.c` | `r41279_item_category`, `r41279_item_identifier` (3 `inline_insn`) | `src/models/func_001ddde4/item_accessors.c`, `src/models/func_001ddde4/item_identifier.c` |  |
| `func_001dfcb0` | 472 B | `game` | `src/game/training/training_item_category_step.c` | `r41279_item_category` (1 `inline_insn`) | `src/models/func_001ddde4/item_accessors.c` |  |
| `func_001e0afc` | 1,740 B | `game` | `src/models/func_001e0afc/training_initialize_grouped_reset.cpp` | `TU924_page_count`, `TU924_reset_optional`, `TU924_reset_prompts` (1 `inline_insn`, 2 `inline_nop`) | `src/models/func_001e0afc/removed_initializers.c` |  |
| `func_001e30a0` | 464 B | `game` | `src/game/training/question_handwriting_input_step.c` | `scene_drawing_state` (1 `inline_insn`) | `src/models/func_001b9f18/drawing_state.c` | added by c035 |
| `func_001e52a8` | 944 B | `game` | `src/game/extra/name_edit_input_update.c` | `r41262_drawing_state` (1 `inline_insn`) | `src/models/func_001bd68c/drawing_state.c` | direct `__forceinline` |
| `func_001e5d38` | 116 B | `game` | `src/models2/counted_resources/func_001e5d38.cpp` | `w19_item_category` (1 `inline_insn`) | `src/models/func_001730ec/item_accessors.c` |  |
| `func_001e6df8` | 328 B | `game` | `src/game/common/item_page_set_populate.c` | `set_item_page_limit` (1 `inline_insn`) | `src/models/func_001e6df8/item_page_limit.c` |  |
| `func_001eade0` | 248 B | `game` | `src/wave18/func_001eade0.cpp` | `register_style_owner_cleanup` (1 `inline_nop`) | `src/models/object_registration/style_owner.c` | plus 1 non-R1 `inline_nop` (bound callee) |
| `func_001ed874` | 828 B | `game` | `src/models/func_001ed874/func_001ed874.cpp` | `initialize_category_panel`, `initialize_handle_panel`, `initialize_selector` (3 `inline_nop`) | `src/models/func_001ed874/category_initializers.c`, `src/models/func_001ed874/handle_panel_initializer.c`, `src/models/func_001ed874/selector_initializer.c` |  |
| `func_001f580c` | 96 B | `middleware` | `src/checkpoint10/func_001f580c_default.c` | `register_resource_service_lock_cleanup` (1 `inline_nop`) | `src/models/object_registration/resource_service_lock.c` |  |
| `func_00214d18` | 132 B | `sdk` | `src/sdk/apt/apt_static_init.c` | `register_waitable_handle_cleanup` (1 `inline_nop`) | `src/models/object_registration/waitable_handle.c` | added by c035; plus 1 non-R1 `inline_nop` (`func_00164ebc`); `__schedule_barrier()` |
| `func_00216518` | 124 B | `game` | `src/wave20/func_00216518.cpp` | `destroy_text_writer_copy` (1 `inline_nop`) | `src/engine/scene/helpers/destroy_text_writer_copy.c` |  |
| **Total (56)** | **23,060 B** | | | | | |

## Explicit Dispatch / Callback Tables (`docs/rulings/2026-10-25-explicit-dispatch-tables.md`)

- **Reopened unchanged R1 function `func_0015f890`** (`src/models/func_0015f890/func_0015f890.cpp`): installs the
  explicit typed dispatch table `data_00223508` into `ItemPage::vtable` (`include/game/item_pages.h`), whose
  typed `destroy` slot is consumed by `func_00172f50` (`src/checkpoint10/func_00172f50.cpp`). Requires a
  `QUALIFIED` row; historical class spelling remains `[INFERENCE]`.
- **No new or revised unit** defines, installs or calls through an explicit table. `UserSetupScene::onEnter`
  and `Pane::SetAnimationEnable` are member definitions whose vtable cells are installed by the original
  constructors; `onEnter` passes the typed `MemberCallback` constant `data_00218adc` to the accepted
  `func_00177b10` (a pointer-to-member constant, as in the other scene `onEnter` units). The font functions are
  reached through the original vtable cells; no table is modelled.

## Documented ARMCC Compiler Extensions (`docs/rulings/2026-10-17-armcc-extensions.md`)

Each function below requires a `QUALIFIED` review row. Checked by grepping every new, revised and reopened source
for `__forceinline`, `__inline`, `__declspec`, `__schedule_barrier`, `__svc`, `__current_pc`, `__asm`,
`__packed`, `__weak`, `__attribute__` and `NW_FORCE_INLINE`, and for calls of the header-inlined
`__forceinline` functions of the headers they include.

- **New `func_001be68c`:** header-inlined `__forceinline` `W11BaseCommand::operator new(size_t) throw()` for the
  plain `new W11PositionCommand(...)` (first command of groups 3 and 4) and the class-scope placement
  `__forceinline operator new(size_t, void *) throw()` for every `new (p) W11PositionCommand(...)`
  (`include/game/command_state.h:51-52`).
- **New `func_001f4a2c` (and its same-unit caller `func_001f49b0`):** `__declspec(noinline)` on `func_001f4a2c`,
  output-shaping: without it ARMCC inlines it into `func_001f49b0` (probe: the sections overlap). Precedent:
  `func_00168670` (c005), `func_0018269c` (c006).
- **Revised:** direct `static __forceinline` helpers in `func_001bb8e4` (`exit_user_select`), `func_001c0d54`
  (`exit_user_setup`), `func_001137c4` (`assert_success`), `func_0012e7f8` (`result_failed`); `static __inline`
  in `func_00142764` (`result_failed`), all unchanged by this checkpoint. `func_00180d10` no longer uses
  `__forceinline` (plain `static` helper, re-MATCH).
- **Reopened unchanged R1 callers:** direct `__forceinline` in `func_001b8908`, `func_001bdc7c`, `func_001c09e8`,
  `func_001e52a8` and `func_001b8424`; `__schedule_barrier()` in `func_00214d18` (output-shaping, as recorded in
  c035/c035-r2/c036). `func_001c21c8` uses none.
- **None elsewhere:** no other new or revised function uses an extension (`static`/`inline` helpers and the
  `release_parameters` template are standard C/C++).

## Linker & Literal Model Uses (`armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`)

- **New functions:** `func_001be68c`: `3` non-R1 `inline_nop` at `0x001be784`, `0x001be824`, `0x001bef80` on the
  bound return-only `func_001ef884` (`void *(void *)`, accepted `src/wave4/func_001ef884.c`), called by
  `release_parameters` on each non-null `ParameterValue`/`W11HandleB` before `func_001852f4`; its role as the
  parameter destructor is `[INFERENCE]` (comment in the source), as in `func_001e489c`. Revised `func_00140a08`
  keeps its `1` `branchnop` at offset `4` (to `0x00140a10`, `InfoBlockBody::GetItemFileId`), unchanged from
  c037-r2. All other new and revised functions: `0` rewrites.
- **No new `U1`, R1 or literal rebinding.** Full-ledger model uses in `pk-c038-wave3-authors-r31-try1`: `56` R1
  callers (`23,060 B`), `50` removed-helper records, `21` U1 deleting-destructor removals and `1` literal
  rebinding, the seq 31 counts. The rewrite rows of all `58` functions in
  `accept/c037-snd-native-providers-r2/prepare.json` `linker_rewrites` (the `56` R1 callers, `func_00140a08`
  and `func_00183030`) are reproduced row for row (offset, rule, target, word, removed symbol, section, size,
  unit). No model transition, so no `model_reviews` rows.

## Caller-Contract Audit (`tools/argcheck.py`)

- Whole-ledger argcheck on the composed ledger (flock'd) exits `2` solely for inherited outside-scope findings:
  `57` flagged functions / `99` issue records / `631` notes. **No function in the `84`-row
  review scope has an issue row as callee.** Issue rows whose sites lie inside review-scope callers were
  adjudicated from the original:
  - `func_00176dc8` (`missing_core_parameters`, `r3`) at `0x001ba32c` (revised `func_001ba280`) and `0x001be23c`
    (revised `func_001be180`): false positives; both are tail `b` after `pop {r3, r4, r5, lr}`, where `r3` is
    only the stack-alignment register, and `r0` is the scene index loaded from `+0x34` (`void(int)` holds).
  - `func_0016c9f0` at `0x001bbdc4` (tail call in revised `func_001bbc50`), `func_0015e684`/`func_00181700` at
    `0x001c0d20`/`0x001c0d0c` (R1 caller `func_001c09e8`), `func_00215ec4`/`func_00216140` sites in the R1
    registration callers: inherited rows adjudicated in the c035/c035-r2/c036 reviews (alignment-`pop` `r3`,
    guard-release arguments); unchanged here.
  - `declared_inputs_not_observed` notes on R1 callers (`func_00112628`, `func_00112b5c`, `func_001a00f8`,
    `func_001a3ee0`, `func_001a8048`, `func_001ab680`, `func_001b8424`, `func_001b8908`, `func_001bbfc4`,
    `func_001dfcb0`, `func_001e6df8`) are inherited; no new or revised function has a note.
- C++ units are not parsed by the tool and were checked by hand: `func_00113c0c` is the `extern "C"` definition
  of the `service_clients.h` prototype `Result func_00113c0c(unsigned *handle, const char *name)`; its sole
  caller `func_0010b8b8` passes `&data_002430d8.handle` and `data_0021ac13` (`r0`/`r1`, `bl` at `0x0010b8e8`)
  and reads `r0`. `func_0017e858` (C callers `func_0014c930`, `func_0015343c`, `func_001534e0`, through the
  `input_runtime.h` prototype) and `func_001266e4`/`func_0012672c` (C caller `func_00192ab0`, through
  `service_result.h`) were checked by the tool through their C callers. `func_001be68c`, `func_001cd9d8` and
  `func_001f49b0` are reached only through vtable cells; `func_001f4a2c` is called by `func_001f49b0` and the
  uncredited `func_001f4b58` (`r0` = font, `r1` = code).
- `tools/interfaces.py check --allow-unchecked-cpp` on the composed ledger: `0` disagreements, `0` policy
  findings (C++ units ODR-checked only).

## Interface Notes and Qualifications for Reviewers

Each output-shaping spelling below was confirmed by a packager probe (the plain alternative MISMATCHes at the
given offset) unless it is marked as the author's search result; behaviour is the same as the plain form. Each is
also commented in the source.

- **`func_001be68c` (qualifications):**
  - `ParameterValue` and `W11HandleB` records are allocated with raw `::operator new(sizeof(T), data_002232d5)`
    plus a guarded field store; `new (data_002232d5) ParameterSelection(N)` for the three valued parameters
    MISMATCHes (`+0x1d1`). The raw form also appears in the accepted `scene_01/02/10/14/17/19` enter units.
  - End markers are conditional expressions (`end ? func_001757d0(end) : 0`); the `if (end) end = f(end)` form
    MISMATCHes (`+0x1d1`).
  - Most `W11PositionCommand` values are built in explicit `func_0019d788` storage (the allocator the class
    `operator new` calls) with placement new and a per-site null result of `: p` or `: 0`; the first command of
    groups 3 and 4 uses a plain new-expression. Making every site `: 0` MISMATCHes (size `0x990`); plain
    new-expressions everywhere MISMATCH (`+0x39d`); a plain new-expression for group 0 alone MISMATCHes
    (`+0x1d1`). The mix (and the reuse of one `p` local in groups 6 and 8) is the author's exhaustive-search
    result (`[INFERENCE]` original spelling).
  - Group 7 keeps its result in a separate local `res7`; assigning back to `owner` MISMATCHes (`+0x1d1`).
  - The three `ParameterValue`/`W11HandleB` arrays are released by the `release_parameters` template helper;
    the equivalent loop written out MISMATCHes (size `0x990`). The `ArrayOwner` array is released through the
    alias local `array`; looping over `values` directly MISMATCHes (size `0x990`).
- **`func_00113c0c` (qualification):** both failure tests are `switch (result.failed()) { case 0: break;
  default: return result; }`; `if (result.failed()) return result;` MISMATCHes (`+0x24`). The same switch form
  is the accepted `check_result` of `func_0010af8c`. The port handle is `unsigned *` as in the accepted
  prototypes of `func_00113c0c` (`service_clients.h:28`) and its callee `func_00192b44` (`applet.h:54`), shared
  with the accepted HID/CFG connects; `CtrHandle` is `typedef unsigned int` (`ctr/svc.h:22`), so the type is the
  same; respelling those shared prototypes is left to a contract pass.
- **`func_001c5bc0`, `func_001c5c00` (qualifications):** the float<->`unsigned short` conversions sit in plain
  `static` helper functions; direct casts in the body MISMATCH (`+0x1a`, `+0x28`). `func_001c5c00` compares the
  float's bit pattern with `memcpy` into an `int` (`float_bits`); the accepted cosine sibling uses a
  `FloatBits` union. `func_00182cc4` (uncredited, no header) is declared locally as in `math_cos_fidx.c`;
  `data_00242c5c`'s `AtanTableEntry` view is unit-local (no other user).
- **`func_00194680` (qualification):** `m00` is computed right after the first reciprocal; declaring it after
  the other two reciprocals MISMATCHes (`+0x2e`) (permuter-found order).
- **`func_001cd9d8` (qualification):** the upstream `Pane::SetAnimationEnable` body (dated GPL-3.0 notice) with
  the self-link enable written through the file-local `static inline` helper `EnableLink`; the upstream inline
  `if` form MISMATCHes (`+0x9`).
- **`func_00173e48` (qualification):** the four-level `static` helper layering of the accepted twin
  `func_001af258`; one flattened loop MISMATCHes (size `0xa4`).
- **`func_001266e4`/`func_0012672c` (qualification):** the module test is written in place
  (`(code.value & 0x3fc00) != (0x4eu << 10)`); the unit's own `module()` helper makes `func_001266e4` 4 B
  longer (sections overlap). The author's note that `func_001266e4` needs an unsigned description read is not
  borne out: the unit now uses the shared signed `description()` helper for both (MATCH).
- **`func_001f49b0`/`func_001f4a2c` (qualifications):** the code-map walk is its own `static` helper and the
  looked-up index is kept in a local before the cache store; inlining the walk MISMATCHes (`+0x0`); storing the
  walk result straight into the cache and returning `font->cached_index` MISMATCHes (`+0x9d`);
  `__declspec(noinline)` (above).
  The body adapts upstream `font_ResFontBase.cpp` (`GetCharWidths`, `GetGlyphIndex`, both `FindGlyphIndex`
  overloads, `GetCharWidthsFromIndex`) over the project font model; the unit carries the SPDX/pinned-commit/dated
  modification notice. `func_001f4a2c` is `FindGlyphIndex(c)` (cache + map walk, `[INFERENCE]`), and
  `GetGlyphIndex` (alternate index) is inlined into `func_001f49b0`. The vtable cells holding `func_001f49b0`
  (`0x00224c58`, `0x00224d6c`) sit at the slot where the NW4C copy's tables hold `func_001efd08`
  (`0x00223d14`, `0x00223dd4`), each followed by the glyph getter (`0x001f4b58` / `0x001efeac`). Inherited
  shadow, not extended: the NW4C family's first table is the bound `_ZTVN2nw4font11ResFontBaseE` (`0x00223cd0`,
  native constructor and members accepted in `src/nw4c/font_ResFontBase*.cpp`), yet its `GetCharWidths`
  `func_001efd08` is credited as C over `FontResource`; the second family that this unit fills has no native
  class or name in the repository (no `names.json` binding, no `include/nw` declaration), so its C model shadows
  no declared native class. Class identity `[INFERENCE]`.
- **`func_0017e858` (qualification):** the body sits in the `static` helper `set_aux_enable`, called by
  `func_0017e858`; written directly in `func_0017e858` it MISMATCHes (`+0xc`). It uses the canonical
  `StreamLockGuard`.
- **`func_00180d10` (revised, qualification):** the `aux_bus_enable` store sits in a `static` helper over the
  settings subobject (as the accepted revision's `__forceinline set_gain` did); written inline the function is
  4 B short.
- **`func_0019576c` (revised, qualification; claude-c035r2-a F02):** `nn::math::Clamp` is defined `inline` after
  its four uses, so the instantiation is emitted at the end of the unit (the reviewer reports armcc #479-D,
  "redeclared inline after being called"); defined before `func_0019576c` the function MISMATCHes at `+0x0`
  (packager probe). Making `include/nn/math.h` declare `Clamp` `inline` is **not** clean: units that reach
  `nw/ut/ut_Color.h` without the body then fail to compile with armcc #821 ("extern inline function …
  referenced but not defined"; observed on `scene_03_enter.cpp`), so the header is unchanged.
- **`func_0016f55c` contract:** the reordered prototype is one shared declaration (`functions.h`); its
  definition and all four callers changed together and re-MATCH.
- **No new local `extern`** of a credited function remains (`interfaces.py` policy `0`).

## Preserved `ORIGINAL BUG:` Comments

- `src/game/scenes/scene_03_enter.cpp` (`func_001be68c`): allocation failure is never reported and never ends
  the function; null `ParameterValue`/`ArrayOwner`/`W11HandleB` results are stored in the arrays passed to the
  component setup calls, and a failed `W11PositionCommand` allocation is passed to `func_00174cc8` as a null
  command.
- `src/sdk/snd/ndsp_aux_set_enable.cpp` (`func_0017e858`): the bus index is not validated; an index above 1
  writes past `fallback[]` and, when disabling, reads past `callbacks[]` (its callers pass their own index
  parameter unvalidated).
- `src/wave15/func_00180d10.c` (revised `func_00180d10`): the two-entry `aux_bus_enable` array is indexed
  without validation; only the flag update is limited to buses 0 and 1 (carried over from the accepted text).
- **Removed** (claude-c035r2-a F03): `func_001bbc50` resets `page` to `0` (`str r5, [r4, #0xbc]`) before its
  row refresh, so its negative-page claim was unreachable; the comment now says so, and the claim stays on
  `func_0016c9f0` (`src/wave15/func_0016c9f0.c`), the page-driven refresh where it applies.

## Author Decisions Resolved

- **claude-scene-nearmiss overlay:** only the needed edits are applied on top of seq 30/31 (`option`, the
  `func_0016f55c` order, the `scene_enter_decls.h` additions, the `display_groups.h` removals, the two wave17
  retypes). Its stale `scene_classes.h` copy (which would revert c036's `signed char first_flag` and comments)
  is not taken.
- **claude-small-nm2 `func_00180d10` contract:** done (see revised units); this is what lets `func_0017e858`
  land. `func_0014b244` (the other blocked caller) is not in scope.
- **claude-small-fresh FS unit:** joins the accepted translator through an explicit move (the composer refuses a
  new candidate at an accepted path); `description()` is used for both predicates (above).
- **`include/nn/math.h` `Clamp`:** left unchanged (above).

## Packager Gates (pre-prepare; `tools/accept.py` not run)

- `tools/match.py` (v20 + `anonymous-string-records-v1`): every candidate unit, every edited existing unit and the
  reopened unchanged sources of the `ExamScene`/`UserSetupScene`/`func_0019edcc` contracts MATCH (`40` units,
  `43` function rows, with the revised `func_00140a08`); the other reopened sources listed above MATCH as well.
- `tools/interfaces.py check --allow-unchecked-cpp` on the composed ledger (`3,087` units): `0` disagreements,
  `0` policy findings.
- `tools/argcheck.py` (flock'd, composed ledger): as in the Caller-Contract Audit.
- Candidate build `pk-c038-wave3-authors-r31-try1` (`--fresh`, flock'd on the heavy lock, same models, composed
  seq 31 ledger): **PASS**, `3,156 / 4,545` functions and `421,208 / 1,120,082 B` credited; `code.bin` and ExeFS
  `.code` identical. It was built from the final sources of this commit. (The earlier seq 30 staging build
  `pk-c038-wave3-authors-try1` in checkout `c038` also passed, at `3,154 / 420,760 B`.)
- `git diff --check` clean; no ROM bytes, keys, disassembly or compilers are committed (packets and probes stay in
  git-ignored `scratch/`).

## Targets Not Packaged

- **`func_00138f38`** (108 B, held; `WaveSoundFile::FileHeader::GetInfoBlock` names binding): the accepted C unit
  `src/wave18/func_00185820.c` (`func_00185820`, the reader constructor, credited as C while `names.json` also
  binds `_ZN2nw3snd8internal19WaveSoundFileReaderC1EPKv` to `0x00185820`) declares it locally as
  `const struct ArchiveBlockHeader *func_00138f38(const struct ArchiveFile *)` and calls it (`bl` at
  `0x0018585c`). A native member definition would split that provider/caller contract (the c036 rule for
  `0x001d4464`); it needs the native adoption of the reader constructor first (snd provider lane).
- **`func_00131398`** (92 B, held; claude-small-fresh2): voice-pool finalize (`InstancePool::DestroyImpl`
  shape, adapted NW4C iterator) written as a new C function over the C views `ObjectPool`/`AudioVoice`. Its
  native identity is an `nw::snd` member (`[INFERENCE]`); a new C function over C views of a native snd class is
  the c035 `claude-c035-a F02` pattern. It awaits the native adoption of the snd voice providers (the snd
  provider lane; not part of the finalized `c037-snd-native-providers-r2`). Its held pointer (`contract-waves` stable
  residue 65) is private and absent.
- **`func_00126330`** (136 B, held c012 hold 9; claude-small-fresh2): the constructor `memcpy`s the
  `WordPair *` result of the accepted C provider `func_001861ec` into the 64-bit `DateTime::milliseconds`, a
  representation copy between unrelated types instead of the provider's real contract. The hold ("CalendarTime
  … aliases accepted C `func_001861ec(WordPair*, …)` returning `WordPair*`") is not discharged; it needs
  `func_001861ec` retyped to the 64-bit time value first. The unit-local `TimestampBuffers` also models most
  bytes as opaque arrays.
- **`func_00131540`** (44 B, held FONT-SLOTS): excluded by the assignment; it adds an `ascent` slot to the
  partially opaque `LayoutSurfaceVTable` (`include/game/layout_draw.h`).

## Post-review corrections

Minor findings from the accepted reviews (`claude-c038-a`, `claude-c038-b`). Sources are unchanged
here; the comments are corrected in `c039-small-wave-names`.

- **`src/nw4c/lyt_Pane__SetAnimationEnable.cpp` (claude-c038-a F01, claude-c038-b F01):** the notice's
  "algorithm unchanged" is incomplete. The body replaces upstream's
  `internal::FindAnimationLink(&m_AnimList, …)` with the virtual `FindAnimationLinkSelf(...)`, which the
  original calls through vtable slot +0x4c (`0x1cd9e8..0x1cd9f8`); the verbatim upstream lookup
  mismatches at +0x8. This is a retail difference and an output-shaping qualification of `func_001cd9d8`.
- **`src/sdk/math/math_sin_fidx.c` (claude-c038-a F02, claude-c038-b F03):** a turn is 256 angle units,
  not 65536. The table `data_0021b100` holds one turn in 256 entries (entry 64 is 1.0) and the index is
  masked with `& 0xff`; the 65536 reduction only keeps the float-to-u16 conversion in range.
- **`src/sdk/font/nnfont_res_font_base_char_widths.cpp` (claude-c038-b F02):** its local
  `FontScanEntry`/`FontScanMap` copy the native `nw::font::CMapScanEntry`/`CMapInfoScan` from
  `include/nw/font/font_ResourceFormat.h`, and the native structs also match. The "Inherited shadow, not
  extended" line is therefore wrong for this unit; the copies are replaced by the native types next.
- **Notes:** `scene_enter_decls.h` calls `func_001c395c`/`func_001c43f0` "reset helpers", but they only
  request a name table (claude-c038-a F03); `scene_07_scroll_arrows.cpp` also reads `stages[0]`
  (claude-c038-a F04); `func_00182cc4` is declared locally in two units (claude-c038-b F04).
