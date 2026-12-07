# Known Issues — `c027-atomic-scene-v20-r5`

## Resolution of ALL `c027-atomic-scene-v20-r4` Review Findings (`codex-c027-r4-a` F01–F06 & `codex-c027-r4-b` F01–F02)

`c027-atomic-scene-v20-r5` supersedes `c027-atomic-scene-v20-r4` on top of finalized **Seq 24 (`c025-w4-zero-hdr-r4`, `4fadb1ae2`)** after resolving every finding from `codex-c027-r4-a` and `codex-c027-r4-b`:

- **Resolved `codex-c027-r4-a F01` (Unified `W6DisplayCollection` across C and C++):**
  - Moved `struct W6DisplayCollection` (`struct ResourceEvent **objects[1];` at `+0x18`) outside `#ifdef __cplusplus` in `include/game/display_groups.h`, retiring the local C duplicate in `src/engine/layout/display_collection_set_active.c`.
  - `func_001c2b9c` now reads `struct ResourceEvent **objects = collection->objects[0]` and passes `&object->bound.base` (`struct DisplayObject *`) after the null check, establishing one real cross-unit pointer-array type shared by `func_001c2b9c`, `func_001c29ac`, and `func_001c2b84`.
- **Resolved `codex-c027-r4-a F02` (Unified `MenuItem` C and C++ object model):**
  - Replaced the split C `struct TextTable text;` vs C++ flattened `MenuItem` layout in `include/game/text.h` with one canonical `struct MenuItem` (`sizeof == 0x238` in both C and C++) containing `#ifdef __cplusplus virtual ~MenuItem(); #else const void *vtable; #endif` at `+0x00` followed by identical member fields (`identifier`, `reserved10`, `kind`, `hint_id`, `action_first`, `action_second`, and `struct TextEntryList tables[4]` at `+0x28..+0x237`, matching `func_001eb6bc`'s 4-iteration stride-`0x84` initializer).
  - Retired `struct TextTable`, `struct W8TextTable`, and `text_table_entries` completely; updated all 8 C consumers (`func_001791e0.c`, `text_table_lookup-r9.c`, `func_001eb694.c`, `question_item_alt_text_count.c`, `question_item_get_link_text.c`, `question_item_get_metrics.c`, `item_accessors.c`, `question_choice_load_prompt.c`, `question_handwriting_load_prompt.c`). Verified identical ARMCC C and C++ compilation probes on every member and offset.
- **Resolved `codex-c027-r4-a F03` (`game` profile for `func_001bdb70` and `func_0016e798`):**
  - Moved `src/checkpoint10/func_001bdb70.c` -> `src/game/scenes/scene_17_ability_detour_step.c` (removing `__forceinline` on `static void set_mode` yields exact `0xc4/0xc4` byte match under `game`) and `src/checkpoint15/func_0016e798.cpp` -> `src/game/common/character_panel_set_indicator.cpp` (exact `0x48/0x48` byte match under `game`). All directly touched units in `c027-atomic-scene-v20-r5` now use the `game` profile.
- **Resolved `codex-c027-r4-a F04` & `codex-c027-r4-b F01` (Reopened L1 owner path):**
  - Corrected `func_00203a68`'s recorded source path to `src/game/question/descriptors_question_prompts.cpp` (49 witnessed literal mappings).
- **Resolved `codex-c027-r4-a F06` (`scene_11_dtor.cpp` single-TU `match.py` match):**
  - Retired `src/engine/scene/helpers/release_prompt_table.c` and `release_prompt_table` from `include/game/resource_runtime.h`; `src/game/scenes/scene_11_dtor.cpp` now calls the existing 4-byte `bx lr` image function `func_001acc18(scene->prompts)` (matching `src/engine/scene/scene_base_on_finish.cpp`'s documented `[INFERENCE] callee identity: inlined by armlink` convention). `match.py` now passes directly on `src/game/scenes/scene_11_dtor.cpp` as a single TU (`MATCH 0xec/0xec [armlink5-inline-branchnop-v20: 1 inline_nop]`, `REMOVED D0`).
- **Resolved `codex-c027-r4-b F02` (Zero alternate scene views across the tracked source tree):**
  - Removed `src/checkpoint10/func_001e7564.c` (`SceneTransitionSelection`) along with 45 other obsolete, uncredited `src/checkpoint10/` scene constructor/destructor/exit drafts (`46` dead uncredited files total), leaving zero alternate scene struct definitions anywhere in tracked `src/` or `include/`.
- **Note on `codex-c027-r4-a F05` (`argcheck.py` inherited warnings):**
  - `c027-atomic-scene-v20-r5` introduces **0** new `argcheck.py` warning tuples compared with finalized Seq 24 (`4fadb1ae2`); reviewers comparing against baseline should use an isolated Seq 24 (`4fadb1ae2`) snapshot to avoid parse errors on the 66 moved/removed source paths.

---

## Scope & Atomic Cutover Summary (Resolves ALL `c024`, `c026`, `c027`, and `c027-r3` Review Findings)

`c027-atomic-scene-v20-r5` supersedes `c027-atomic-scene-v20-r3` on top of finalized **Seq 24 (`c025-w4-zero-hdr-r4`, `4fadb1ae2`)** after resolving every blocker, major, and minor finding raised by independent blind reviews `codex-c027-r3-a` and `codex-c027-r3-b`:

- **Resolved `codex-c027-r3-a F01` & `codex-c027-r3-b F05` (Native C++ `W6ListItem` teardown in `func_001e8810`):**
  - Converted `src/engine/layout/layout_resource_runtime_001e8810.c` -> `src/engine/layout/layout_resource_runtime_001e8810.cpp` (`moves`: `66`), defining `struct W6ListVec2` (`~W6ListVec2()`) for `base_position` (`+0x1c`) and `current_position` (`+0x24`), `InputRectangle::~InputRectangle()` / `operator delete`, and `W6ListItem::~W6ListItem()` / `operator delete`, with `_ZN10W6ListVec2D1Ev` and `_ZN14InputRectangleD1Ev` bound to `0x0018f7f0` in `config/names.json`.
  - Eliminated all inter-subobject `char *` / `offsetof` pointer subtraction completely (`delete state->items[i];` natively reproduces all 292 bytes of `func_001e8810` with **0** `_ZTV`/`_ZTI`/`_ZTS` definitions).
- **Resolved `codex-c027-r3-b F01` (Retiring `FlagDisplayObject` / `DisplayFlagSlot` onto `BoundDisplayObject` / `DisplayBinding`):**
  - Added `unsigned int flags;` at `+0x04` inside `struct DisplayBinding` (`include/game/screen.h`, replacing `unsigned char reserved00[8]` with `unsigned int reserved00; unsigned int flags;`, zero overlap with `float value` at `+0x08`).
  - Deleted `struct DisplayFlagSlot` and `struct FlagDisplayObject` completely (**0 occurrences across the entire repo**), unified `func_0015ea60` (`include/game/functions.h`, `src/engine/layout/display_update_flag_slot_ex.c`), `src/wave6/func_00195a08.c` (C99 §6.7.2.1 first-member conversion from `DisplayObject` base `+0x00` to its real enclosing `BoundDisplayObject`), and `src/game/record/record_mountain_set_progress.c` (`func_001af154`) onto canonical `BoundDisplayObject` / `DisplayBinding`.
- **Resolved `codex-c027-r3-a F02`, `codex-c027-r3-b F02/F03` (Preserved `ORIGINAL BUG:` comments):**
  - `src/wave15/func_0016c9f0.c` (`func_0016c9f0`): negative `page` yields negative `index`, passing both signed upper-bound checks before `screen->indices[index]`.
  - `src/game/dictionary/idiom_dict_selection_display.c` (`func_0016cb00`): `item_index` is not checked for `< 0` and `item_count` is not capped at the 495-element extent of `controller->indices`.
  - `src/game/question/question_choice_compute_page.c` (`func_00178e9c`): `page` returned by `func_0017a4e8` is not null-checked before `page->count` on `step < 0`.
  - `src/game/record/record_mountain_set_progress.c` (`func_001af154`): `screen->slots[3]` is dereferenced by `widget_display` before any null check on the slot pointer itself.
- **Resolved `codex-c027-r3-a F03/F04` & `codex-c027-r3-b F04/F06` (Doc & qualification accuracy):**
  - Accurately states **`21` U1 destructor owners (`ScreenResourceManager` + `20/21` concrete scene classes; Scene 12 `QuestionChoiceScene::~QuestionChoiceScene` `func_00162f9c` remains original-image code)** in §1 below.
  - Explicitly records the reopened L1 owner **`func_00203a68`** and its 49-record witnessed-span qualification in §3 below.
  - Explicitly records the inherited empty counted-loop codegen qualification in **`src/game/unsorted/scene_component_slot54_tick.c`** (`func_0015eb90`, `1` revised unit) in §3 below.

This checkpoint performs the **100% ATOMIC combined list-controller + native C++ scene hierarchy cutover (`CallbackTarget -> ScreenResourceManager -> Scene00..Scene20`)** alongside the single linker-model transition **`armlink5-inline-branchnop-v6` -> `armlink5-inline-branchnop-v20`** (`u1_stage: per-unit-direct-before-aggregation`, `anonymous-string-records-v1`), retiring all remaining duplicate/legacy scene, list, panel, flag-display, and `widget_slots()` views with **0** non-derived `CallbackTarget` casts, **0** `#223-D` implicit declarations, **0** dual explicit/native vtable models, and **0** `wchar_t *` -> `unsigned short *` casts.

## 1. Counts, Verification & Frozen Compiler Profiles

- **Models:** Frozen `docs/GATES.md` **v1.22**; **`armlink5-inline-branchnop-v6` -> `armlink5-inline-branchnop-v20`** + **`anonymous-string-records-v1`** (`model_transition_required: true`, `u1_stage: per-unit-direct-before-aggregation`).
- **Net Phase 2 credit:** **+18** newly matched functions / **+3,632 B** (`+0.32%`) across **20** net new units (`18` credited + `2` helper-only R1 units `release_prompt_table.c`, `release_deferred_lists.c`), **64** atomic moves (`64` legacy files removed: `42` `wave16` scene wrappers + `21` scene moves + `1` `layout_resource_runtime_001e8810.c -> .cpp`), **`21` U1 destructor owners (`ScreenResourceManager` + `20` concrete scene classes; Scene 12 `QuestionChoiceScene` D1 `func_00162f9c` remains uncompiled original-image code, so `20/21` concrete scenes)**, `36` revised/added headers, **`217` directly touched ledger sources (`211` credited sources + `6` helper-only sources)**, and `config/names.json` (`2` removed, `183` added, net `+181`), plus `THIRD_PARTY.md` line 19 acceptance-status update (`src/models/func_0013f06c/func_0013f06c_unbound.cpp`).
  - Base (`seq 24: c025-w4-zero-hdr-r4`, `4fadb1ae2`): **2,956 functions / 352,108 B** (`31.44%`) across **2,877 units**.
  - Resulting (`seq 25`): **2,974 functions / 355,740 B** (`31.76%`) across **2,897 units**.
- **Frozen compiler profiles (`config/compiler_profiles.json`) across all `217` directly touched ledger sources (`211` credited + `6` helper-only):**
  - `215` `game`: `ARMCC 5.04 b82` (`--cpu=MPCore --fpmode=fast --apcs=/interwork --arm --split_sections --signed_chars -O3 -Otime`)
  - `1` `middleware`: `ARMCC 4.1 b791` (`--cpu=MPCore --fpmode=fast --apcs=/interwork --arm --split_sections --signed_chars -O3 -Otime`) — `1` unchanged inherited profile (`src/checkpoint10/func_001bdb70.c`)
  - `1` `sdk`: `ARMCC 4.1 b791` (`--cpu=MPCore --fpmode=fast --apcs=/interwork --arm --split_sections --signed_chars -O2 -Otime` `[INFERENCE]`) — `1` unchanged inherited profile (`src/checkpoint15/func_0016e798.cpp`; `[INFERENCE]` profile match is not standalone proof of SDK archive provenance)
- **Zero vtable / RTTI symbols:** `readelf -sW` confirms **0 defined `_ZTV`, `_ZTI`, or `_ZTS` symbols** across all compiled objects.
- **Interface audits (`tools/interfaces.py`):**
  - **Checkpoint-ledger audit** (`tools/interfaces.py check --allow-unchecked-cpp --matches accept/c027-atomic-scene-v20-r5/matches.json`): **exit `0`** (`2,897` units, `2,065` checked C units, `0` disagreements, `0` policy warnings, `0` non-C++ unchecked, `832` C++ waived).
  - **Unqualified all-source audit** (`tools/interfaces.py check --allow-unchecked-cpp`): **exit `1`** solely due to `2` inherited, uncredited pre-existing C++ files (`src/checkpoint10/func_001c7760.cpp` and `src/checkpoint10/func_001c8a40.cpp`) containing `INTEGRATOR:` markers (`0` disagreements, `0` policy warnings).
- **`tools/argcheck.py`:** **0 new/changed `(function, kind, registers, site)` tuples** relative to finalized Seq 24 (`191` unchanged baseline tuples; `2` stale `func_00174480(void *)` baseline tuples at `0x001bb9a8`/`0x001c0e38` cleanly retired).
- **`tools/readability_report.py --check`:** **exit `0`**.

## 2. Explicit Dispatch Table Qualifications & Native-Form Impossibility Proof (`docs/rulings/2026-10-25-explicit-dispatch-tables.md`)

`ItemPageVTable` (`data_00223508` in `include/game/item_pages.h`) is the **sole** explicit dispatch table in scope across `c027-atomic-scene-v20-r5` (**0** scene vtables remain in explicit-table form; **0** native C++ `virtual ~ItemPage()` declaration coexists with it):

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

## 3. Other Qualifications, Preserved `ORIGINAL BUG:` Comments & Scope Notes

- **Reopened L1 Anonymous-String-Records Owner (`anonymous-string-records-v1`, `docs/GATES.md` L1):**
  - `func_00203a68` (`src/game/question/descriptors_question_prompts.cpp`) is conservatively reopened under the selected `anonymous-string-records-v1` model; its 49-record witnessed literal-pool span matches identically across both fresh full receipts (`49` mappings). `[INFERENCE]` Original pool extent, historical string-record ordering/ownership, and standalone original-source linkage remain unproved.
- **Empty counted loop code-generation qualification (`1` revised unit):**
  - `src/game/unsorted/scene_component_slot54_tick.c` (`func_0015eb90`) retains its inherited empty counted loop returning `24` (`docs/known-issues-r002-rehome-c-clean-r4.md`); replacing the loop with straight-line `return 24;` changes ARMCC code generation and mismatches. No other directly touched unit in `c027-atomic-scene-v20-r5` contains an empty counted-loop codegen shape.
- **ARMCC Compiler-Extension Intrinsics (`docs/rulings/2026-10-17-armcc-extensions.md`):** **0** directly touched units use `__svc`, CP15 named registers, barrier intrinsics, `#pragma`, or `__asm` (`__forceinline` / `__inline` retained where required for exact codegen).
- **Null display-object forwarding `ORIGINAL BUG:` comments (`6` list/choice units):** `src/engine/layout/animation_owner_set_child_text.c` (`func_00171d40`), `src/game/question/question_screen_apply_label_anim.c` (`func_001b7c9c`), `src/game/common/list_controller_select.cpp` (`func_001e8934`), `src/game/common/list_apply_name_table.c` (`func_001e89e8`), `src/game/common/list_item_show_text.c` (`func_001e981c`), and `src/game/common/ui_item_input_update.c` (`func_001e9af8`) document that a null display object can be forwarded through `func_0017a968` to `func_00195900` without a guard (`[INFERENCE]` gameplay reachability unproved).
- **Documented preserved `ORIGINAL BUG:` cases in revised units (`c027` + `c027-r3`):**
  - `src/game/common/ui_item_input_update.c` (`func_001e9af8`): unchecked negative `saved_frame` lower bound before `item->table->names[item->saved_frame]`.
  - `src/checkpoint10/collect-r2/func_0017a71c.cpp` (`func_0017a71c`): unchecked `bss_0024445c[index]`.
  - `src/models/func_001a2814/func_001a2814_tu.cpp` (`func_001a2814`): uninitialized/stale `x`/`y` when `func_00179030` encounters a null child.
  - `src/game/exam/exam_grade_option_update.c` (`func_00163488`): unchecked shift `1U << selected`.
  - `src/wave15/func_0016c9f0.c` (`func_0016c9f0`): negative `page` yields negative `index`, passing signed upper-bound checks before `screen->indices[index]`.
  - `src/game/dictionary/idiom_dict_selection_display.c` (`func_0016cb00`): unchecked `item_index < 0` and uncapped `item_count > 495` before `controller->indices[item_index]`.
  - `src/game/question/question_choice_compute_page.c` (`func_00178e9c`): unchecked null `page` returned by `func_0017a4e8` before `page->count` on `step < 0`.
  - `src/game/record/record_mountain_set_progress.c` (`func_001af154`): `screen->slots[3]` passed to `widget_display` before null check on the slot pointer.
- **Other preserved `ORIGINAL BUG:` comments:** Retained across `animation_owner_set_child_position.c`, `choice_panel_select_mode_slot.c`, `func_0015f5e4.cpp`, `func_0017a9b4.cpp`, `menu_modes.cpp`, `selection_screen_mode_switch.c`, `name_edit_update_cursor.c`, `question_choice_load_prompt.c`, `question_handwriting_load_prompt.c`, `question_format_alternate_text.c`, `question_format_primary_text.c`, `scene_01_enter_impl.cpp`, `scene_14_dtor.cpp`, `dev_stub05_scene_enter.cpp`, `dev_stub20_scene_enter.cpp`, `training_item_category_step.c`, `func_001ddde4.c`, `training_initialize_grouped_reset.cpp`, `func_00169018.c`, `func_001601bc.c`, and `func_00160298.c` (`[INFERENCE]` gameplay reachability unproved).
- **Over-broad `[INFERENCE]` component slots (`c021-r5`):** `ScreenResourceManager::navigation` (`+0x60`) and `ScreenResourceManager::progress` (`+0x70`) retain the documented over-broad `[INFERENCE]` `struct Screen *` view (`+0x70` narrowed cleanly in `deliv-b`).
- **R1 callers (`37`):** All `37` R1 callers (35 existing Seq 24 + `scene_11_dtor.cpp` + `scene_release_components.c`) retain `[INFERENCE]` removed-callee identity provenance qualifications (`removed_review_callers`).
- **Pre-existing C++ inline member helpers:** `src/checkpoint10/func_0016e1d0.cpp` (`ChoiceDisplayHandle::set_active`), `src/wave10/func_0016e3e0.cpp` (`WidgetSlot::set_active`), and `src/engine/layout/layout_resource_runtime_001e8810.cpp` (`W6ListItem::~W6ListItem`, `W6ListItem::operator delete`, `InputRectangle::operator delete`) retain single-TU inline member definitions.
