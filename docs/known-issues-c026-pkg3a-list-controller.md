# Known Issues — `c026-pkg3a-list-controller`

## Scope & Remediation Summary (Resolves ALL `codex-c024-a` & `codex-c024-b` Findings)

`c026-pkg3a-list-controller` (`pkg3a_list_controller_clean`) applies cleanly on top of finalized **Seq 24 (`c025-w4-zero-hdr-r4`, `4fadb1ae2`)** under **`armlink5-inline-branchnop-v6` + `anonymous-string-records-v1`** (`model_transition_required: false`, **0** `config/names.json` edits, **0** ledger moves):

1. **Resolves `codex-c024-a F01/F02` & `codex-c024-b F01` (Clean Separation from Scene Hierarchy):**
   - Contains **ONLY** the unified `W6ListController` / `W6ListGroup` / `W6ListItem` (`+2` newly matched functions / `+372 B`), `+0x84` `ChoiceCollection` unification, and `+0x7c` `CharacterPanel` unification (retiring `AnimationOwner`, `Animation`, `AnimationChild`, `MotionScreen`, `AnimatedWidget`, `InputOwner`, `InputGroup`, `InputItem`, `W22UiItem`, `W7dMenuControl`, `FlaggedEntry`, `Component001e9e7c`, and `W24ExtendedWidgetScreen`).
   - Leaves `include/game/deferred_callback.h`, `include/game/scene_dispatch.h`, `ScreenResourceManager`'s `W17SceneVTable` prefix, `src/models/func_00172e00/transition-qualified-removed.cpp`, and all **42** `src/wave16/func_001db610..1db944.cpp` dispatch wrappers **100% untouched** until the single atomic `CallbackTarget -> ScreenResourceManager -> Scene00..Scene20` cutover in `pkg4_atomic_scene_hierarchy_v20`.
2. **Resolves `codex-c024-a F03` (Zero `#223-D` Implicit Declarations):**
   - Exposes `extern int func_0015e31c(unsigned value, unsigned parameter);` to C outside `#ifdef __cplusplus` in `include/game/playback_screen.h` (matching provider `src/engine/audio/audio_worker_trigger_wrapper.c`).
   - `src/game/common/ui_item_input_update.c` and all other `44` directly touched units compile under ARMCC `--diag_error=147,175,231,338,223` with **0 errors and 0 `#223-D` warnings**.
3. **Resolves `codex-c024-a F04` & `codex-c024-b F02` (Zero Null-Member UB):**
   - Replaces `&item->object->base` with standard C99 §6.7.2.1 first-member pointer conversion `(struct DisplayObject *)item->object` (`offsetof(struct BoundDisplayObject, base) == 0`, verified by static assertion) across `src/game/common/list_apply_name_table.c`, `src/game/common/list_item_show_text.c`, and both call sites in `src/game/common/ui_item_input_update.c`, preserving the nullable pointer contract and byte-matching all three functions.
4. **Resolves `codex-c024-b F03` (Explicit Dispatch Table Audit & Documentation):**
   - Every unit in `accept.new_functions` (both directly touched and conservatively reopened R1 callers) was audited against `docs/rulings/2026-10-25-explicit-dispatch-tables.md`; the sole explicit-table unit in scope (`src/models/func_0015f890/func_0015f890.cpp`, `func_0015f890`) is documented in §2 below.
5. **Preservation of `c021-r5` Contracts & Zero `pkg5` Leakage:**
   - All `c021-r5` retired types (`DisplayUpdateManager`, `DisplayUpdateEntry4c/50`, `DisplayResource6c`, `TransitionController`, `W11jWidgetGroup`/`W11jGroupSlot`, `W24BOffsetWidgetOwner`, `StyleOwner`, and all 17 cleanup + 10 tick `Component001*` stubs) remain at **0 occurrences**.
   - Zero `pkg5` declarations (`tier4_*`, `initialize_user_geometry`, `release_choice_transient`, `func_001794e8`/`func_00177a84`/`func_001c16e8`) appear in `c026-pkg3a-list-controller`.

## 1. Counts, Verification & Frozen Compiler Profiles

- **Models:** Frozen `docs/GATES.md` **v1.22**; **`armlink5-inline-branchnop-v6`** + **`anonymous-string-records-v1`** (`model_transition_required: false`).
- **Net Phase 2 credit:** **+2** newly matched functions / **+372 B** (`func_001e89e8` in `src/game/common/list_apply_name_table.c`, `80 B`; `func_00179600` in `src/game/common/list_set_visible.cpp`, `292 B`) across **2** new units (`+42` revised existing units = `44` directly touched sources and `17` revised/added headers; `0` ledger moves).
  - Base (`seq 24: c025-w4-zero-hdr-r4`, `4fadb1ae2`): **2,956 functions / 352,108 B** (`31.44%`) across **2,877 units**.
  - Resulting (`seq 25`): **2,958 functions / 352,480 B** (`31.47%`) across **2,879 units**.
- **Review-required footprint (`accept.new_functions`):** **76 functions** (`45` directly touched + `31` unchanged R1 callers conservatively reopened by the `17` revised headers; **`removed_review_callers`: 35**).
- **Frozen compiler profiles (`config/compiler_profiles.json`) across the `44` directly touched sources:**
  - `44` `game`: `ARMCC 5.04 b82` (`--cpu=MPCore --fpmode=fast --apcs=/interwork --arm --split_sections --signed_chars -O3 -Otime`)
  - `0` `middleware`: `ARMCC 4.1 b791` (`--cpu=MPCore --fpmode=fast --apcs=/interwork --arm --split_sections --signed_chars -O3 -Otime`)
  - `0` `sdk`: `ARMCC 4.1 b791` (`--cpu=MPCore --fpmode=fast --apcs=/interwork --arm --split_sections --signed_chars -O2 -Otime`)
- **Zero vtable / RTTI symbols:** `readelf -sW` confirms **0 defined `_ZTV`, `_ZTI`, or `_ZTS` symbols** across all compiled objects.
- **Interface audits (`tools/interfaces.py`):**
  - **Checkpoint-ledger audit** (`tools/interfaces.py check --allow-unchecked-cpp --matches accept/c026-pkg3a-list-controller/matches.json`): **exit `0`** (`2,879` units, `2,071` checked C units, `0` disagreements, `0` policy warnings, `0` non-C++ unchecked, `808` C++ waived).
  - **Unqualified all-source audit** (`tools/interfaces.py check --allow-unchecked-cpp`): **exit `1`** solely due to `2` inherited, uncredited pre-existing C++ files (`src/checkpoint10/func_001c7760.cpp` and `src/checkpoint10/func_001c8a40.cpp`) containing `INTEGRATOR:` markers (`0` disagreements, `0` policy warnings).
- **`tools/argcheck.py`:** **0 new/changed `(function, kind, registers, site)` tuples** relative to finalized Seq 24 (`193` unchanged baseline tuples, including the 8 unchanged reopened registration-site `func_00215ec4` baseline warnings noted in `codex-c024-b F04` where `[INFERENCE]` `r1`/`r2` setup precedes the erased registration helper rather than the guard call).
- **`tools/readability_report.py --check`:** **exit `0`**.

## 2. Explicit Dispatch Table Qualifications (`docs/rulings/2026-10-25-explicit-dispatch-tables.md`)

- **`src/models/func_0015f890/func_0015f890.cpp` (`func_0015f890`, conservatively reopened unchanged R1 caller, QUALIFIED):**
  - Installs the explicit C dispatch table `data_00223508` (`const struct W22TextResourcesVTable` declared in `include/game/text_resources.h`: `null_entry` + `void (*destroy)(struct W22TextResources *)`) onto `resources->vtable`, alongside the armlink-removed R1 helper `completeTextResourceDestruction` (`src/models/func_0015f890/text_base_destruction.c`).
  - `[INFERENCE]` The explicit 8-byte table models the original address point (`data_00223508`, slot 1 pointing to `func_0015f890`, ending before the adjacent table ABI header at `data_00223518 - 8`); the exact historical C++ class identity and full original table extent are not recovered, and a native C++ virtual class form is not asserted here.
- **No other directly touched or reopened unit in `c026-pkg3a-list-controller`** defines, installs, or calls through an explicit dispatch table.

## 3. Other Qualifications, Preserved `ORIGINAL BUG:` Comments & Scope Notes

- **ARMCC Compiler-Extension Intrinsics (`docs/rulings/2026-10-17-armcc-extensions.md`):** **0** directly touched units use `__svc`, CP15 named registers, barrier intrinsics, `#pragma`, or `__asm` (`2` revised C units retain ARMCC `__forceinline`: `src/engine/layout/animation_owner_update_element.c`, `src/game/question/question_screen_clear_selections.c`).
- **Preserved `ORIGINAL BUG:` comments (`4` directly touched units):** Retained in `src/engine/layout/animation_owner_set_child_position.c`, `src/game/common/list_item_show_text.c`, `src/game/question/question_choice_load_prompt.c`, and `src/game/question/question_handwriting_load_prompt.c` (`[INFERENCE]` gameplay reachability unproved).
- **Inherited unchanged `CallbackTarget` casts in reopened R1 callers (deferred atomically to `pkg4_atomic_scene_hierarchy_v20`):** `func_00172e00`, `func_001bd68c` (only `AnimationOwner` casts removed here; its pre-existing `CallbackTarget` line is unchanged), `func_001e0afc`, and `func_001ed874` retain their inherited Seq 10–24 `CallbackTarget` casts because `include/game/deferred_callback.h` and `include/game/scene_dispatch.h` are intentionally untouched in `pkg3a`. All four casts are eliminated atomically alongside the full scene hierarchy cutover in `pkg4_atomic_scene_hierarchy_v20`.
- **Inherited `ScreenResourceManager` qualifications (`c021-r5`):** Slots `+0x60` (`component08`) and `+0x70` (`component12`) retain over-broad `[INFERENCE]` `struct Screen *` views; slots `+0x58` (`Component001af424`) and `+0x78` (`Component001ad7a0`) retain opaque tags until `pkg4_atomic_scene_hierarchy_v20` retires them onto `W6Selector` and `MessageLayout`.
- **Boundary scope note (`codex-c024-a F05`):** `src/engine/layout/layout_resource_runtime_001e8810.c` (`func_001e8810`, untouched in `pkg3a`) retains its pre-existing local `struct W24CollectionScreen` / `W24CollectionElement` teardown model; `pkg3a` does not claim exhaustive unification across that untouched registration boundary.
- **R1 callers (`35`):** All 35 existing Seq 24 R1 callers retain `[INFERENCE]` removed-callee identity provenance qualifications (`removed_review_callers`).
- **Pre-existing C++ inline member helper:** `src/checkpoint10/func_0016e1d0.cpp` retains its single-TU `inline void ChoiceDisplayHandle::set_active(int enabled)` (upgraded from `WidgetSlot::set_active` alongside `ChoiceCollection` unification).
- **Empty counted loops:** **0** directly touched units in `c026-pkg3a-list-controller` contain empty counted-loop codegen shapes.
