# Known Issues — `c024-pkg3-list-controller`

## Scope & Summary

`c024-pkg3-list-controller` applies cleanly on top of finalized **Seq 23 (`c023-zero-header-wave2-r5`, `44a7c479c`)** under **`armlink5-inline-branchnop-v6` + `anonymous-string-records-v1`** (`model_transition_required: false`, **0** `config/names.json` edits):

1. **Unified `W6ListController` / `W6ListGroup` / `W6ListItem` (`include/game/list_controller.h`):**
   - Completely retires `AnimationOwner`, `Animation`, `AnimationChild`, `MotionScreen`, `AnimatedWidget`, `InputOwner`, `InputGroup`, `InputItem`, `W22UiItem`, `W7dMenuControl`, `FlaggedEntry`, and `Component001e9e7c` (including `ScreenResourceManager::component03` at `+0x4c` and `func_001e9cdc` in `include/game/resource_runtime.h`).
   - Adds **+2 newly matched functions (+372 B):** `func_001e89e8` (`src/game/common/list_apply_name_table.c`, `80 B`, `game`) and `func_00179600` (`src/game/common/list_set_visible.cpp`, `292 B`, `game`).
2. **Atomic Retirement of `SceneObject` / `SceneDispatch` onto `CallbackTarget`:**
   - Completely removes `struct SceneObject` and `struct SceneDispatch` from `include/game/scene_dispatch.h`.
   - Upgrades `CallbackTarget` (`include/game/deferred_callback.h`) to its 9-slot virtual layout (`virtual ~CallbackTarget() {}`, `onEnter`, `onInit`, `callback4`, `onExit`, `onSubUpdate`, `slot07`, `onFinish`; non-pure in `c024`, keeping slot 4 named `callback4()` until `pkg4` so the five `wave19` scene-init units are not revised twice).
   - Moves all **42** `src/wave16/func_001db610..1db944.cpp` dispatch wrappers into their final `src/engine/scene/scene_NN_{enter,exit}.cpp` paths (`42` deleted legacy `src/wave16/` paths; `0` edits in `pkg4`).
3. **Preservation & Completion of `c021-r5` Unified `ScreenResourceManager` Contracts:**
   - Preserves 100% of `c021-r5` remediations: `DisplayUpdateManager`, `DisplayUpdateEntry4c/50`, `DisplayResource6c`, `TransitionController`, `W11jWidgetGroup`/`W11jGroupSlot`, `W24BOffsetWidgetOwner`, `StyleOwner`, and all 17 cleanup `Component001*` stubs remain permanently retired (`0` occurrences).
   - **Slot `+0x84` (`ChoiceCollection`) complete unification:** Extends `ChoiceCollection` (`include/game/selection_collections.h`, `0x1e8` B in both C and C++: 55 `ChoiceDisplayHandle *` entries + `selected@0xe8`, `count@0xec`, `mode@0xf0`, `labels@0x1e4`) and aligns all 7 `+0x84` operation units (`func_0016e1d0.cpp`, `question_screen_apply_label_anim.c`, `question_screen_apply_state.c`, `question_screen_clear_selections.c`, `question_screen_hide_all.c`, `question_screen_set_pair_state.c`, `question_screen_set_slot_offset.c`) plus `func_00168d14.c` onto `ChoiceCollection *`.
   - **Slot `+0x7c` (`CharacterPanel`) complete unification:** Retires opaque tag `W24ExtendedWidgetScreen` onto the complete `struct CharacterPanel` (`include/game/character_panel.h`) across `ScreenResourceManager::component15`, `func_001b5e44`, `func_001b6098`, and `src/game/question/question_answer_frame_dtor.c` (`func_001b63ec`).
   - **Zero `pkg5` leakage:** No `tier4_*`, `initialize_user_geometry`, `release_choice_transient`, or `func_001794e8`/`func_00177a84`/`func_001c16e8` header declarations appear in this checkpoint.

## 1. Counts, Verification & Qualifications

- **Models:** Frozen `docs/GATES.md` **v1.22**; **`armlink5-inline-branchnop-v6`** + **`anonymous-string-records-v1`** (`model_transition_required: false`).
- **Net Phase 2 credit:** **+2** new functions / **+372 B** (`+0.03%`) across **2** newly credited units (`+42` moved dispatch units replacing `42` deleted `src/wave16/` paths, `+43` revised existing units = `87` directly touched sources and `18` revised headers).
  - Base (`seq 23: c023-zero-header-wave2-r5`): **2,943 functions / 349,980 B** (`31.25%`) across **2,864 units**.
  - Resulting (`seq 24`): **2,945 functions / 350,352 B** (`31.28%`) across **2,866 units**.
- **Review-required footprint (`accept.new_functions`):** **118 functions** (`88` directly touched + `30` unchanged R1 callers conservatively reopened by the `18` revised headers; `35` `removed_review_callers`).
- **Frozen compiler profiles (`config/compiler_profiles.json`):** All **87** directly touched sources compile under `game` (`ARMCC 5.04 b82 -O3 -Otime`); `0` `middleware` (`ARMCC 4.1 b791 -O3 -Otime`) and `0` `sdk` (`ARMCC 4.1 b791 -O2 -Otime`) units are directly touched.
- **Zero vtable / RTTI definitions:** `readelf -sW` confirms **0 defined `_ZTV`, `_ZTI`, or `_ZTS` symbols** across all 87 compiled objects.
- **ARMCC Compiler-Extension Intrinsics (`docs/rulings/2026-10-17-armcc-extensions.md`):** **0** directly touched units use `__svc`, CP15 named registers, or ARMCC compiler intrinsics (`0` `__asm` uses).
- **Interface audits (`tools/interfaces.py`):**
  - **Checkpoint-ledger audit** (`tools/interfaces.py check --allow-unchecked-cpp --matches accept/c024-pkg3-list-controller/matches.json`): **exit `0`** (`2,866` units, `0` disagreements, `0` policy warnings, `0` non-C++ unchecked).
  - **Unqualified all-source audit** (`tools/interfaces.py check --allow-unchecked-cpp`): **exit `1`** solely due to `2` inherited, uncredited pre-existing C++ files (`src/checkpoint10/func_001c7760.cpp` and `src/checkpoint10/func_001c8a40.cpp`) containing `INTEGRATOR:` markers (`0` disagreements, `0` policy warnings).
- **`tools/argcheck.py`:** `0` new/changed `(function, kind, registers, site)` tuples relative to finalized Seq 23 (`193` unchanged baseline tuples).
- **`tools/readability_report.py --check`:** `exit 0`.

## 2. Qualifications & Preserved `ORIGINAL BUG:` Comments

- **Preserved `ORIGINAL BUG:` comments (`4` directly touched units):** Retained in `src/engine/layout/animation_owner_set_child_position.c`, `src/game/common/list_item_show_text.c`, `src/game/question/question_choice_load_prompt.c`, and `src/game/question/question_handwriting_load_prompt.c` (`[INFERENCE]` gameplay reachability unproved).
- **Inherited `ScreenResourceManager` qualifications (`c021-r5`):** Slots `+0x60` (`component08`) and `+0x70` (`component12`) retain over-broad `[INFERENCE]` `struct Screen *` views; slots `+0x58` (`Component001af424`) and `+0x78` (`Component001ad7a0`) retain opaque tags until `pkg4` retires them onto `W6Selector` and `MessageLayout`.
- **R1 callers (`35`):** All 35 existing R1 callers retain `[INFERENCE]` removed-callee identity provenance qualifications (`removed_review_callers`).
- **Pre-existing C++ inline member helper:** `src/checkpoint10/func_0016e1d0.cpp` retains its pre-existing `inline void ChoiceDisplayHandle::set_active(int enabled)` (upgraded from `WidgetSlot::set_active` alongside `ChoiceCollection` unification; sole definition for `ChoiceDisplayHandle::set_active`).
