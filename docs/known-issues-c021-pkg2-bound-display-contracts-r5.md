# Known Issues — `c021-pkg2-bound-display-contracts-r5`

## Scope & Remediation Summary (`c021-pkg2-bound-display-contracts-r4` → `r5`)

`c021-pkg2-bound-display-contracts-r5` applies cleanly on top of finalized **Seq 20 (`c020-parta-r008-f1f59b8-r2`, `6c1a715ff`)**.
It lands all non-scene, non-`W6ListController` type and contract unifications from `partB` under **`armlink5-inline-branchnop-v6` + `anonymous-string-records-v1`** (**no linker-model transition**, **zero scene-class hierarchy/vtable additions**, **zero moves**, **zero `config/names.json` edits**):

- **Complete remediation of ALL `codex-c021-r4` findings (`F01`, `F02`) AND `claude-c021-r4` findings (`F01`, `F02`):**
  - **`codex-c021-r4 F01` & `claude-c021-r4 F01` (Retire dual `DisplayUpdateManager` / `ScreenResourceManager` scene views & unify all 22 component slots `+0x38`..`+0x8c`):**
    - Completely retired the parallel `struct DisplayUpdateManager` view from `include/game/display_update.h`, `include/game/screen.h`, `include/game/scene_lifecycle.h`, `include/game/selection_components.h`, and `src/checkpoint10/func_001ebca0_canonical.cpp` onto the single unified `0x90`-byte `struct ScreenResourceManager` in `include/game/resource_runtime.h` (`0` remaining occurrences of `DisplayUpdateManager` anywhere in `include/` or `src/`).
    - Reconciled all **18** previously mismatched component pointer slots (`+0x44`..`+0x8c`) in `struct ScreenResourceManager` and all corresponding release callbacks (`func_001b3434`, `func_001ea87c`, `func_001e9cdc`, `func_00168454`, `func_001af424`, `func_001acff0`, `func_001682e8`, `func_001b6a0c`, `func_001b45ac`, `func_001b41b8`, `func_001aeb30`, `func_001acd38`, `func_001ad708`, `func_001b5e44`, `func_001b494c`, `func_001b7604`, `func_001ae140`, `func_001b64b0`) declared in `include/game/resource_runtime.h` and called in `src/engine/scene/scene_release_components.c` (`func_00176e24`), retiring all **17** duplicate cleanup-only `Component001*` placeholder stubs (`0` remaining occurrences anywhere in `include/` or `src/`). Every one of the 22 component slots (`+0x38`..`+0x8c`, including opaque `+0x58` `struct Component001af424 *`) now carries one single consistent type across initialization (`func_00174484`), update dispatch (`func_001eb7a4`), and teardown (`func_00176e24`).
  - **`codex-c021-r4 F02` (Unify all three scene display vectors `+0x08`, `+0x0c`, `+0x10`):**
    - Retired `struct DisplayUpdateEntry4c` and `struct DisplayUpdateEntry50` onto canonical `struct DisplayResource4c` (`0x4c` B) and `struct DisplayResource50` (`0x50` B) in `include/game/resource_runtime.h`, updating `func_001ebb14` and `func_001eb95c` in `include/game/display_update.h` to take `struct ScreenResourceManager *` plus `struct DisplayResource4c *` / `struct DisplayResource50 *`.
    - Retired duplicate `struct DisplayResource6c` onto canonical `0x6c`-byte `struct PendingDisplayUpdate` (`include/game/screen.h`, renaming `+0x68` `animation` → `texture_slot`, matching `func_00181100` in `func_001ebca0_canonical.cpp` and `func_00180314` in `scene_release_components.c`), updating `ScreenResourceManager::third` to `struct PendingDisplayUpdate *` and `func_001ebca0` to `(struct ScreenResourceManager *, struct PendingDisplayUpdate *)`.
    - Verified direct ARMCC 5.04 compilation of a unified C and C++ probe calling all three vector updaters (`func_001ebb14`, `func_001eb95c`, `func_001ebca0`) and all 22 slot producers/updaters/cleanups on one `ScreenResourceManager *` passes with `0` warnings and `0` errors.
  - **`claude-c021-r4 F02` (Explicit `[INFERENCE]` qualification for over-broad / opaque component slots):**
    - `[INFERENCE]` Slots `+0x60` (`component08`, 29 handles; producer `func_001671d4`, updater `func_001acc1c`, cleanup `func_001682e8`) and `+0x70` (`component12`, 4 handles; updater `func_001af244`, cleanup `func_001aeb30`, helper `func_001af258`) currently share the over-broad opaque `struct Screen *` view (`0x36` slots) consistent with existing declarations in `controller_transitions.h` and `screen.h`; no matched layout contradicts them, and narrowing them to dedicated handle-collection types remains future work. Slots `+0x4c` (`Component001e9e7c`), `+0x58` (`Component001af424`), and `+0x78` (`Component001ad7a0`) retain explicit opaque placeholder tags because their full owner layouts are not yet recovered.
- **Prior `c021` remediations retained from `r2`–`r4`:**
  - `+0x54` (`WidgetController *`), `+0x5c` (`W6HandlePanel10 *`, retiring `W24BOffsetWidgetOwner`), `+0x6c` (`AnimationState *`, retiring `Component001b4310`), `+0x74` (`SelectionSet2 *`, retiring `W11jWidgetGroup`/`W11jGroupSlot`, aligning `func_001729bc` on `SelectionSet2 *` and `func_001729e4` on `PairCollection *`), `+0x7c` (`W24ExtendedWidgetScreen *`, retiring `Component001b6098`), `+0x80` (`SoundResourceCache *`, retiring `Component001b4d58`), `+0x84` (`struct ChoiceCollection *` across C and C++), and `+0x8c` (`PairCollection *`, retiring `TransitionController`).
  - `src/models/func_001ddde4/item_accessors.c:7` reads `item->text.identifier` (zero OOB / ARMCC `#175`).
  - `include/game/text_writer.h` places `struct TextWriterState`, `struct TextBounds`, and `destroy_text_writer_copy(struct TextWriterState *)` outside `#ifdef __cplusplus` (zero ARMCC `#231`/`#147` on `src/engine/scene/helpers/destroy_text_writer_copy.c`).
  - Removed premature `pkg5` declarations (`func_001794e8`, `func_00177a84`, `func_001c16e8`, the five `tier4_*` helpers) and reverted premature `W11PositionCommand` edits; restored the two `[INFERENCE]` comments in `include/game/w11_control.h`; removed duplicate `func_0016de90` in `selection_collections.h`.
  - Embedded `BoundDisplayObject` (`0xc4` B) as exact prefix of `ResourceEvent` (`0xcc` B); retired `StyleOwner` onto `W8DisplaySet`; typed `func_0016de90` on `ScalarCollection *`; fixed `wchar_t *` on `func_00172008`/`func_0016bda4`/`func_001c3d14`.

## 1. Counts, Verification & Qualifications

- **Models:** Frozen `docs/GATES.md` **v1.22**; **`armlink5-inline-branchnop-v6`** + **`anonymous-string-records-v1`** (`model_transition_required: false`).
- **Net Phase 2 credit:** `+0` new functions (`+0 B`); **1** new helper-only R1 unit (`src/engine/scene/helpers/destroy_text_writer_copy.c`, `functions: []`).
  - Base (`seq 20: c020-parta-r008-f1f59b8-r2`): **2,883 functions / 338,704 B** (`30.24%`) across **2,806 units**.
  - Resulting (`seq 21`): **2,883 functions / 338,704 B** (`30.24%`) across **2,807 units**.
- **Touched files:** **30** revised headers (`include/game/*.h`, adding `include/game/scene_lifecycle.h` to retire `DisplayUpdateManager *` from the 5 scene vtable `finish` slots), **93** modified existing source units (`76` pure C incl. 5 helper-only units `style_owner.c`, `item_accessors.c`, `transition_setters/transition_active.c`, `func_001a00f8/transition_active.c`, `func_001a2814/tu441_removed_helpers.c` plus `src/engine/scene/scene_release_components.c`; `17` C++ incl. `func_001a2814_tu.cpp` covering 2 credited functions and `func_001b6904.cpp` covering 3 credited functions), and **1** new pure-C helper-only unit (`src/engine/scene/helpers/destroy_text_writer_copy.c`).
- **Review-required footprint (`accept.new_functions`):** **121 functions** (`91` credited functions in the `93` modified existing source files plus `30` unchanged inherited Seq 20 R1 callers reopened conservatively by the `30` revised headers; `35` total `removed_review_callers` = `33` inherited incl. revised `func_001eade0`, `func_001a2814`, `func_001a3ee0` + `2` newly typed `destroy_text_writer_copy` callers `func_00134190` and `func_00216518`).
- **Zero vtable / RTTI emissions:** `readelf -Ws` confirms **0 defined `_ZTV`, `_ZTI`, or `_ZTS` symbols** across all compiled objects.
- **`tools/interfaces.py check --allow-unchecked-cpp`:** `0` disagreements, `0` policy warnings, `0` non-C++ unchecked (`2,024` C units checked, `783` C++ units unchecked).
- **`tools/argcheck.py`:** `0` new/changed `(function, kind, registers, site)` tuples relative to finalized Seq 20 (`accept/c020-parta-r008-f1f59b8-r2/matches.json`) when evaluated with the prepared checkpoint receipts (`193` unchanged baseline tuples). Pre-existing unchanged Seq 1–20 candidates outside this checkpoint's review scope remain inherited baseline qualifications.
- **Preserved `ORIGINAL BUG:` comments (`8` comments across `8` modified units):** `src/checkpoint10/func_0017a9b4.cpp`, `src/checkpoint15/func_00174210.cpp`, `src/checkpoint15/func_001b6c90.cpp`, `src/engine/layout/display_set_set_position.c`, `src/engine/layout/display_set_set_scale.c`, `src/engine/layout/widget_slot_set_position.c`, `src/game/exam/exam_new_badge_init.c`, and `src/retries/func_0016dbc4.c` (plus all inherited `ORIGINAL BUG:` notes on reopened R1 callers `func_00169018`, `func_001ddde4`, `func_001dfcb0`, `func_001e0afc`).

## 2. Empty Counted-Loop Codegen-Shape Qualification (`11` Revised Units, `codex-c021-r2 F03`)

The following **11** revised existing units (previously qualified in Seq 17 `docs/known-issues-r002-rehome-c-clean-r4.md` and earlier accepted checkpoints) retain empty counted loops whose iteration count reproduces the exact compiled prologue/counter-register/branch shape of the original binary (direct empty-body / bare-return alternatives do not match under their recorded profiles; these loops are code-generation-shape qualifications rather than proven original dead-loop spelling):

| Function | Source | Profile |
|---|---|---|
| `func_0015eb90` | `src/game/unsorted/scene_component_slot54_tick.c` | `game` |
| `func_001acc1c` | `src/game/common/mascot_widget_tick.c` | `game` |
| `func_001acebc` | `src/game/unsorted/scene_component_slot74_tick.c` | `game` |
| `func_001ad134` | `src/game/common/objects_widget_tick.c` | `game` |
| `func_001af244` | `src/game/record/record_mountain_tick.c` | `game` |
| `func_001b4718` | `src/game/common/windows_widget_tick.c` | `game` |
| `func_001b6b88` | `src/game/common/headers_widget_tick.c` | `game` |
| `func_001b7c88` | `src/game/question/question_ui_tick.c` | `game` |
| `func_001c1590` | `src/wave15/func_001c1590.c` | `sdk` (inherited) |
| `func_001eaaac` | `src/game/common/numeric_digits_tick.c` | `game` |
| `func_001eaf70` | `src/game/common/style_owner_tick.c` | `game` |

## 3. Inherited `sdk`-Profiled Revised Units (`6` Units, `codex-c021-r2 F04`)

Six revised existing units retain their **unchanged inherited `sdk` (ARMCC 4.1 b791) compilation profiles** from earlier finalized checkpoints (zero new credit and zero profile changes in this checkpoint). `[INFERENCE]` Because their current source expressions describe application-facing UI/resource behavior rather than authenticated CTR-SDK/middleware code, their `sdk` profile provenance remains an explicit inherited qualification pending future `game`-profile (ARMCC 5.04) reassessment:

| Function | Source | Inherited Profile | Originating Author Tag |
|---|---|---|---|
| `func_0010264c` | `src/wave15/func_0010264c.c` | `sdk` | `c009-wave15` |
| `func_001351bc` | `src/wave15/func_001351bc.c` | `sdk` | `c009-wave15` |
| `func_0016dbc4` | `src/retries/func_0016dbc4.c` | `sdk` | `r321` |
| `func_0016de90` | `src/sdk2/func_0016de90.cpp` | `sdk` | `integrator-recheck41` |
| `func_001794e8` | `src/checkpoint10/func_001794e8.cpp` | `sdk` | `r330` |
| `func_001c1590` | `src/wave15/func_001c1590.c` | `sdk` | `c009-wave15` |
