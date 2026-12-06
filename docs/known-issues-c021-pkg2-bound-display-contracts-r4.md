# Known Issues — `c021-pkg2-bound-display-contracts-r4`

## Scope & Remediation Summary (`c021-pkg2-bound-display-contracts-r3` → `r4`)

`c021-pkg2-bound-display-contracts-r4` applies cleanly on top of finalized **Seq 20 (`c020-parta-r008-f1f59b8-r2`, `6c1a715ff`)**.
It lands all non-scene, non-`W6ListController` type and contract unifications from `partB` under **`armlink5-inline-branchnop-v6` + `anonymous-string-records-v1`** (**no linker-model transition**, **zero scene-class changes**, **zero parallel/dual scene models**, **zero moves**, **zero `config/names.json` edits**):

- **Complete remediation of ALL `codex-c021-r3` findings (`F01`, `F02`, `F03`) PLUS a full 22-slot `DisplayUpdateManager` (`+0x38`..`+0x8c`) producer/cleanup/updater audit catching two additional mismatches (`+0x54`, `+0x7c`):**
  - **`codex-c021-r3 F01` (`+0x5c` `component5c` / `func_001ad134` / `func_001ad288`):** Defined canonical `struct W6HandlePanel10` (`bits_per_word`, `word_count`, `masks[2]`, `struct SelectionCell *slots[10]`, matching the 4-byte slot allocations in `func_001acf28` and the offset-`0x10` layout in `func_0016f888`/`func_001725f4`) and declared `func_001ad288(struct W6HandlePanel10 *)` in `include/game/selection_collections.h` (both C and C++). Retired the private single-file shadow `struct W24BOffsetWidgetOwner` from `src/engine/layout/layout_resource_runtime_001ad288.c` onto `struct W6HandlePanel10 *` (`0` remaining occurrences of `W24BOffsetWidgetOwner` anywhere in `include/` or `src/`).
  - **`codex-c021-r3 F02` (`+0x74` `component74` / `func_001acebc` / `func_001aced0` & `W11jWidgetGroup` retirement):** Exposed canonical `struct SelectionCell`, `struct SelectionSet2`, and `func_001aced0(struct SelectionSet2 *)` to both C and C++ in `include/game/selection_collections.h`. Realigned `DisplayUpdateManager::component74`, `func_001acebc` (`include/game/functions.h`, `src/game/unsorted/scene_component_slot74_tick.c`), `func_00173408`, `func_00173e48` (`include/game/selection.h`), and `func_001729bc` (`include/game/w11_control.h`, `src/game/common/widget_group_clear_slots.c`, called on `[r4, #0x74]`) onto `struct SelectionSet2 *`. Realigned `func_001729e4` (`include/game/w11_control.h`, `src/game/common/widget_group_reset.c`, called on `[r4, #0x8c]`) onto `struct PairCollection *`. Completely retired the conflated shadow `struct W11jWidgetGroup` and `struct W11jGroupSlot` (`0` remaining occurrences anywhere in `include/` or `src/`).
  - **`codex-c021-r3 F03` (`+0x84` `component84` / `func_001b7c88` / `func_001b7cf8`):** Converted `ChoiceCollection` in `include/game/selection_collections.h` from a C++-only typedef to a genuine struct tag (`struct ChoiceCollection : HandleCollection<ChoiceDisplayHandle, 55> {};` in C++, `struct ChoiceCollection;` in C) with `func_001b7cf8(struct ChoiceCollection *)` declared in both C and C++ (explicit template arguments in `src/checkpoint11/func_001b6904.cpp`). Realigned `DisplayUpdateManager::component84` and `func_001b7c88` (`include/game/functions.h`, `src/game/question/question_ui_tick.c`) from `struct Screen *` onto `struct ChoiceCollection *`.
  - **Proactive 22-slot audit catches (`+0x54` and `+0x7c`):**
    - **`+0x54` (`component54` / `func_0015eb90` / `func_0015eba4`):** Realigned `DisplayUpdateManager::component54` and `func_0015eb90` (`include/game/functions.h`, `src/game/unsorted/scene_component_slot54_tick.c`) from `struct Screen *` onto `struct WidgetController *`, matching cleanup `func_0015eba4` (`src/engine/layout/widget_controller_destroy.c`).
    - **`+0x7c` (`component7c` / `func_001b6098` / `func_001b63ec`):** Retired placeholder `struct Component001b6098` in `include/game/display_update.h` onto `struct W24ExtendedWidgetScreen`, matching cleanup `func_001b63ec` (`src/game/question/question_answer_frame_dtor.c`, `0` remaining occurrences of `Component001b6098`).
  - Verified direct ARMCC 5.04 compilation of both C and C++ 22-slot contract probes covering all reconciled slots (`+0x38`..`+0x8c`) passes with `0` warnings and `0` errors, and all 12 directly affected units byte-match cleanly.
- **Prior `c021` remediations retained from `r2`–`r3`:**
  - `func_001ebca0` receiver realigned from `ScreenResourceManager *` to `DisplayUpdateManager *`; `Component001b4310` → `AnimationState` (`+0x6c`), `Component001b4d58` → `SoundResourceCache` (`+0x80`), and `TransitionController` → `PairCollection` (`+0x8c`).
  - `src/models/func_001ddde4/item_accessors.c:7` reads `item->text.identifier` (zero OOB / ARMCC `#175`).
  - `include/game/text_writer.h` places `struct TextWriterState`, `struct TextBounds`, and `destroy_text_writer_copy(struct TextWriterState *)` outside `#ifdef __cplusplus` (zero ARMCC `#231`/`#147` on `src/engine/scene/helpers/destroy_text_writer_copy.c`).
  - Removed premature `pkg5` declarations (`func_001794e8`, `func_00177a84`, `func_001c16e8`, the five `tier4_*` helpers) and reverted premature `W11PositionCommand` edits; restored the two `[INFERENCE]` comments in `include/game/w11_control.h`; removed duplicate `func_0016de90` in `selection_collections.h`.
- **Core contract unifications landed:**
  - Embedded `BoundDisplayObject` (`0xc4` B) as exact prefix of `ResourceEvent` (`0xcc` B), eliminating `ResourceEvent`/`BoundDisplayObject` casts across callers while preserving all `ORIGINAL BUG:` annotations.
  - Retired `StyleOwner` onto `W8DisplaySet` (`func_001eade0.cpp` retains both `[INFERENCE]` comments).
  - Typed `func_0016de90` on `ScalarCollection *`; fixed `wchar_t *` on `func_00172008`/`func_0016bda4`/`func_001c3d14`.
  - Retired fragmented data/archive/widget views (`W11SingleState`, `DeferredRequest`, `OwnedElementListW22E`, `DecoderState`, `DeferredResourceList16/20`, `L041Dialog`, `WidgetActionState`, `W17PrimaryState/SecondaryState`, `W24TextScreen/Slot`, `MenuRowManager`, `Component001b4310`, `Component001b4d58`, `Component001b6098`, `TransitionController`, `W24BOffsetWidgetOwner`, `W11jWidgetGroup`, `W11jGroupSlot`, and non-list `Component001*` stubs) onto canonical types; replaced `func_00174480(&copy)` in `func_00134190.cpp` and `func_00216518.cpp` with concrete typed candidate-only R1 helper `src/engine/scene/helpers/destroy_text_writer_copy.c` (`0` credit, marked `[INFERENCE]` in helper and both callers).

## 1. Counts, Verification & Qualifications

- **Models:** Frozen `docs/GATES.md` **v1.22**; **`armlink5-inline-branchnop-v6`** + **`anonymous-string-records-v1`** (`model_transition_required: false`).
- **Net Phase 2 credit:** `+0` new functions (`+0 B`); **1** new helper-only R1 unit (`src/engine/scene/helpers/destroy_text_writer_copy.c`, `functions: []`).
  - Base (`seq 20: c020-parta-r008-f1f59b8-r2`): **2,883 functions / 338,704 B** (`30.24%`) across **2,806 units**.
  - Resulting (`seq 21`): **2,883 functions / 338,704 B** (`30.24%`) across **2,807 units**.
- **Touched files:** **29** revised headers (`include/game/*.h`), **92** modified existing source units (`75` pure C incl. 5 helper-only units `style_owner.c`, `item_accessors.c`, `transition_setters/transition_active.c`, `func_001a00f8/transition_active.c`, `func_001a2814/tu441_removed_helpers.c`; `17` C++ incl. `func_001a2814_tu.cpp` covering 2 credited functions and `func_001b6904.cpp` covering 3 credited functions), and **1** new pure-C helper-only unit (`src/engine/scene/helpers/destroy_text_writer_copy.c`).
- **Review-required footprint (`accept.new_functions`):** **120 functions** (`90` credited functions in the `92` modified existing source files plus `30` unchanged inherited Seq 20 R1 callers reopened conservatively by the `29` revised headers; `35` total `removed_review_callers` = `33` inherited incl. revised `func_001eade0`, `func_001a2814`, `func_001a3ee0` + `2` newly typed `destroy_text_writer_copy` callers `func_00134190` and `func_00216518`).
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
