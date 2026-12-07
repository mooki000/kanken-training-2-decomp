# Known Issues — `c027-atomic-scene-v20-r6`

## Resolution of ALL `c027-atomic-scene-v20-r5` Review Findings (`codex-c027-r5-a` F01–F06 & `codex-c027-r5-b` F01–F05)

`c027-atomic-scene-v20-r6` supersedes `c027-atomic-scene-v20-r5` on top of finalized **Seq 24 (`c025-w4-zero-hdr-r4`, `4fadb1ae2`)** after resolving every blocker, major, and minor finding from `codex-c027-r5-a` and `codex-c027-r5-b`:

- **Resolved `codex-c027-r5-a F01` (Retiring `TrainingWidget`/`WidgetBinding`/`AlignmentHandle`/`PackedTextState`/`W19AlignmentState` onto canonical `BoundDisplayObject`/`DisplayBinding`/`DisplayPaneLink`/`DisplayPane`):**
  - Unified `DisplayPane` (`include/game/screen.h`: `+0xb6 text_alignment`, `+0xfc alignment`, `+0xfe dirty`, `+0x13c material`, zero field overlap) and retired `PackedTextState`, `W19AlignmentState`, `AlignmentHandle`, `WidgetBinding`, and `TrainingWidget` completely (`0` struct definitions or type uses across `src/` and `include/`).
  - Updated all 7 consumers (`alignment_vertical-r15.cpp`, `display_alignment_get_bounds.c`, `display_alignment_set_param_a.c`, `display_alignment_set_param_b.c`, `display_set_text_alignment_vertical.c`, `message_layout_select_index.c`, and moved `src/checkpoint11/text_alignment_horizontal-r9.c` -> `src/engine/layout/display_set_text_alignment_horizontal.c` onto `game` profile, `0x34/0x34` exact match). Verified ARMCC layout probes in both C and C++.
- **Resolved `codex-c027-r5-b F01` (Isolated `match.py` closure for `func_001dfcb0`, `func_00169018`, `func_001e5d38`):**
  - Split `r41279_item_identifier` into `src/models/func_001ddde4/item_identifier.c` (leaving `r41279_item_category` in `src/models/func_001ddde4/item_accessors.c`) and split `w19_item_value` into `src/models/func_001730ec/item_value.c` (leaving `w19_item_category` in `src/models/func_001730ec/item_accessors.c`). Every one of the 36 R1 callers now passes isolated `tools/match.py` with its exact accepted companion translation unit(s).
- **Resolved `codex-c027-r5-a F02` & `codex-c027-r5-b F02` (Explicit `[INFERENCE]` provenance for `func_001e8810` `inline_nop` destructor rewrites):**
  - Added explicit `[INFERENCE] callee identity: inlined by armlink` provenance comments in `src/engine/layout/layout_resource_runtime_001e8810.cpp`, `include/game/list_controller.h` (`~W6ListVec2()`), and `include/game/input.h` (`~InputRectangle()`), replaced circular "directly witnessed" wording in `config/names.json`, and documented all three `inline_nop` sites (`+0x74`, `+0xc8`, `+0xd4` -> `0x0018f7f0`) below.
- **Resolved `codex-c027-r5-b F04` (`THIRD_PARTY.md` status accuracy):**
  - Updated the three stale "unaccepted" paragraphs for `src/checkpoint10/collect-r2/func_001cff58.cpp`, `src/checkpoint10/native/pane_uniform_commands.cpp`, and `src/checkpoint12/intake-r22/final_func_00153ebc/func_00153ebc.cpp` to accurately record their accepted status in finalized Seq 24 while keeping all upstream license/attribution notices intact.
- **Resolved `codex-c027-r5-a F03–F05` & `codex-c027-r5-b F03` (Exact inventory & complete R1/U1 owner tables):**
  - Updated exact unit counts (`2,898` total units: `2,066` checked C + `832` waived C++), added `func_001af00c` (`src/game/record/record_mountain_set_marker.c`) and `func_001e981c` (`src/game/common/list_item_show_text.c` negative `saved_frame` index) to the preserved-bug inventory, and included the complete 36-row R1 caller/helper table and 21-row U1 direct-owner table below.

---

## 1. Counts, Verification & Frozen Compiler Profiles

- **Models:** Frozen `docs/GATES.md` **v1.22**; **`armlink5-inline-branchnop-v6` -> `armlink5-inline-branchnop-v20`** + **`anonymous-string-records-v1`** (`model_transition_required: true`, `u1_stage: per-unit-direct-before-aggregation`).
- **Net Phase 2 credit:** **+18** newly matched functions / **+3,632 B** (`+0.32%`) across **21** net new units (`18` credited + `3` helper-only R1 units: `src/engine/scene/helpers/release_deferred_lists.c`, `src/models/func_001ddde4/item_identifier.c`, `src/models/func_001730ec/item_value.c`), **67** atomic moves (`67` legacy files removed: `42` `wave16` scene wrappers + `21` scene moves + `1` `layout_resource_runtime_001e8810.c -> .cpp` + `3` game-profile moves `func_001bdb70.c -> scene_17_ability_detour_step.c`, `func_0016e798.cpp -> character_panel_set_indicator.cpp`, `text_alignment_horizontal-r9.c -> display_set_text_alignment_horizontal.c`), **`2,898` total ledger units** (`2,066` checked C units + `832` waived C++ units, `0` interface disagreements), **`21` U1 destructor owners (`ScreenResourceManager` + `20` concrete scene classes; Scene 12 `QuestionChoiceScene` D1 `func_00162f9c` remains uncompiled original-image code, so `20/21` concrete scenes)**, `38` revised/added headers, **`234` directly touched ledger sources (`225` credited sources + `9` helper-only sources)**, `46` obsolete uncredited `src/checkpoint10/` scene drafts deleted, `config/names.json` (`2` removed, `183` added, net `+181`), and `THIRD_PARTY.md` status updates.
  - Base (`seq 24: c025-w4-zero-hdr-r4`, `4fadb1ae2`): **2,956 functions / 352,108 B** (`31.44%`) across **2,877 units**.
  - Resulting (`seq 25`): **2,974 functions / 355,740 B** (`31.76%`) across **2,898 units**.
- **Frozen compiler profiles (`config/compiler_profiles.json`) across all `234` directly touched ledger sources (`225` credited + `9` helper-only):**
  - `234` `game` (`100%`): `ARMCC 5.04 b82` (`--cpu=MPCore --fpmode=fast --apcs=/interwork --arm --split_sections --signed_chars -O3 -Otime`) — zero non-game profiles remain on any new or revised unit in this checkpoint.
- **Zero vtable / RTTI symbols:** `readelf -sW` confirms **0 defined `_ZTV`, `_ZTI`, or `_ZTS` symbols** across all compiled objects.
- **Interface audits (`tools/interfaces.py`):**
  - **Checkpoint-ledger audit** (`tools/interfaces.py check --allow-unchecked-cpp --matches accept/c027-atomic-scene-v20-r6/matches.json`): **exit `0`** (`2,898` units, `2,066` checked C units, `0` disagreements, `0` policy warnings, `0` non-C++ unchecked, `832` C++ waived).
  - **Unqualified all-source audit** (`tools/interfaces.py check --allow-unchecked-cpp`): **exit `1`** solely due to `2` inherited, uncredited pre-existing C++ files (`src/checkpoint10/func_001c7760.cpp` and `src/checkpoint10/func_001c8a40.cpp`) containing `INTEGRATOR:` markers (`0` disagreements, `0` policy warnings).
- **`tools/argcheck.py`:** **0 new/changed `(function, kind, registers, site)` tuples** relative to finalized Seq 24 (`191` unchanged baseline tuples; `2` stale `func_00174480(void *)` baseline tuples at `0x001bb9a8`/`0x001c0e38` cleanly retired).
- **`tools/readability_report.py --check`:** **exit `0`**.

## 2. Explicit Dispatch Table Qualifications & Native-Form Impossibility Proof (`docs/rulings/2026-10-25-explicit-dispatch-tables.md`)

`ItemPageVTable` (`data_00223508` in `include/game/item_pages.h`) is the **sole** explicit dispatch table in scope across `c027-atomic-scene-v20-r6` (**0** scene vtables remain in explicit-table form; **0** native C++ `virtual ~ItemPage()` declaration coexists with it):

- **Table evidence:** Original data at `0x00223508` consists of 2 words: `[0x00000000, 0x0015f890]` (`null_entry` + `void (*destroy)(struct ItemPage *)`), immediately preceded by its 8-byte Itanium/ARM EABI header `[0, 0]` at `0x00223500..0x00223507` and immediately followed by the next table's 8-byte ABI header at `0x00223510..0x00223517` (`data_00223518 - 8`). Original constructor `func_0015f84c` installs `data_00223508` at offset `+0x00` of `ItemPage`, and `func_0015f890` reinstalls `data_00223508` before calling `func_0015f5e4` and `func_0019dc1c`.
- **Reproducible native-C++ impossibility proof (verified under ARMCC 5.04 b82 `game` profile with `armlink5-inline-branchnop-v20`):**
  1. Because the original 8-byte table at `0x00223508` contains **only** the destructor pair (`D1` removed/null at slot 0, `D0` = `func_0015f890` at slot 1) and **no second virtual function**, defining `ItemPage::~ItemPage()` in native C++ makes `~ItemPage()` the class's **key function**.
  2. Compiling `ItemPage::~ItemPage() { func_0015f5e4(this); }` (with the full `0x20`-byte `ItemPage` layout) under `game` profile (`ARMCC 5.04 b82 -O3 -Otime`) unconditionally emits:
     - **Forbidden defined metadata sections:** `OBJECT GLOBAL _ZTV8ItemPage` (16 B), `OBJECT GLOBAL _ZTI8ItemPage` (8 B), `OBJECT GLOBAL _ZTS8ItemPage` (10 B), and `UND _ZTVN10__cxxabiv117__class_type_infoE`.
     - **Non-matching `D0` and unresolved `D1` in `_ZTV8ItemPage`:** `_ZN8ItemPageD0Ev` is only **`36` bytes** (emitting relocations to `func_0015f5e4`, `operator delete`, and `_ZTV8ItemPage`, with no `D1` relocation, whereas the target `func_0015f890` is `44` bytes = `40` B code + `4` B literal pool for `data_00223508` including the `completeTextResourceDestruction`/base-destruction tail), while the emitted `_ZTV8ItemPage` itself references the separate `32`-byte `_ZN8ItemPageD1Ev`, causing isolated `armlink5-inline-branchnop-v20` matching to refuse on unresolved `_ZN8ItemPageD1Ev` (because `D1` is absent/zeroed at slot 0 in the original ROM).
  3. `[INFERENCE]` Because no out-of-line non-destructor virtual method exists in `0x00223508` to suppress key-function vtable/RTTI emission, and single-TU ARMCC cannot reproduce the 44-byte `D0`-only target without defined `_ZTV`/`_ZTI`/`_ZTS` and unresolved `_ZN8ItemPageD1Ev`, `struct ItemPageVTable` stands in as the single canonical model for `data_00223508` under the 2026-10-25 ruling.
- **Credited units using `ItemPageVTable` (`2` units, both `QUALIFIED`):**
  1. `src/models/func_0015f890/func_0015f890.cpp` (`func_0015f890`): installs `&data_00223508` onto `page->vtable`, calls `func_0015f5e4(page)`, and passes `completeTextResourceDestruction(page)` (R1 removed helper in `src/models/func_0015f890/text_base_destruction.c`) to `func_0019dc1c`.
  2. `src/checkpoint10/func_00172f50.cpp` (`func_00172f50`): invokes `list->pages[i]->vtable->destroy(list->pages[i])` when releasing non-null `ItemPage` entries.


## 3. Other Qualifications, Preserved `ORIGINAL BUG:` Comments & Complete R1/U1/L1 Inventories

- **Reopened L1 Anonymous-String-Records Owner (`anonymous-string-records-v1`, `docs/GATES.md` L1):**
  - `func_00203a68` (`src/game/question/descriptors_question_prompts.cpp`) is conservatively reopened under the selected `anonymous-string-records-v1` model; its 49-record witnessed literal-pool span matches identically across both fresh full receipts (`49` mappings). `[INFERENCE]` Original pool extent, historical string-record ordering/ownership, and standalone original-source linkage remain unproved.
- **Inferred `inline_nop` destructor rewrites in `func_001e8810` (`src/engine/layout/layout_resource_runtime_001e8810.cpp`):**
  - `[INFERENCE]` `delete hit_bounds` (`+0x74`, `InputRectangle::~InputRectangle()`) and implicit member destruction of `current_position` (`+0xc8`) and `base_position` (`+0xd4`, `W6ListVec2::~W6ListVec2()`) emit three calls bound to existing 4-byte `BX LR` image function `func_0018f7f0` (`0x0018f7f0`) rewritten via `inline_nop` under `armlink5-inline-branchnop-v20`. The erased original NOP bytes do not independently establish those historical C++ destructor identities or calls.
- **Empty counted loop code-generation qualification (`1` revised unit):**
  - `src/game/unsorted/scene_component_slot54_tick.c` (`func_0015eb90`) retains its inherited empty counted loop returning `24` (`docs/known-issues-r002-rehome-c-clean-r4.md`); replacing the loop with straight-line `return 24;` changes ARMCC code generation and mismatches. No other directly touched unit in `c027-atomic-scene-v20-r6` contains an empty counted-loop codegen shape.
- **ARMCC Compiler-Extension Intrinsics (`docs/rulings/2026-10-17-armcc-extensions.md`):** **0** directly touched units use `__svc`, CP15 named registers, barrier intrinsics, `#pragma`, or `__asm` (`__forceinline` / `__inline` retained where required for exact codegen).
- **Null display-object forwarding `ORIGINAL BUG:` comments (`6` list/choice units):** `src/engine/layout/animation_owner_set_child_text.c` (`func_00171d40`), `src/game/question/question_screen_apply_label_anim.c` (`func_001b7c9c`), `src/game/common/list_controller_select.cpp` (`func_001e8934`), `src/game/common/list_apply_name_table.c` (`func_001e89e8`), `src/game/common/list_item_show_text.c` (`func_001e981c`), and `src/game/common/ui_item_input_update.c` (`func_001e9af8`) document that a null display object can be forwarded through `func_0017a968` to `func_00195900` without a guard (`[INFERENCE]` gameplay reachability unproved).
- **Documented preserved `ORIGINAL BUG:` cases in revised units (`c027`–`c027-r6`):**
  - `src/game/common/list_item_show_text.c` (`func_001e981c`): unchecked negative `saved_frame` lower bound before `item->table->names[item->saved_frame]` (in addition to null display-object forwarding).
  - `src/game/common/ui_item_input_update.c` (`func_001e9af8`): unchecked negative `saved_frame` lower bound before `item->table->names[item->saved_frame]` (in addition to null display-object forwarding).
  - `src/checkpoint10/collect-r2/func_0017a71c.cpp` (`func_0017a71c`): unchecked `bss_0024445c[index]`.
  - `src/models/func_001a2814/func_001a2814_tu.cpp` (`func_001a2814`): uninitialized/stale `x`/`y` when `func_00179030` encounters a null child.
  - `src/game/exam/exam_grade_option_update.c` (`func_00163488`): unchecked shift `1U << selected`.
  - `src/wave15/func_0016c9f0.c` (`func_0016c9f0`): negative `page` yields negative `index`, passing signed upper-bound checks before `screen->indices[index]`.
  - `src/game/dictionary/idiom_dict_selection_display.c` (`func_0016cb00`): unchecked `item_index < 0` and uncapped `item_count > 495` before `controller->indices[item_index]`.
  - `src/game/question/question_choice_compute_page.c` (`func_00178e9c`): unchecked null `page` returned by `func_0017a4e8` before `page->count` on `step < 0`.
  - `src/game/record/record_mountain_set_progress.c` (`func_001af154`): `screen->slots[3]` passed to `widget_display` before null check on the slot pointer.
  - `src/game/record/record_mountain_set_marker.c` (`func_001af00c`): `screen->slots[4]` dereferenced via `widget_display` without a slot-pointer null check, and `ratio` is not clamped to the 11-entry `data_00237ef0` mountain table.
- **Other preserved `ORIGINAL BUG:` comments:** Retained across `animation_owner_set_child_position.c`, `choice_panel_select_mode_slot.c`, `func_0015f5e4.cpp`, `func_0017a9b4.cpp`, `menu_modes.cpp`, `selection_screen_mode_switch.c`, `name_edit_update_cursor.c`, `question_choice_load_prompt.c`, `question_handwriting_load_prompt.c`, `question_format_alternate_text.c`, `question_format_primary_text.c`, `scene_01_enter_impl.cpp`, `scene_14_dtor.cpp`, `dev_stub05_scene_enter.cpp`, `dev_stub20_scene_enter.cpp`, `training_item_category_step.c`, `func_001ddde4.c`, `training_initialize_grouped_reset.cpp`, `func_00169018.c`, `func_001601bc.c`, and `func_00160298.c` (`[INFERENCE]` gameplay reachability unproved).
- **Over-broad `[INFERENCE]` component slots (`c021-r5`):** `ScreenResourceManager::navigation` (`+0x60`) and `ScreenResourceManager::progress` (`+0x70`) retain the documented over-broad `[INFERENCE]` `struct Screen *` view (`+0x70` narrowed cleanly in `deliv-b`).
- **Pre-existing C++ inline member helpers:** `src/checkpoint10/func_0016e1d0.cpp` (`ChoiceDisplayHandle::set_active`), `src/wave10/func_0016e3e0.cpp` (`WidgetSlot::set_active`), and `src/engine/layout/layout_resource_runtime_001e8810.cpp` (`W6ListItem::~W6ListItem`, `W6ListItem::operator delete`, `InputRectangle::operator delete`) retain single-TU inline member definitions.

### Complete R1 Caller & Companion Helper Inventory (`36` Callers)

All `36` R1 callers retain `[INFERENCE]` removed-callee identity provenance qualifications (`removed_review_callers`):

| Function | Caller Source | Companion Helper Source(s) |
|---|---|---|
| `func_0010be58` | `src/models/func_0010be58/func_0010be58.c` | `src/models/func_0010be58/result_failure_bits.c` |
| `func_00112628` | `src/models/linear_buffer/func_00112628.c` | `src/models/linear_buffer/linear_buffer_allocator.c` |
| `func_00112b5c` | `src/models/linear_buffer/func_00112b5c.c` | `src/models/linear_buffer/linear_buffer_allocator.c` |
| `func_001131d4` | `src/models/linear_buffer/func_001131d4.c` | `src/models/linear_buffer/linear_buffer_allocator.c` |
| `func_00134190` | `src/wave20/func_00134190.cpp` | `src/engine/scene/helpers/destroy_text_writer_copy.c` |
| `func_0013f06c` | `src/models/func_0013f06c/func_0013f06c_unbound.cpp` | `src/models/func_0013f06c/frame_heap_unbound_hooks.c` |
| `func_0015f890` | `src/models/func_0015f890/func_0015f890.cpp` | `src/models/func_0015f890/text_base_destruction.c` |
| `func_00167284` | `src/wave19/func_00167284.c` | `src/models/object_registration/animation_state.c` |
| `func_00168d14` | `src/models/func_00168d14/func_00168d14.c` | `src/models/func_00168d14/character_panel_minimum.c` |
| `func_00169018` | `src/models2/training_visibility/func_00169018.c` | `src/models/func_001ddde4/item_accessors.c` |
| `func_0016e270` | `src/wave12/func_0016e270.cpp` | `src/models/object_registration/prompt_manager.c` |
| `func_00172e00` | `src/models/func_00172e00/transition-qualified-removed.cpp` | `src/models/func_00172e00/transition-C-setter.c` |
| `func_00173078` | `src/checkpoint12/intake-r29/final_func_00173078/func_00173078.cpp` | `src/checkpoint12/intake-r29/final_func_00173078/item_page_kind.c` |
| `func_001730ec` | `src/models/func_001730ec/func_001730ec_removed.c` | `src/models/func_001730ec/item_accessors.c`, `src/models/func_001730ec/item_value.c` |
| `func_00176e24` | `src/engine/scene/scene_release_components.c` | `src/engine/scene/helpers/release_deferred_lists.c` |
| `func_001819f4` | `src/wave18/func_001819f4.c` | `src/models/object_registration/drawing_input.c` |
| `func_00185bfc` | `src/wave7/func_00185bfc.c` | `src/models/object_registration/stream_manager.c` |
| `func_00185d1c` | `src/wave4/func_00185d1c.c` | `src/models/object_registration/object_manager.c` |
| `func_001916e8` | `src/wave7/func_001916e8.c` | `src/models/object_registration/stream_manager.c` |
| `func_001a00f8` | `src/models/func_001a00f8/func_001a00f8.c` | `src/models/func_001a00f8/transition_active.c` |
| `func_001a2814` | `src/models/func_001a2814/func_001a2814_tu.cpp` | `src/models/func_001a2814/tu441_removed_helpers.c` |
| `func_001a3ee0` | `src/models/func_001a2814/func_001a2814_tu.cpp` | `src/models/func_001a2814/tu441_removed_helpers.c` |
| `func_001a8048` | `src/models/transition_setters/func_001a8048_value_setter.c` | `src/models/transition_setters/transition_active.c` |
| `func_001b48c8` | `src/checkpoint10/func_001b48c8.c` | `src/models/object_registration/sound_resource_cache.c` |
| `func_001b8908` | `src/models/func_001b8908/func_001b8908_removed.cpp` | `src/models/func_001b8908/panel_accessors.c` |
| `func_001b9f18` | `src/models/func_001b9f18/func_001b9f18.cpp` | `src/models/func_001b9f18/drawing_state.c` |
| `func_001bd68c` | `src/models/func_001bd68c/func_001bd68c.cpp` | `src/models/func_001bd68c/drawing_state.c` |
| `func_001ddde4` | `src/models/func_001ddde4/func_001ddde4.c` | `src/models/func_001ddde4/item_accessors.c`, `src/models/func_001ddde4/item_identifier.c` |
| `func_001dfcb0` | `src/game/training/training_item_category_step.c` | `src/models/func_001ddde4/item_accessors.c` |
| `func_001e0afc` | `src/models/func_001e0afc/training_initialize_grouped_reset.cpp` | `src/models/func_001e0afc/removed_initializers.c` |
| `func_001e5d38` | `src/models2/counted_resources/func_001e5d38.cpp` | `src/models/func_001730ec/item_accessors.c` |
| `func_001e6df8` | `src/game/common/item_page_set_populate.c` | `src/models/func_001e6df8/item_page_limit.c` |
| `func_001eade0` | `src/wave18/func_001eade0.cpp` | `src/models/object_registration/style_owner.c` |
| `func_001ed874` | `src/models/func_001ed874/func_001ed874.cpp` | `src/models/func_001ed874/category_initializers.c` |
| `func_001f580c` | `src/checkpoint10/func_001f580c_default.c` | `src/models/object_registration/resource_service_lock.c` |
| `func_00216518` | `src/wave20/func_00216518.cpp` | `src/engine/scene/helpers/destroy_text_writer_copy.c` |

### Complete U1 Direct Destructor Owner Inventory (`21` Owners)

All `21` direct U1 owners (`ScreenResourceManager` + `20/21` concrete scenes; Scene 12 `QuestionChoiceScene` D1 `func_00162f9c` remains uncompiled original-image code) carry independent direct-unit U1 witnesses in both full receipts:

| Direct Owner Source | Credited D1 Function | Removed D0 Symbol | Bound Primary VTable |
|---|---|---|---|
| `src/engine/scene/scene_base_dtor.cpp` | `func_00174480` | `_ZN21ScreenResourceManagerD0Ev` | `_ZTV21ScreenResourceManager` |
| `src/game/scenes/scene_00_dtor.cpp` | `func_001e3ec8` | `_ZN16TitleSplashSceneD0Ev` | `_ZTV16TitleSplashScene` |
| `src/game/scenes/scene_01_dtor.cpp` | `func_001e8738` | `_ZN16TitleScreenSceneD0Ev` | `_ZTV16TitleScreenScene` |
| `src/game/scenes/scene_02_dtor.cpp` | `func_001bb8e4` | `_ZN15UserSelectSceneD0Ev` | `_ZTV15UserSelectScene` |
| `src/game/scenes/scene_03_dtor.cpp` | `func_001c0d54` | `_ZN14UserSetupSceneD0Ev` | `_ZTV14UserSetupScene` |
| `src/game/scenes/scene_04_dtor.cpp` | `func_001b3280` | `_ZN13MainMenuSceneD0Ev` | `_ZTV13MainMenuScene` |
| `src/game/scenes/scene_05_dtor.cpp` | `func_001ec14c` | `_ZN14DevStub05SceneD0Ev` | `_ZTV14DevStub05Scene` |
| `src/game/scenes/scene_06_dtor.cpp` | `func_001b72b8` | `_ZN12CreditsSceneD0Ev` | `_ZTV12CreditsScene` |
| `src/game/scenes/scene_07_dtor.cpp` | `func_001a2a18` | `_ZN9ExamSceneD0Ev` | `_ZTV9ExamScene` |
| `src/game/scenes/scene_08_dtor.cpp` | `func_001ab540` | `_ZN13MyKankenSceneD0Ev` | `_ZTV13MyKankenScene` |
| `src/game/scenes/scene_09_dtor.cpp` | `func_001a7444` | `_ZN13TrainingSceneD0Ev` | `_ZTV13TrainingScene` |
| `src/game/scenes/scene_10_dtor.cpp` | `func_001acbb4` | `_ZN17AbilityIntroSceneD0Ev` | `_ZTV17AbilityIntroScene` |
| `src/game/scenes/scene_11_dtor.cpp` | `func_001e3294` | `_ZN24QuestionHandwritingSceneD0Ev` | `_ZTV24QuestionHandwritingScene` |
| `src/game/scenes/scene_13_dtor.cpp` | `func_001ef7b4` | `_ZN11RecordSceneD0Ev` | `_ZTV11RecordScene` |
| `src/game/scenes/scene_14_dtor.cpp` | `func_001e567c` | `_ZN13NameEditSceneD0Ev` | `_ZTV13NameEditScene` |
| `src/game/scenes/scene_15_dtor.cpp` | `func_001ba1f8` | `_ZN20KanjiDictionarySceneD0Ev` | `_ZTV20KanjiDictionaryScene` |
| `src/game/scenes/scene_16_dtor.cpp` | `func_001bd968` | `_ZN20IdiomDictionarySceneD0Ev` | `_ZTV20IdiomDictionaryScene` |
| `src/game/scenes/scene_17_dtor.cpp` | `func_001be128` | `_ZN18AbilityDetourSceneD0Ev` | `_ZTV18AbilityDetourScene` |
| `src/game/scenes/scene_18_dtor.cpp` | `func_001e7470` | `_ZN14DevStub18SceneD0Ev` | `_ZTV14DevStub18Scene` |
| `src/game/scenes/scene_19_dtor.cpp` | `func_001e7c70` | `_ZN14DevStub19SceneD0Ev` | `_ZTV14DevStub19Scene` |
| `src/game/scenes/scene_20_dtor.cpp` | `func_001e7fdc` | `_ZN14DevStub20SceneD0Ev` | `_ZTV14DevStub20Scene` |
