# Known Issues — `c021-pkg2-bound-display-contracts`

## Scope & Summary

`c021-pkg2-bound-display-contracts` applies cleanly on top of finalized **Seq 20 (`c020-parta-r008-f1f59b8-r2`, `6c1a715ff`)**.
It lands all non-scene, non-`W6ListController` type and contract unifications from `partB` under **`armlink5-inline-branchnop-v6` + `anonymous-string-records-v1`** (**no linker-model transition**, **zero scene-class changes**, **zero parallel/dual scene models**, **zero moves**, **zero `config/names.json` edits**):

- **Embedded `BoundDisplayObject` inside `ResourceEvent`:** `BoundDisplayObject` (`0xc4` B) is embedded as the exact prefix of `ResourceEvent` (`0xcc` B); `PendingDisplayUpdate::object` and `W8DisplayHandle::object` become `ResourceEvent *`; all `ResourceEvent`/`BoundDisplayObject` casts are eliminated (including Seq 19's `widget_slot_set_position.c`, preserving its `ORIGINAL BUG:` comment, and `widget_slot_set_active.c`, preserving `#include "game/widget_slots.h"`, plus `screen_set_four_slots_active.c` and `screen_slot_enable_and_label.cpp`).
- **`StyleOwner` retirement → `W8DisplaySet`:** `StyleOwner` is completely retired; `func_001eade0.cpp` (preserving both `[INFERENCE]` comments from Seq 20), `style_owner.c`, `style_owner_tick.c`, and `scene_func_001eaed8.c` all use unified `W8DisplaySet`.
- **`ScalarCollection` (`func_0016de90`):** `src/sdk2/func_0016de90.cpp` is typed on `ScalarCollection *` in `include/game/selection_collections.h`.
- **`wchar_t *` fixes:** `func_00172008` (`include/game/notification.h`, preserving Seq 19's `NotificationGradeSummary grade_summaries[12]`) returns `wchar_t *`; `func_0016bda4` and `func_001c3d14` take `const wchar_t *`.
- **Non-scene data/archive/widget contracts & concrete R1 helper:** Retires `W11SingleState`, `DeferredRequest`, `OwnedElementListW22E`, `DecoderState`, `DeferredResourceList16/20`, `L041Dialog`, `WidgetActionState`, `W17PrimaryState/SecondaryState`, `W24TextScreen/Slot`, `MenuRowManager`, and non-list `Component001*` stubs onto unified `W11TextResource`, `PackedRecordSet`, `RecordSet`, `W11jItemController`, `W11ControlScreen`, `W19SelectionPanel`, `ScalarCollection`, `W11jVisualOwner`, `W11jWidgetGroup`, `R41169OptionalPanel`, and `W6HandlePanel10`; replaces `func_00174480(&copy)` in `src/wave20/func_00134190.cpp` and `src/wave20/func_00216518.cpp` with concrete typed candidate-only R1 helper `src/engine/scene/helpers/destroy_text_writer_copy.c` (`destroy_text_writer_copy(struct TextWriterState *)`, `0` function credit, marked `[INFERENCE]` in both helper and both callers).

## Counts, Verification & Qualifications

- **Models:** Frozen `docs/GATES.md` **v1.22**; **`armlink5-inline-branchnop-v6`** + **`anonymous-string-records-v1`** (`model_transition_required: false`).
- **Net Phase 2 credit:** `+0` new functions (`+0 B`); **1** new helper-only R1 unit (`src/engine/scene/helpers/destroy_text_writer_copy.c`, `functions: []`).
  - Base (`seq 20: c020-parta-r008-f1f59b8-r2`): **2,883 functions / 338,704 B** (`30.24%`) across **2,806 units**.
  - Resulting (`seq 21`): **2,883 functions / 338,704 B** (`30.24%`) across **2,807 units**.
- **Touched files:** **27** revised headers (`include/game/*.h`), **81** modified existing source units (`66` pure C, `15` C++), and **1** new pure-C helper-only unit (`src/engine/scene/helpers/destroy_text_writer_copy.c`).
- **Review-required footprint (`accept.new_functions`):** **112 functions** (`80` credited functions in the `81` modified source files — `style_owner.c` is helper-only — plus `32` unchanged inherited Seq 20 R1 callers reopened conservatively by the `27` revised headers; `35` total `removed_review_callers` = `33` inherited + `2` newly typed `destroy_text_writer_copy` callers `func_00134190` and `func_00216518`).
- **Zero vtable / RTTI emissions:** `readelf -Ws` confirms **0 defined `_ZTV`, `_ZTI`, or `_ZTS` symbols** across all compiled objects.
- **`tools/interfaces.py check --allow-unchecked-cpp`:** `0` disagreements, `0` policy warnings, `0` non-C++ unchecked (all 15 modified C++ units manually cross-checked against shared headers).
- **`tools/argcheck.py`:** `0` new/changed `(function, kind, registers, site)` tuples relative to finalized Seq 20 (`accept/c020-parta-r008-f1f59b8-r2/matches.json`). Pre-existing unchanged Seq 1–20 candidates outside this checkpoint's review scope remain inherited baseline qualifications.
- **Preserved `ORIGINAL BUG:` comments (`8` comments across `8` modified units):** `src/checkpoint10/func_0017a9b4.cpp`, `src/checkpoint15/func_00174210.cpp`, `src/checkpoint15/func_001b6c90.cpp`, `src/engine/layout/display_set_set_position.c`, `src/engine/layout/display_set_set_scale.c`, `src/engine/layout/widget_slot_set_position.c`, `src/game/exam/exam_new_badge_init.c`, and `src/retries/func_0016dbc4.c` (plus all inherited `ORIGINAL BUG:` notes on reopened R1 callers `func_00169018`, `func_001ddde4`, `func_001dfcb0`, `func_001e0afc`).
