# Known Issues — `c021-pkg2-bound-display-contracts-r3`

## Scope & Remediation Summary (`c021-pkg2-bound-display-contracts-r2` → `r3`)

`c021-pkg2-bound-display-contracts-r3` applies cleanly on top of finalized **Seq 20 (`c020-parta-r008-f1f59b8-r2`, `6c1a715ff`)**.
It lands all non-scene, non-`W6ListController` type and contract unifications from `partB` under **`armlink5-inline-branchnop-v6` + `anonymous-string-records-v1`** (**no linker-model transition**, **zero scene-class changes**, **zero parallel/dual scene models**, **zero moves**, **zero `config/names.json` edits**):

- **Complete remediation of ALL `codex-c021-r2` findings (`F01`, `F02`, `F03`, `F04`):**
  - **`codex-c021-r2 F01` (`func_001ebca0` receiver type):** Realigned `include/game/screen.h:467`, `src/checkpoint10/func_001ebca0_canonical.cpp:10`, and `include/game/display_update.h:31` from `ScreenResourceManager *` to `DisplayUpdateManager *`, matching `func_001ebb14` and `func_001eb95c` called on the same receiver by `func_001eb7a4`. Verified direct ARMCC 5.04 compile (`probe_update_receiver.cpp`) passes with 0 errors and `func_001ebca0` matches byte-exact (`0x104/0x104`).
  - **`codex-c021-r2 F02` (`DisplayUpdateManager` published component slots `+0x6c`, `+0x80`, `+0x8c` & `TransitionController` retirement):**
    - Retired `struct Component001b4310` → `struct AnimationState` (`component6c`, `func_001b4310`) and `struct Component001b4d58` → `struct SoundResourceCache` (`component80`, `func_001b4d58`) in `include/game/display_update.h`, matching producers `func_00167284()` and `func_001b48c8()`.
    - Completely retired duplicate `struct TransitionController` onto canonical `0x44`-byte `struct PairCollection` (`include/game/selection_collections.h`, matching producer `func_001b6400()`) across `include/game/display_update.h`, `include/game/transition_controller.h`, `include/game/training_screen.h`, `include/game/menu_controller.h`, `src/engine/scene/transition_controller_start.c`, `src/engine/scene/transition_controller_set_paused.c`, `src/models/transition_setters/transition_active.c`, `src/models/func_001a00f8/transition_active.c`, `src/models/func_001a2814/tu441_removed_helpers.c`, and `src/models/func_001a2814/func_001a2814_tu.cpp` (0 remaining occurrences of `TransitionController`, `Component001b4310`, or `Component001b4d58` anywhere in `include/` or `src/`). Verified direct ARMCC 5.04 compile (`probe_component_publish.cpp`) passes with 0 errors and all affected units/R1 callers match byte-exact.
  - **`codex-c021-r2 F03` (empty counted-loop codegen-shape qualification):** Documented explicitly in §2 below for all **11** revised empty-counted-loop units.
  - **`codex-c021-r2 F04` (inherited `sdk` profile provenance):** Documented explicitly in §3 below for all **6** inherited `sdk`-profiled revised units (zero profile changes or new credit).
- **Prior `c021` remediations retained from `r2`:**
  - `src/models/func_001ddde4/item_accessors.c:7` reads `item->text.identifier` (zero OOB / ARMCC `#175`).
  - `include/game/text_writer.h` places `struct TextWriterState`, `struct TextBounds`, and `destroy_text_writer_copy(struct TextWriterState *)` outside `#ifdef __cplusplus` (zero ARMCC `#231`/`#147` on `src/engine/scene/helpers/destroy_text_writer_copy.c`).
  - Removed premature `pkg5` declarations (`func_001794e8`, `func_00177a84`, `func_001c16e8`, the five `tier4_*` helpers) and reverted premature `W11PositionCommand` edits; restored the two `[INFERENCE]` comments in `include/game/w11_control.h`; removed duplicate `func_0016de90` in `selection_collections.h`.
- **Core contract unifications landed:**
  - Embedded `BoundDisplayObject` (`0xc4` B) as exact prefix of `ResourceEvent` (`0xcc` B), eliminating `ResourceEvent`/`BoundDisplayObject` casts across callers while preserving all `ORIGINAL BUG:` annotations.
  - Retired `StyleOwner` onto `W8DisplaySet` (`func_001eade0.cpp` retains both `[INFERENCE]` comments).
  - Typed `func_0016de90` on `ScalarCollection *`; fixed `wchar_t *` on `func_00172008`/`func_0016bda4`/`func_001c3d14`.
  - Retired fragmented data/archive/widget views (`W11SingleState`, `DeferredRequest`, `OwnedElementListW22E`, `DecoderState`, `DeferredResourceList16/20`, `L041Dialog`, `WidgetActionState`, `W17PrimaryState/SecondaryState`, `W24TextScreen/Slot`, `MenuRowManager`, `Component001b4310`, `Component001b4d58`, `TransitionController`, and non-list `Component001*` stubs) onto canonical types; replaced `func_00174480(&copy)` in `func_00134190.cpp` and `func_00216518.cpp` with concrete typed candidate-only R1 helper `src/engine/scene/helpers/destroy_text_writer_copy.c` (`0` credit, marked `[INFERENCE]` in helper and both callers).

## 1. Counts, Verification & Qualifications

- **Models:** Frozen `docs/GATES.md` **v1.22**; **`armlink5-inline-branchnop-v6`** + **`anonymous-string-records-v1`** (`model_transition_required: false`).
- **Net Phase 2 credit:** `+0` new functions (`+0 B`); **1** new helper-only R1 unit (`src/engine/scene/helpers/destroy_text_writer_copy.c`, `functions: []`).
  - Base (`seq 20: c020-parta-r008-f1f59b8-r2`): **2,883 functions / 338,704 B** (`30.24%`) across **2,806 units**.
  - Resulting (`seq 21`): **2,883 functions / 338,704 B** (`30.24%`) across **2,807 units**.
- **Touched files:** **29** revised headers (`include/game/*.h`), **88** modified existing source units (`72` pure C incl. 5 helper-only units `style_owner.c`, `item_accessors.c`, `transition_setters/transition_active.c`, `func_001a00f8/transition_active.c`, `func_001a2814/tu441_removed_helpers.c`; `16` C++ incl. `func_001a2814_tu.cpp` covering 2 credited functions), and **1** new pure-C helper-only unit (`src/engine/scene/helpers/destroy_text_writer_copy.c`).
- **Review-required footprint (`accept.new_functions`):** **114 functions** (`84` credited functions in the `88` modified existing source files plus `30` unchanged inherited Seq 20 R1 callers reopened conservatively by the `29` revised headers; `35` total `removed_review_callers` = `33` inherited incl. revised `func_001eade0`, `func_001a2814`, `func_001a3ee0` + `2` newly typed `destroy_text_writer_copy` callers `func_00134190` and `func_00216518`).
- **Zero vtable / RTTI emissions:** `readelf -Ws` confirms **0 defined `_ZTV`, `_ZTI`, or `_ZTS` symbols** across all compiled objects.
- **`tools/interfaces.py check --allow-unchecked-cpp`:** `0` disagreements, `0` policy warnings, `0` non-C++ unchecked.
- **`tools/argcheck.py`:** `0` new/changed `(function, kind, registers, site)` tuples relative to finalized Seq 20 (`accept/c020-parta-r008-f1f59b8-r2/matches.json`). Pre-existing unchanged Seq 1–20 candidates outside this checkpoint's review scope remain inherited baseline qualifications.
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
