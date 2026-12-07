# Known Issues — `c028-pkg5-scene-controllers`

## Scope & Summary

`c028-pkg5-scene-controllers` applies cleanly on finalized **Seq 25 (`c027-atomic-scene-v20-r6`, `6743f0df7`)** under the already-live **`armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`** models (**ZERO model transition**, **ZERO new U1 destructors**, **ZERO `config/names.json` changes**).

- **Net Phase 2 credit:** **+79** newly matched functions / **+24,912 B** (`+2.22%`, advancing live progress from `2,974 / 4,545` `355,740 B` `31.76%` to **`3,053 / 4,545` `67.17%`, `380,652 / 1,120,082 B` `33.98%`**).
- **Ledger counts:** **`2,986`** total units (`2,082` checked C + `904` waived C++, `+88` net new units = `90` candidate units minus `2` moved legacy units).
- **Directly touched ledger sources (`92` total = `82` credited + `10` helper-only):**
  - **100% `game` profile (`92/92`):** `ARMCC 5.04 b82` (`--cpu=MPCore --fpmode=fast --apcs=/interwork --arm --split_sections --signed_chars -O3 -Otime`).
  - **2 game-profile moves (`moves`: `2`):**
    - `src/checkpoint10/func_00177a84.cpp` (`sdk`) -> `src/game/common/item_controller_set_component_flag.cpp` (`game`, `func_00177a84`, aligned onto `struct W11jItemController *`).
    - `src/checkpoint10/func_001794e8.cpp` (`sdk`) -> `src/game/common/character_panel_set_slot7.c` (`game`, `func_001794e8`, converted to C and aligned onto `struct CharacterPanel *`).
  - **2 revised existing units:** `src/wave17/func_001c16e8.cpp` (`game`, `func_001c16e8`, aligned unused parameter onto `struct PromptManager *`) and `src/models/func_001ed874/category_initializers.c` (`game`, split into single-symbol companion units below).
- **Revised/added headers (`6`):**
- `include/game/character_panel.h`
- `include/game/item_pages.h`
- `include/game/prompt.h`
- `include/game/resource_runtime.h`
- `include/game/scene_parameters.h`
- `include/game/w11_control.h`

## Single-Symbol R1 Companion Helper Units (`9` new + `1` revised)

Every R1 helper-only unit in `c028-pkg5-scene-controllers` defines exactly one removed callee so every caller passes isolated `tools/match.py` with its exact accepted companion translation unit(s):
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

## Qualifications & Inferred Provenance

- **R1 removed helpers (`armlink5-inline-branchnop-v20`):** All new R1 callers in `c028-pkg5-scene-controllers` plus the 36 unchanged Seq 25 R1 callers conservatively reopened by `tools/accept.py` carry `[INFERENCE]` removed-callee provenance qualifications (`status: "QUALIFIED"`).
- **`inline_nop` empty-teardown site in `src/game/scenes/scene_11_exit_impl.cpp` (`func_001e0a28`):** Calls existing 4-byte `BX LR` image function `func_001acc18(scene->prompts)` with `[INFERENCE] callee identity: inlined by armlink; empty prompt-table teardown` (consistent with finalized `src/game/scenes/scene_11_dtor.cpp` and `src/engine/scene/scene_base_on_finish.cpp`).
- **ARMCC Compiler-Extension Intrinsics (`docs/rulings/2026-10-17-armcc-extensions.md`):** **0** directly touched units use `__svc`, CP15 named registers, barrier intrinsics, `#pragma`, or `__asm`.

## Preserved `ORIGINAL BUG:` Comments in Directly Touched Units (`8` files)

- `src/game/scenes/scene_00_enter_impl.cpp` (`func_001e395c`): /* ORIGINAL BUG: failed allocations are forwarded as null parameters. */
- `src/game/scenes/scene_06_enter.cpp` (`func_001b6ec4`): /* ORIGINAL BUG: failed allocations (including W11PositionCommand) are forwarded as null parameters. */
- `src/game/scenes/scene_11_lesson_update.cpp` (`func_001df028`): /* ORIGINAL BUG: missing page/item lookups reach unchecked metadata/text getters. */
- `src/game/scenes/scene_11_question_setup.cpp` (`func_001686dc`): /* ORIGINAL BUG: func_0017a4e8 may return null; page is passed unchecked to tier4_page_count. */; /* ORIGINAL BUG: page and item lookups are dereferenced unchecked. */
- `src/game/scenes/scene_12_question_setup.cpp` (`func_0015f8f0`): /* ORIGINAL BUG: func_0017a4e8 may return null; page is passed unchecked to tier4_page_count. */; /* ORIGINAL BUG: page and item lookups are dereferenced unchecked. */
- `src/game/scenes/scene_14_exit_impl.cpp` (`func_001e440c`): /* ORIGINAL BUG: input cleanup is repeated unconditionally, including for null. */
- `src/game/scenes/scene_17_enter.cpp` (`func_001bdd78`): /* ORIGINAL BUG: failed allocations (including W11PositionCommand) are forwarded as null parameters. */
- `src/game/scenes/scene_18_enter_impl.cpp` (`func_001e722c`): /* ORIGINAL BUG: failed allocations are forwarded as null parameters. */
