# Known Issues — `c028-pkg5-scene-controllers-r5`

## Resolution of ALL `c028-pkg5-scene-controllers-r4` Review Findings (`codex-c028-r4-a`: PASS `0` findings; `codex-c028-r4-b`: F01–F03)

- **Resolved `codex-c028-r4-b F01` (`func_001c20d0` C/C++ prototype alignment):** Moved `struct W18DisplayCollection` outside `#ifdef __cplusplus` in `include/game/display_groups.h`, declared `func_001c20d0(struct W18DisplayCollection *collection)` in shared C/C++ linkage, and updated `src/game/ability/ability_icons_load.c` to take `struct W18DisplayCollection *collection`.
- **Resolved `codex-c028-r4-b F02` (`func_001c2020` & `func_00170fc4` receiver contracts):** Updated `src/game/ability/ability_icons_prepare.c` (`func_001c2020`) and `src/game/ability/ability_icons_set_anim.c` (`func_00170fc4`) to take `struct W18DisplayCollection *` from `include/game/display_groups.h`, matching `include/game/scene_lifecycle.h` and all Scene 10/17 callers with zero cross-unit type mismatches (verified via ARMCC dual-header C++ probe).
- **Resolved `codex-c028-r4-b F03` (`func_001c2280` `W11jCalendar` -> `W6DisplayCollection`):** Added `int year; int month; int day;` (`+0x0c..+0x17`, zero overlap with `objects[1]` at `+0x18`) inside canonical `struct W6DisplayCollection` in `include/game/display_groups.h`, retired the local `struct W11jCalendar` duplicate in `src/game/menu/menu_calendar_set_date.c`, and aligned `func_001c2280` onto `struct W6DisplayCollection *`.

---

## Scope & Summary

`c028-pkg5-scene-controllers-r5` applies cleanly on finalized **Seq 25 (`c027-atomic-scene-v20-r6`, `6743f0df7`)** under the already-live **`armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`** models (**ZERO model transition**, **ZERO new U1 destructors**, **ZERO `config/names.json` changes**).

- **Net Phase 2 credit:** **+79** newly matched functions / **+24,912 B** (`+2.22%`, advancing live progress from `2,974 / 4,545` `355,740 B` `31.76%` to **`3,053 / 4,545` `67.17%`, `380,652 / 1,120,082 B` `33.98%`**).
- **Ledger counts:** **`2,986`** total units (`2,082` checked C + `904` waived C++, `+88` net new units = `90` candidate units minus `2` moved legacy units).
- **Directly touched ledger sources (`98` total = `88` credited + `10` helper-only):**
  - **100% `game` profile (`98/98`):** `ARMCC 5.04 b82` (`--cpu=MPCore --fpmode=fast --apcs=/interwork --arm --split_sections --signed_chars -O3 -Otime`).
  - **2 game-profile moves (`moves`: `2`):** `src/checkpoint10/func_00177a84.cpp` -> `src/game/common/item_controller_set_component_flag.cpp` (`game`) and `src/checkpoint10/func_001794e8.cpp` -> `src/game/common/character_panel_set_slot7.c` (`game`, C).
  - **`8` revised existing units:** `src/wave17/func_001c16e8.cpp`, `src/models/func_001ed874/category_initializers.c`, `src/models/func_001ddde4/func_001ddde4.c`, `src/game/training/training_item_category_step.c`, `src/game/ability/ability_icons_load.c`, `src/game/ability/ability_icons_prepare.c`, `src/game/ability/ability_icons_set_anim.c`, and `src/game/menu/menu_calendar_set_date.c`.
- **Revised/added headers (`7`):**
- `include/game/character_panel.h`
- `include/game/display_groups.h`
- `include/game/item_pages.h`
- `include/game/prompt.h`
- `include/game/resource_runtime.h`
- `include/game/scene_parameters.h`
- `include/game/w11_control.h`

## Explicit Dispatch-Table Qualification (`docs/rulings/2026-10-25-explicit-dispatch-tables.md`)

- **Reopened table installer `func_0015f890` (`src/models/func_0015f890/func_0015f890.cpp`):** Reopened conservatively via `include/game/item_pages.h` / R1 dependency closure; installs the explicit `ItemPageVTable` (`data_00223508`, null/VFE cell + `func_0015f890`) onto `ItemPage`.
- **Native-C++ impossibility proof (verified in Seq 25 `docs/known-issues-c027-atomic-scene-v20-r6.md` Section 2 & independently re-verified by `codex-c028-a`):** Under `ARMCC 5.04 b82` (`game`), defining `ItemPage::~ItemPage()` as a native virtual destructor with no second virtual function in the 8-byte `data_00223508` table to serve as an undefined key function unconditionally emits forbidden `_ZTV8ItemPage`/`_ZTI8ItemPage`/`_ZTS8ItemPage` definitions and splits into a 36-byte D0 + 32-byte D1 pair rather than the single 44-byte `func_0015f890`. Accordingly, `func_0015f890` retains its explicit `ItemPageVTable` qualification (`status: "QUALIFIED"`).

## Single-Symbol R1 Companion Helper Units (`9` new + `1` revised)

Every R1 helper-only unit in `c028-pkg5-scene-controllers-r5` defines exactly one removed callee so every caller passes isolated `tools/match.py` with its exact accepted companion translation unit(s):
- `src/engine/scene/helpers/init_user_geometry.c`
- `src/engine/scene/helpers/release_choice_transient.c`
- `src/game/common/item_page_count_accessor.c`
- `src/game/common/item_pageset_set_content.c`
- `src/game/common/menu_row_accessors.c`
- `src/game/common/panel_answer_id_setter.c`
- `src/game/common/question_hint_accessor.c`
- `src/models/func_001ed874/handle_panel_initializer.c`
- `src/models/func_001ed874/selector_initializer.c`
- `src/models/func_001ed874/category_initializers.c` (revised: retains only `initialize_category_panel`; `initialize_handle_panel` and `initialize_selector` moved to `handle_panel_initializer.c` and `selector_initializer.c`).

## Newly Credited Bound-Callee `inline_nop` Sites (`6` Callers)

All `6` newly credited callers invoking existing 4-byte `BX LR` image functions rewritten via `inline_nop` carry caller-visible `[INFERENCE]` callee-identity provenance comments (original erased NOP bytes do not independently establish historical callee identities):

| Function | Source | Bound `BX LR` Target(s) | Site Offset(s) |
|---|---|---|---|
| `func_00162f0c` | `src/game/scenes/scene_12_update.cpp` | `0x1acc18` | `0x54` |
| `func_001b6ec4` | `src/game/scenes/scene_06_enter.cpp` | `0x1ef884` | `0x74`, `0x114` |
| `func_001bdd78` | `src/game/scenes/scene_17_enter.cpp` | `0x1ef884` | `0x80`, `0x104`, `0x1a4`, `0x228` |
| `func_001e0a28` | `src/game/scenes/scene_11_exit_impl.cpp` | `0x1acc18` | `0x58` |
| `func_001e395c` | `src/game/scenes/scene_00_enter_impl.cpp` | `0x1ef884` | `0xb0`, `0x150` |
| `func_001e722c` | `src/game/scenes/scene_18_enter_impl.cpp` | `0x1ef884` | `0x74`, `0x114` |

## Complete R1 Caller & Companion Helper Inventory (`46` Callers)

All `46` R1 callers (new `c028` callers + 36 unchanged Seq 25 R1 callers conservatively reopened by `tools/accept.py`) carry `[INFERENCE]` removed-callee provenance qualifications (`status: "QUALIFIED"`):

| Function | Caller Source | Companion Helper Source(s) |
|---|---|---|
| `func_0010be58` | `src/models/func_0010be58/func_0010be58.c` | `src/models/func_0010be58/result_failure_bits.c` |
| `func_00112628` | `src/models/linear_buffer/func_00112628.c` | `src/models/linear_buffer/linear_buffer_allocator.c` |
| `func_00112b5c` | `src/models/linear_buffer/func_00112b5c.c` | `src/models/linear_buffer/linear_buffer_allocator.c` |
| `func_001131d4` | `src/models/linear_buffer/func_001131d4.c` | `src/models/linear_buffer/linear_buffer_allocator.c` |
| `func_00134190` | `src/wave20/func_00134190.cpp` | `src/engine/scene/helpers/destroy_text_writer_copy.c` |
| `func_0013f06c` | `src/models/func_0013f06c/func_0013f06c_unbound.cpp` | `src/models/func_0013f06c/frame_heap_unbound_hooks.c` |
| `func_0015f890` | `src/models/func_0015f890/func_0015f890.cpp` | `src/models/func_0015f890/text_base_destruction.c` |
| `func_0015f8f0` | `src/game/scenes/scene_12_question_setup.cpp` | `src/game/common/item_page_count_accessor.c`, `src/game/common/panel_answer_id_setter.c`, `src/models/func_001ddde4/item_identifier.c` |
| `func_00161650` | `src/game/scenes/scene_12_exit_impl.cpp` | `src/engine/scene/helpers/release_choice_transient.c` |
| `func_00167284` | `src/wave19/func_00167284.c` | `src/models/object_registration/animation_state.c` |
| `func_001686dc` | `src/game/scenes/scene_11_question_setup.cpp` | `src/game/common/item_page_count_accessor.c`, `src/game/common/panel_answer_id_setter.c`, `src/game/common/question_hint_accessor.c`, `src/models/func_001ddde4/item_identifier.c` |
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
| `func_001a8224` | `src/game/scenes/scene_08_init.cpp` | `src/models/func_001ed874/category_initializers.c`, `src/models/func_001ed874/handle_panel_initializer.c`, `src/models/func_001ed874/selector_initializer.c` |
| `func_001ab680` | `src/game/scenes/scene_10_flow.cpp` | `src/game/common/item_pageset_set_content.c` |
| `func_001ac040` | `src/game/scenes/scene_10_init.cpp` | `src/models/func_001ed874/category_initializers.c`, `src/models/func_001ed874/handle_panel_initializer.c`, `src/models/func_001ed874/selector_initializer.c` |
| `func_001b0978` | `src/game/scenes/scene_04_init.cpp` | `src/models/func_001ed874/category_initializers.c`, `src/models/func_001ed874/handle_panel_initializer.c` |
| `func_001b48c8` | `src/checkpoint10/func_001b48c8.c` | `src/models/object_registration/sound_resource_cache.c` |
| `func_001b8908` | `src/models/func_001b8908/func_001b8908_removed.cpp` | `src/models/func_001b8908/panel_accessors.c` |
| `func_001b9f18` | `src/models/func_001b9f18/func_001b9f18.cpp` | `src/models/func_001b9f18/drawing_state.c` |
| `func_001ba338` | `src/game/scenes/scene_02_init.cpp` | `src/engine/scene/helpers/init_user_geometry.c` |
| `func_001bbfc4` | `src/game/scenes/scene_16_detail_update.cpp` | `src/game/common/menu_row_accessors.c` |
| `func_001bd68c` | `src/models/func_001bd68c/func_001bd68c.cpp` | `src/models/func_001bd68c/drawing_state.c` |
| `func_001bdc7c` | `src/game/scenes/scene_17_init.cpp` | `src/models/func_001ed874/handle_panel_initializer.c`, `src/models/func_001ed874/selector_initializer.c` |
| `func_001ddde4` | `src/models/func_001ddde4/func_001ddde4.c` | `src/models/func_001ddde4/item_accessors.c`, `src/models/func_001ddde4/item_identifier.c` |
| `func_001dfcb0` | `src/game/training/training_item_category_step.c` | `src/models/func_001ddde4/item_accessors.c` |
| `func_001e0afc` | `src/models/func_001e0afc/training_initialize_grouped_reset.cpp` | `src/models/func_001e0afc/removed_initializers.c` |
| `func_001e5d38` | `src/models2/counted_resources/func_001e5d38.cpp` | `src/models/func_001730ec/item_accessors.c` |
| `func_001e6df8` | `src/game/common/item_page_set_populate.c` | `src/models/func_001e6df8/item_page_limit.c` |
| `func_001eade0` | `src/wave18/func_001eade0.cpp` | `src/models/object_registration/style_owner.c` |
| `func_001ed874` | `src/models/func_001ed874/func_001ed874.cpp` | `src/models/func_001ed874/category_initializers.c`, `src/models/func_001ed874/handle_panel_initializer.c`, `src/models/func_001ed874/selector_initializer.c` |
| `func_001f580c` | `src/checkpoint10/func_001f580c_default.c` | `src/models/object_registration/resource_service_lock.c` |
| `func_00216518` | `src/wave20/func_00216518.cpp` | `src/engine/scene/helpers/destroy_text_writer_copy.c` |

## Other Policy Checks & Complete Review-Scope Preserved `ORIGINAL BUG:` Inventory

- **ARMCC Compiler-Extension Intrinsics (`docs/rulings/2026-10-17-armcc-extensions.md`):** **0** directly touched units use `__svc`, CP15 named registers, barrier intrinsics, `#pragma`, or `__asm`.

### Directly Touched Sources with `ORIGINAL BUG:` Comments (`15` files)

- `src/game/ability/ability_icons_prepare.c` (`func_001c2020`): /* ORIGINAL BUG: table (bss_00290e98[index]) is not null-checked before; /* ORIGINAL BUG: handles is not null-checked before indexing handles[i]. */
- `src/game/ability/ability_icons_set_anim.c` (`func_00170fc4`): /* ORIGINAL BUG: index < 0, objects == NULL, and bss_00290e98[index] == NULL
- `src/game/scenes/scene_00_enter_impl.cpp` (`func_001e395c`): /* ORIGINAL BUG: failed allocations are forwarded as null parameters. */
- `src/game/scenes/scene_02_init.cpp` (`func_001ba338`): /* ORIGINAL BUG: x and y are uninitialized; func_00179030 returns without writing
- `src/game/scenes/scene_06_enter.cpp` (`func_001b6ec4`): /* ORIGINAL BUG: failed allocations (including W11PositionCommand) are forwarded as null parameters. */
- `src/game/scenes/scene_08_init.cpp` (`func_001a8224`): /* ORIGINAL BUG: data_0023ecf4 is allocated with a non-throwing tagged allocator at
- `src/game/scenes/scene_10_flow.cpp` (`func_001ab680`): /* ORIGINAL BUG: data_0023ecf4 is allocated with a non-throwing tagged allocator at
- `src/game/scenes/scene_11_lesson_update.cpp` (`func_001df028`): /* ORIGINAL BUG: data_0023ecf4 (allocated via non-throwing startup allocator) is passed; /* ORIGINAL BUG: missing page/item lookups reach unchecked metadata/text getters. */
- `src/game/scenes/scene_11_question_setup.cpp` (`func_001686dc`): /* ORIGINAL BUG: data_0023ecf4 (allocated via non-throwing startup allocator) is passed; /* ORIGINAL BUG: func_0017a4e8 may return null; page is passed unchecked to tier4_page_count. */; /* ORIGINAL BUG: page and item lookups are dereferenced unchecked. */
- `src/game/scenes/scene_12_question_setup.cpp` (`func_0015f8f0`): /* ORIGINAL BUG: data_0023ecf4 (allocated via non-throwing startup allocator) is passed; /* ORIGINAL BUG: func_0017a4e8 may return null; page is passed unchecked to tier4_page_count. */; /* ORIGINAL BUG: page and item lookups are dereferenced unchecked. */
- `src/game/scenes/scene_14_exit_impl.cpp` (`func_001e440c`): /* ORIGINAL BUG: input cleanup is repeated unconditionally, including for null. */
- `src/game/scenes/scene_17_enter.cpp` (`func_001bdd78`): /* ORIGINAL BUG: failed allocations (including W11PositionCommand) are forwarded as null parameters. */
- `src/game/scenes/scene_18_enter_impl.cpp` (`func_001e722c`): /* ORIGINAL BUG: failed allocations are forwarded as null parameters. */
- `src/game/training/training_item_category_step.c` (`func_001dfcb0`): /* ORIGINAL BUG: data_0023ecf4 (allocated via non-throwing startup allocator) is passed; /* ORIGINAL BUG: func_0017a4e8 may return NULL when the page table is empty or
- `src/models/func_001ddde4/func_001ddde4.c` (`func_001ddde4`): /* ORIGINAL BUG: data_0023ecf4 (allocated via non-throwing startup allocator) is passed; /* ORIGINAL BUG: the original dereferences page/item lookup results unchecked. */

### Unchanged Reopened Review-Required Sources with `ORIGINAL BUG:` Comments (`3` files; also documented in Seq 25 `docs/known-issues-c027-atomic-scene-v20-r6.md`)

- `src/models/func_001a2814/func_001a2814_tu.cpp` (`func_001a2814`, `func_001a3ee0`): /* ORIGINAL BUG: func_00179030 returns without writing x and y
- `src/models/func_001e0afc/training_initialize_grouped_reset.cpp` (`func_001e0afc`): * ORIGINAL BUG: passes data_0023ecf4 directly to TU924_page_count without
- `src/models2/training_visibility/func_00169018.c` (`func_00169018`): /* ORIGINAL BUG: func_0017a4e8 may return NULL for an empty or
