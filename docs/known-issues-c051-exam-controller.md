# Known issues — `c051-exam-controller`

## Scope

Functions checkpoint for fable-lane1's second-assignment match: the ExamScene stage-change controller
`func_00178154` (3,396 B, `game`), named here `ExamScene_ApplyStageChange` (it was the unmatched label
`Exam_MainController`). Packaged from the lane's MANIFEST entry, `out/big_exam/` source and
`overlay_07ff78b75.patch` (9 files), with three packager changes: the overlay's new `game/exam_controller.h` is
not kept (its declarations go to the headers that already declare their neighbours and twins), the two accessors
the overlay retypes from `SelectionOwner` to `W19SelectionPanel` take that prefix with their files (c040 b-F01),
and the unit's names and comments follow the new name.

**Base.** `e768e23c7` (`c049-wave7: record prepare PASS`, on main; its stage is `bed7d84a5`) on finalized seq 41
(`c048-snd-native-views`). Packaged first on the staged c049 `58b8c67ab` and moved onto main without conflict:
`src/`, `include/` and `config/names.json` are identical in the two, and seq 40 + c048's candidates compose to
exactly the seq 41 ledger. Every gate and the candidate build compose `config/matches.json` (seq 41) **plus** the
candidate files of c049 and this checkpoint, in that order: **3,174 units, 3,266 functions**. This checkpoint
shares no function, unit, move or name key with c049 and changes three of its headers (`game/selection.h`,
`game/selection_collections.h`, `game/selection_components.h`; below); it is rebased if c049 changes. Models:
**`armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`**, frozen profiles only (fable-lane1 also
recorded MATCH under v21; v20 is what c049's prepare used).

Proposes **1 new function / 3,396 B** and **2 moves** (40 B, no new credit). Projected candidate totals, not LIVE
progress: the composed base (seq 41 + c049) is 3,265 / 4,545 functions (71.84%) and 447,376 / 1,120,082 B
(39.94%); with c051 **3,266 / 4,545 (71.86%)** and **450,772 / 1,120,082 B (40.24%)**. Sizes are catalogue
extents (`config/catalogue.json`).

**Review footprint: 72 functions** = 1 new + 2 moved (3 candidate units, 3,436 B) + 2 revised units
(`func_001ed464`, `func_00163488`) + the 67 R1 caller functions of the composed base (64 units; this checkpoint
adds none). Outside the review scope, every other unit that includes a modified header re-MATCHes unchanged
(**Header-dependent units**).

## New function (`1`, `3,396 B`)

| Function | Bytes | Profile | Source | Notes and qualifications |
|---|---:|---|---|---|
| `func_00178154` | 3,396 | game | `src/game/exam/exam_scene_apply_stage_change.cpp` | [INFERENCE] `ExamScene_ApplyStageChange`, twin of `TrainingScene_ApplyPhaseChange` (`func_001a2fc4`, `src/game/scenes/scene_09_controller.cpp`): with `reset` (1 from `ExamScene::onInit`) first resets the navigation, control and number panels by `secondary_selection`; then switches on `previous_stages[0]` (1-4, 14, 15) to hide the panels of the stage being left and on `stages[0]` (1-4, 9, 14, 15) to set up the panels of the stage being entered. `extern "C"` definition of the accepted `game/scene_classes.h` declaration. Written for this project. Four output-shaping spellings, commented in the unit (below). v20: 1 `branchnop` row, no removed callee. |
| **Total (1)** | **3,396** | | | |

**Output-shaping spellings (qualifications).** fable-lane1 tested each by undoing it alone on the matching source
(lane `work/exam/m1.py`, `g1.py`, `g2.py`, `g4.py`, `g5.py`, `g6.py`); the packager re-probed the spellings
marked (*) on this tree under the frozen `game` profile:

1. **One reused scratch local.** `unsigned flag` is zero before the second switch; case 1 passes it to
   `any_saved_selection_pairs` (the value returned when nothing is found), case 2 passes it as the last argument of
   `func_0017365c` while still zero, then uses it as both show flags of case 2, and case 4 uses it as the
   availability mask. [INFERENCE] The original reused one local this way: one register (r7) holds exactly these
   values and is zeroed before the dispatch. A literal 0 in the `func_0017365c` call, a parameterless helper, a
   separate show-grades flag, or the initialiser at function top mismatch; a separate first show flag, `int`, or
   the declaration before the first switch with the assignment after it also match. (*) `any_saved_selection_pairs(0)`
   instead of `(flag)`: MISMATCH, 0xd4c bytes.
2. **Case-15 locals.** `category` is declared before the row loop, `sel` is reused for the selected category, and the
   second read of `data_0023ecf4` has its own local `set2`. Undoing any one mismatches (lane; also passing the
   global directly). (*) `category` declared in the loop body: MISMATCH, 0xd48 bytes; a separate local for the
   selected category: MISMATCH from +0xc0d; `set` reassigned instead of `set2`: MISMATCH from +0xc0d.
3. **Five-number helper.** The five statistics go through the `static` helper `show_category_numbers`
   (parameters category, cleared, total, third, fourth). (*) Five inline `func_0017a034` calls: MISMATCH, 0xd48
   bytes. No effect: the scene parameter's position in the helper, signedness of the statistics.
4. **`goto` out of case 3.** Case 3 of the first switch leaves with `goto enter_stage` (label after the switch).
   (*) With `break`: MISMATCH, 0xd3c bytes; the compiler shares case 3's final call with the last case's, as it
   does for case 1. [INFERENCE] The original left case 3 by another route than the other cases. Tried by the lane:
   the first switch in an inlined helper with `return` in case 3 (2 rows), all `return`/all `break` (45 rows),
   fall-through into a `default`, an added empty case, a braced block, case 3 moved first or last: none match.

The three `static` helpers carry no keyword: storage class has no effect (lane), and the packager re-ran
`any_saved_selection_pairs` without the lane's `inline` (MATCH). `set_exam_slots_visible` (three call sites) is
readability only. The helper's two pair locals are named for the `UserSave_GetSelectionPair` out-parameters they
receive (the lane's names were swapped); declaration order is unchanged, same bytes.

## Moved functions (`2`, `40 B`; both re-MATCH at their new paths)

`SelectionOwner` (`game/sound_track.h`) was a 0xc0-byte C view of the statistics panel `W19SelectionPanel`
(ScreenResourceManager +0x88): `selection` = `selected` (+0xa0), `identifier` = `value` (+0xac), `flags` = `active`
(+0xbc), the rest reserved; its only users were these two accessors. The view is retired; the accessors take
`W19SelectionPanel` and move to the folder of the `W19SelectionPanel_` names (`src/game/record/`, two of the three
accepted ones), named for their new names (c040 file-name rule).

| Function | Bytes | From (retired) | To | Change |
|---|---:|---|---|---|
| `func_001ada74` | 20 | `src/game/exam/exam_selection_get_id.c` | `src/game/record/w19_selection_panel_get_selected_value.c` | `W19SelectionPanel_GetSelectedValue` (was `Exam_GetSelectedId`): `const struct W19SelectionPanel *`, reads `selected`/`value`; includes `game/selection_components.h` |
| `func_001adac8` | 20 | `src/game/exam/exam_selection_clear_bit.c` | `src/game/record/w19_selection_panel_clear_active_bit.c` | `W19SelectionPanel_ClearActiveBit` (was `Exam_ClearSelectionFlag`): `struct W19SelectionPanel *`, clears a bit of `active`; includes `game/selection_components.h` |
| **Total (2)** | **40** | | | |

Profiles unchanged (`game`); author kept (`w13e`).

## Revised existing units (in place, re-MATCH)

| Source | Function | Profile | Change |
|---|---|---|---|
| `src/game/record/record_category_loader_step.c` | `func_001ed464` | game | Its private `struct CategorySummaryEntry` and local declaration of `func_001ae75c` move to `game/selection_components.h` (now included); same types. |
| `src/game/exam/exam_grade_option_update.c` | `func_00163488` | game | Its local `extern unsigned func_0017418c(void);` is dropped; `game/selection.h` (already included) declares it. |

Removed: the two retired sources of the moves.

## Shared layouts and headers (`9` modified, `0` new)

| Header | Change |
|---|---|
| `game/sound_track.h` | `struct SelectionOwner`, its forward declaration and the two prototypes on it (`func_001ada74`, `func_001adac8`) removed. |
| `game/selection_components.h` | `func_001ada74`/`func_001adac8` declared on `W19SelectionPanel` (comment records the retired view's field map); `struct CategorySummaryEntry` (category, total, cleared; from `record_category_loader_step.c`); [INFERENCE] `func_001ae75c(W19SelectionPanel *, int, CategorySummaryEntry *, int)` (from the same unit, unchanged). |
| `game/selection_collections.h` | [INFERENCE] `func_00173160(ExamResultIconSlots *, int index, int mode, float x, float y)` next to the other result-icon functions. |
| `game/display_animation.h` | Declaration of the credited `func_001c1ddc` (`src/game/exam/exam_new_badge_show.c`; no shared declaration existed), next to its sibling `func_00173d90`. |
| `game/item_pages.h` | `func_001730ec` and `func_001743d8` (credited; their definitions' types) next to `func_00173078`. |
| `game/category_progress.h` | `func_001dd388` (credited) next to `func_001dd364`. |
| `game/notification.h` | `func_001dbaac` and `func_001dc844` (credited save-data readers) with the other save-data functions. |
| `game/selection.h` | `func_00163488` (credited) beside its twins `func_001a2a78`/`func_001a7494`; `func_001732b4` (credited) and [INFERENCE] `func_001642ec` beside `func_001a00f8(ExamScene *)`; [INFERENCE] `func_0017418c(void)` beside `func_00174444`/`func_00174470`. |
| `game/scene_classes.h` | `func_00178154`'s declaration: parameter `entered` → `reset` (the twin's name) and the comment describes the function; `ExamScene::field_b8` comment notes the stage-14 store (`func_001743d8(data_0023ecf4)`). No layout change. |

**Re-homing.** fable-lane1's overlay added `game/exam_controller.h` for ten controller callees and
`CategorySummaryEntry`. Every one has a header that already declares its neighbours or twins (table above), so the
new header is not kept; the controller includes those headers.

**One model per object.** `W19SelectionPanel` is now the only model of the statistics panel (`SelectionOwner`
retired); `CategorySummaryEntry` has one definition. No struct layout changes.

**Uncredited callee declarations ([INFERENCE]).** Four bodies are not credited: `func_001642ec` (reads only its
`ExamScene *` argument), `func_0017418c` (no argument; a twelve-bit mask from the working save:
`g_active_user_save`'s short at +0x38, the bits below it or all twelve when it is -1), `func_001ae75c` (all four
arguments; walks `panel->slots`), `func_00173160` (rejects `index >= 3`, reads `icons->slots[index]`, takes a
mode word and two floats). Their declarations follow the accepted call sites and the bodies' argument use, and
`tools/argcheck.py` agrees with every original call site (below). Each header comment says `[INFERENCE]` and
"not yet credited".

**Library identities (rule 13).** All touched functions and types are game code; no library-internal name.

## `config/names.json`

**+0 / −0** keys (2,538), three renamed in place:

- `Exam_MainController` → **`ExamScene_ApplyStageChange`** (`0x00178154`), kind `unmatched_function` → `function`.
  Credited names on `ExamScene *` receivers use `ExamScene_` (`ExamScene_UpdateGradeOptionDisplay`,
  `ExamScene_SelectResourceAndApplyNumberFields`, …), and the twin on `TrainingScene` is
  `TrainingScene_ApplyPhaseChange`; `Stage` is the receiver's field name (`stages`/`previous_stages`).
- `Exam_GetSelectedId` → **`W19SelectionPanel_GetSelectedValue`** (`0x001ada74`) and `Exam_ClearSelectionFlag` →
  **`W19SelectionPanel_ClearActiveBit`** (`0x001adac8`): c040 b-F01 (qualification 22 of
  `accept/c040-names-rehome-r4/reviews/claude-c040r4-b.json`: "a later names pass should give them the
  `W19SelectionPanel_` prefix"). The words follow the panel's fields (`selected`, `value`, `active`) and the
  accepted `W19SelectionPanel_Deactivate` (`active = 0`).
- The 11 evidence strings that list `Exam_MainController` as a call site now say `ExamScene_ApplyStageChange`;
  each renamed entry records its old name.

`readability_report.py --check`: PASS.

## `ORIGINAL BUG:` comments (c048 rule)

None added or withdrawn. `func_00178154`'s inputs are the scene and `reset`. Case 15 fills `rows[12]` for
`count = func_001dd388(sel)` rows, a category's `group_count`; its only writer is `func_00190d0c`, called twelve
times from `src/game/common/question_bank_init_categories.c` with constant counts of at most 9 (which `func_00190d0c`
already labels against its nine-pattern capacity), so the overflow is not reachable. `func_00174454` returns the
address of a static array element (never null). The moved and revised units keep their text apart from types and
includes; `func_001ed464` keeps its two labels.

## Reopened removed-helper (R1) callers

Every `include/` change reopens all removed-helper callers: the **67 functions in 64 units, 123 rows, 29,380 B**
of the composed base (seq 41 + c049); this checkpoint adds none (`func_00178154`'s one v20 row is a `branchnop`
with no removed callee). Each row is **QUALIFIED [INFERENCE]**: the selected `armlink5-inline-branchnop-v20` R1
rewrites establish the surviving instructions only, not the historical existence, identity or outlining of the
removed candidate-only helpers. In the candidate build receipt every linker-rewrite row of the 342 functions that
had rows in c049's prepare build (`accept/c049-wave7/receipts/c049-wave7-a.json`) is equal in caller, rule,
offset, target, word, removed symbol, size and helper unit (object paths and link-order `section_index` aside);
the only addition is `func_00178154`'s `branchnop` at +0xd40 (target `0x00178e98`), 343 functions in all. The
R1 table below is regenerated from that receipt and equals c049's. The unchanged
`func_0015f890` explicitly installs the `ItemPage` dispatch table at `00223508` (`func_00172f50` consumes the
destructor slot): qualified project-side table reconstruction, not proof of the historical C++ type or a new
native vtable alias. Inherited output-shaping qualifications of these rows (seq 37 list: `func_001a40bc`,
`func_001a0250`, `func_001b8c14`, `func_001de2c0`, `func_001616f8`, `func_001bc5ac`, `func_00179ad8`,
`func_001ddfb4`) are unchanged. `func_001730ec` (R1 caller) is also newly declared in `game/item_pages.h`; its
source is unchanged. Columns: caller, catalogue size, source, removed helper(s) with byte offsets in the caller.

| Caller | Size | Source | Removed helper and call offsets |
|---|---:|---|---|
| `func_0010be58` | 60 B | `src/models/func_0010be58/func_0010be58.c` | `result_failure_bits` (inline_insn: +0x24) |
| `func_00112628` | 36 B | `src/models/linear_buffer/func_00112628.c` | `InitializeLinearBufferAllocator` (inline_insn: +0xc) |
| `func_00112b5c` | 36 B | `src/models/linear_buffer/func_00112b5c.c` | `InitializeLinearBufferAllocator` (inline_insn: +0xc) |
| `func_001131d4` | 36 B | `src/models/linear_buffer/func_001131d4.c` | `InitializeLinearBufferAllocator` (inline_insn: +0xc) |
| `func_00134190` | 124 B | `src/wave20/func_00134190.cpp` | `destroy_text_writer_copy` (inline_nop: +0x60) |
| `func_001383e8` | 184 B | `src/nw4c/ut/ut_FrameHeap_Alloc_RecordState.cpp` | `frame_heap_release_lock` (inline_nop: +0x20); `frame_heap_release_unlock` (inline_nop: +0xac) |
| `func_0013f06c` | 164 B | `src/models/func_0013f06c/func_0013f06c_unbound.cpp` | `frame_heap_release_lock` (inline_nop: +0xc); `frame_heap_release_unlock` (inline_nop: +0x90) |
| `func_0013f110` | 140 B | `src/nw4c/ut/ut_FrameHeap_Alloc_RecordState.cpp` | `frame_heap_release_lock` (inline_nop: +0xc); `frame_heap_release_unlock` (inline_nop: +0x78) |
| `func_0015f890` | 44 B | `src/models/func_0015f890/func_0015f890.cpp` | `completeTextResourceDestruction` (inline_nop: +0x1c) |
| `func_0015f8f0` | 500 B | `src/game/scenes/scene_12_question_setup.cpp` | `r41279_item_identifier` (inline_insn: +0x12c, +0x148); `tier4_page_count` (inline_insn: +0x34); `tier4_panel_set_answer_id` (inline_insn: +0x13c) |
| `func_00161650` | 168 B | `src/game/scenes/scene_12_exit_impl.cpp` | `release_choice_transient` (inline_nop: +0x48) |
| `func_001616f8` | 984 B | `src/game/scenes/scene_12_init.cpp` | `TU924_page_count` (inline_insn: +0x4c); `TU924_reset_prompts` (inline_nop: +0x74) |
| `func_00167284` | 88 B | `src/wave19/func_00167284.c` | `register_animation_state_cleanup` (inline_nop: +0x34) |
| `func_001686dc` | 748 B | `src/game/scenes/scene_11_question_setup.cpp` | `r41279_item_identifier` (inline_insn: +0x250, +0x26c); `tier4_item_hint_id` (inline_insn: +0x1c4); `tier4_page_count` (inline_insn: +0x74); `tier4_panel_set_answer_id` (inline_insn: +0x260) |
| `func_00168d14` | 168 B | `src/models/func_00168d14/func_00168d14.c` | `set_character_panel_minimum` (inline_insn: +0x8c) |
| `func_00169018` | 144 B | `src/models2/training_visibility/func_00169018.c` | `r41279_item_category` (inline_insn: +0x44) |
| `func_001690a8` | 592 B | `src/game/question/question_handwriting_refresh_item.c` | `tier4_item_hint_detail_text` (inline_insn: +0x44, +0x54); `tier4_item_hint_id` (inline_insn: +0x34, +0x60); `tier4_item_name_count` (inline_insn: +0xf8, +0x114, +0x150) |
| `func_0016e270` | 144 B | `src/wave12/func_0016e270.cpp` | `register_prompt_manager_cleanup` (inline_nop: +0x64) |
| `func_00171208` | 96 B | `src/game/menu/my_kanken_fade_out_start.cpp` | `set_scene_index` (inline_insn: +0x4) |
| `func_00171994` | 96 B | `src/game/training/training_fade_out_start.cpp` | `set_scene_index` (inline_insn: +0x4) |
| `func_00172e00` | 96 B | `src/models/func_00172e00/transition-qualified-removed.cpp` | `set_completion` (inline_insn: +0x4) |
| `func_00173078` | 116 B | `src/checkpoint12/intake-r29/final_func_00173078/func_00173078.cpp` | `item_page_kind` (inline_insn: +0x40) |
| `func_001730ec` | 116 B | `src/models/func_001730ec/func_001730ec_removed.c` | `w19_item_category` (inline_insn: +0x40); `w19_item_value` (inline_insn: +0x54) |
| `func_00176e24` | 608 B | `src/engine/scene/scene_release_components.c` | `release_deferred_list16` (inline_nop: +0x1c); `release_deferred_list20` (inline_nop: +0x10) |
| `func_00179ad8` | 624 B | `src/game/question/question_choice_text_controller.c` | `tier4_item_hint_detail_text` (inline_insn: +0x50, +0x60); `tier4_item_hint_id` (inline_insn: +0x40, +0x6c); `tier4_item_name_count` (inline_insn: +0x1a4, +0x1f4); `tier4_page_count` (inline_insn: +0x108) |
| `func_001819f4` | 88 B | `src/wave18/func_001819f4.c` | `register_drawing_input_cleanup` (inline_nop: +0x34) |
| `func_00185bfc` | 92 B | `src/wave7/func_00185bfc.c` | `register_stream_manager_cleanup` (inline_nop: +0x34) |
| `func_00185d1c` | 88 B | `src/wave4/func_00185d1c.c` | `register_object_manager_cleanup` (inline_nop: +0x34) |
| `func_001916e8` | 88 B | `src/wave7/func_001916e8.c` | `register_stream_manager_cleanup` (inline_nop: +0x34) |
| `func_001a00f8` | 264 B | `src/models/func_001a00f8/func_001a00f8.c` | `r4040_transition_active` (inline_insn: +0x28) |
| `func_001a0250` | 768 B | `src/game/scenes/scene_07_init.cpp` | `initialize_category_panel` (inline_nop: +0xf8); `initialize_handle_panel` (inline_nop: +0xc4); `initialize_selector` (inline_nop: +0xb8) |
| `func_001a2814` | 480 B | `src/models/func_001a2814/func_001a2814_tu.cpp` | `tu441_update_secondary` (inline_nop: +0x38) |
| `func_001a3ee0` | 412 B | `src/models/func_001a2814/func_001a2814_tu.cpp` | `tu441_transition_active` (inline_insn: +0x28) |
| `func_001a40bc` | 764 B | `src/game/scenes/scene_09_init.cpp` | `initialize_category_panel` (inline_nop: +0xc4); `initialize_handle_panel` (inline_nop: +0x90); `initialize_selector` (inline_nop: +0x84) |
| `func_001a8048` | 412 B | `src/models/transition_setters/func_001a8048_value_setter.c` | `transition_active` (inline_insn: +0x28) |
| `func_001a8224` | 700 B | `src/game/scenes/scene_08_init.cpp` | `initialize_category_panel` (inline_nop: +0xb4); `initialize_handle_panel` (inline_nop: +0x80); `initialize_selector` (inline_nop: +0x74) |
| `func_001ab680` | 2,212 B | `src/game/scenes/scene_10_flow.cpp` | `tier4_pageset_set_content` (inline_insn: +0x5a8, +0x6bc) |
| `func_001ac040` | 448 B | `src/game/scenes/scene_10_init.cpp` | `initialize_category_panel` (inline_nop: +0x94); `initialize_handle_panel` (inline_nop: +0x70); `initialize_selector` (inline_nop: +0x64) |
| `func_001ae908` | 220 B | `src/game/common/touch_panel_constructors.cpp` | `_ZN14InputRectangleC1Effff, _ZN14InputRectangleC2Effff` (inline_insn: +0x94) |
| `func_001b0978` | 956 B | `src/game/scenes/scene_04_init.cpp` | `initialize_category_panel` (inline_nop: +0x180); `initialize_handle_panel` (inline_nop: +0x15c) |
| `func_001b48c8` | 88 B | `src/checkpoint10/func_001b48c8.c` | `register_sound_resource_cache_cleanup` (inline_nop: +0x34) |
| `func_001b6310` | 220 B | `src/game/common/touch_panel_constructors.cpp` | `_ZN14InputRectangleC1Effff, _ZN14InputRectangleC2Effff` (inline_insn: +0x94) |
| `func_001b8424` | 1,252 B | `src/game/dictionary/kanji_dict_detail_step.c` | `tier4_menu_row_selected` (inline_insn: +0x334, +0x348) |
| `func_001b8908` | 664 B | `src/models/func_001b8908/func_001b8908_removed.cpp` | `L034_get_selected` (inline_insn: +0x1d0, +0x1e4); `L034_set_input_enabled` (inline_insn: +0x40, +0x1c8) |
| `func_001b8c14` | 908 B | `src/game/scenes/scene_15_init.cpp` | `initialize_category_panel` (inline_nop: +0x130); `initialize_handle_panel` (inline_nop: +0xc8); `initialize_selector` (inline_nop: +0xb0) |
| `func_001b9f18` | 700 B | `src/models/func_001b9f18/func_001b9f18.cpp` | `scene_drawing_state` (inline_insn: +0x204) |
| `func_001ba338` | 640 B | `src/game/scenes/scene_02_init.cpp` | `initialize_user_geometry` (inline_nop: +0xc0) |
| `func_001bbfc4` | 604 B | `src/game/scenes/scene_16_detail_update.cpp` | `tier4_menu_row_selected` (inline_insn: +0x1c8, +0x1dc) |
| `func_001bc5ac` | 924 B | `src/game/scenes/scene_16_init.cpp` | `initialize_category_panel` (inline_nop: +0x13c); `initialize_handle_panel` (inline_nop: +0xd4); `initialize_selector` (inline_nop: +0xbc); `set_message_layout_ready` (inline_insn: +0x70) |
| `func_001bd68c` | 696 B | `src/models/func_001bd68c/func_001bd68c.cpp` | `r41262_drawing_state` (inline_insn: +0x204) |
| `func_001bdc7c` | 252 B | `src/game/scenes/scene_17_init.cpp` | `initialize_handle_panel` (inline_nop: +0x7c); `initialize_selector` (inline_nop: +0x64) |
| `func_001c09e8` | 840 B | `src/game/user/user_setup_name_input_update.c` | `scene_drawing_state` (inline_insn: +0x218) |
| `func_001c21c8` | 184 B | `src/game/menu/menu_calendar_view_get_instance.cpp` | `register_display_collection_cleanup` (inline_nop: +0x8c) |
| `func_001ddde4` | 464 B | `src/models/func_001ddde4/func_001ddde4.c` | `r41279_item_category` (inline_insn: +0x128, +0x164); `r41279_item_identifier` (inline_insn: +0x68) |
| `func_001ddfb4` | 780 B | `src/game/question/question_handwriting_toggle_answer_view.c` | `r41279_item_category` (inline_insn: +0xb4); `r41279_item_identifier` (inline_insn: +0x218, +0x234); `tier4_panel_set_answer_id` (inline_insn: +0x228) |
| `func_001de2c0` | 568 B | `src/game/question/question_prompt_header_init.c` | `r41279_item_category` (inline_insn: +0x1e4); `tier4_page_count` (inline_insn: +0x38) |
| `func_001dfcb0` | 472 B | `src/game/training/training_item_category_step.c` | `r41279_item_category` (inline_insn: +0xa4) |
| `func_001e0afc` | 1,740 B | `src/models/func_001e0afc/training_initialize_grouped_reset.cpp` | `TU924_page_count` (inline_insn: +0xb0); `TU924_reset_optional` (inline_nop: +0x228); `TU924_reset_prompts` (inline_nop: +0x170) |
| `func_001e30a0` | 464 B | `src/game/training/question_handwriting_input_step.c` | `scene_drawing_state` (inline_insn: +0x13c) |
| `func_001e52a8` | 944 B | `src/game/extra/name_edit_input_update.c` | `r41262_drawing_state` (inline_insn: +0x288) |
| `func_001e5d38` | 116 B | `src/models2/counted_resources/func_001e5d38.cpp` | `w19_item_category` (inline_insn: +0x40) |
| `func_001e6df8` | 328 B | `src/game/common/item_page_set_populate.c` | `set_item_page_limit` (inline_insn: +0xdc) |
| `func_001eade0` | 248 B | `src/wave18/func_001eade0.cpp` | `register_style_owner_cleanup` (inline_nop: +0xc0) |
| `func_001ed874` | 828 B | `src/models/func_001ed874/func_001ed874.cpp` | `initialize_category_panel` (inline_nop: +0x164); `initialize_handle_panel` (inline_nop: +0x124); `initialize_selector` (inline_nop: +0x118) |
| `func_001f580c` | 96 B | `src/checkpoint10/func_001f580c_default.c` | `register_resource_service_lock_cleanup` (inline_nop: +0x14) |
| `func_00214d18` | 132 B | `src/sdk/apt/apt_static_init.c` | `register_waitable_handle_cleanup` (inline_nop: +0x44) |
| `func_00216518` | 124 B | `src/wave20/func_00216518.cpp` | `destroy_text_writer_copy` (inline_nop: +0x60) |

## Extensions, dispatch tables, model uses

- **Extensions.** The new unit, the moved and revised units and the nine headers use no ARMCC extension (no
  `__forceinline`, `__inline`, `__declspec(noinline)`, `__softfp`, `__weak`, `__svc`, CP15 register, intrinsic,
  register pinning or asm). Reopened unchanged R1 callers with a direct `__forceinline`: `func_001b8908`,
  `func_001bdc7c`, `func_001c09e8`, `func_001e52a8`, `func_001b8424`; `func_00214d18` keeps `__schedule_barrier()`.
  Each such row is QUALIFIED. Outside the review scope, 46 header-dependent units carry their accepted
  extensions unchanged (44 `__forceinline`; `character_panel_position_slot.cpp` `__forceinline` and
  `__schedule_barrier`; `exam_metadata_queries.c` `__declspec(noinline)`); none is edited.
- **Carried extension inventory (c046 b-F02).** `func_0013e2b8` and `func_001f5944` include no header modified here
  and are not reopened.
- **Dispatch tables.** No new or moved unit defines, installs or calls through an explicit table.
- **v20 and literal v1.** No rewrite row of an existing function changes (above). New row: `func_00178154`'s one
  `branchnop`. The one literal-rebinding unit (`descriptors_question_prompts.cpp`) and every U1/special-member
  record equal c049's prepare build (object path and section index aside); the new and moved units have no
  literal rebinding, U1 record or removed callee. No model transition.

## Caller-contract audit (`tools/argcheck.py`)

Composed ledger (seq 41 + c049 + c051), flock'd: exits 2 with the inherited review list; summary **3,266
functions, 103 issues, 60 flagged, 594 notes, 903 unchecked** (c049's composed run: 3,265 / 103 / 60 / 593 /
903). Compared per function and kind (declaration lines ignored) with c049's run: **no issue added or removed**;
one note added: `func_001dd388` `declared_inputs_not_observed` r0 at its new `game/category_progress.h`
declaration, the same inherited note c049's run already reports at its definition
(`category_config_get_group_count.c`; reported once per prototype).

A targeted run on the 15 functions this checkpoint declares or retypes (the four `[INFERENCE]` uncredited callees
`func_001642ec`, `func_0017418c`, `func_001ae75c`, `func_00173160`; `func_001c1ddc`, `func_001ada74`,
`func_001adac8`, `func_00178154`, `func_001dc844`, `func_001dbaac`, `func_001dd388`, `func_001730ec`,
`func_001743d8`, `func_00163488`, `func_001732b4`): **0 issues, 0 unchecked**, 39 direct sites; the only notes are
the two `func_001dd388` prototypes above. The four uncredited declarations agree with all their original call
sites (1, 4, 2 and 6 sites). `func_00178154` is a C++ unit; its accepted C declaration agrees with both call sites.

## Targets not packaged

Nothing assigned to this checkpoint was dropped. fable-lane1's other MANIFEST entries are outside this
assignment.

## Gates (composed seq 41 + c049 + c051)

- `tools/match.py` (frozen profiles, v20, literal v1; R1 helper units as `--extra-source`): **MATCH** for the 3
  candidate units (1 new + 2 moved functions), the 2 revised units, all 64 R1 caller units and every unit that
  includes a modified header: **1,016 units / 1,048 functions, 0 failures**. The 29 removed-helper units
  (`functions: []`) among the includers are not matchable alone; each is compiled and linked as the
  `--extra-source` of its R1 callers, which MATCH.
- `tools/interfaces.py check --matches <composed> --allow-unchecked-cpp`: 3,174 units, 2,043 checked, 1,131
  unchecked (C++); **0 disagreements, 0 policy findings** (ODR agreement covers the header classes).
- `tools/argcheck.py` (flock'd): as above; no new issue.
- `tools/readability_report.py --check`: PASS.
- One serialized fresh candidate build on this composition, `pk-c051-exam-controller-try1` (`--jobs 4`, no cache
  hits): **PASS, 3,266 / 4,545 functions; 450,772 / 1,120,082 B**; `credited_functions_exact`,
  `code_bin_identical`, `exefs_code_identical`; its receipt's source hashes (3,174 units), `config/names.json` hash
  and header hashes (804 headers) equal the committed files. It compiles every unit of the composed ledger, so
  every header dependent re-MATCHes in it too.
- `git diff --check` clean; no ROM bytes, keys, disassembly or compilers committed.

## Header-dependent units

Nine modified headers. Units of the composed ledger whose `#include` closure reaches one (static resolution, may
over-approximate): **1,032 units**: the 3 candidate units, 2 revised units, 29 removed-helper units and **998
accepted units outside the review scope** (1,029 functions; 51 of them R1 caller units), all re-MATCHed above.

| Header | Composed includers |
|---|---:|
| `include/game/selection_collections.h` | 893 |
| `include/game/selection.h` | 469 |
| `include/game/scene_classes.h` | 317 |
| `include/game/notification.h` | 210 |
| `include/game/item_pages.h` | 149 |
| `include/game/sound_track.h` | 112 |
| `include/game/selection_components.h` | 111 |
| `include/game/category_progress.h` | 47 |
| `include/game/display_animation.h` | 30 |

## Coordination

- c049 (prepared on main, under review): shares no function, unit, move or name key; this checkpoint adds
  declarations to three headers c049 changes (`game/selection.h`, `game/selection_collections.h`,
  `game/selection_components.h`) without touching c049's lines. It is inside the composed base of every gate above.
- c050-snd-sequence-model (being packaged on c049): changes only `nn/` and `nw/snd/` headers; no shared header,
  function, unit or move. Whichever lands second re-MATCHes the other's includers.
- fable-lane1's MANIFEST verified the match at `07ff78b75` with a `game-ov` profile (`-I out/big_exam/include`
  first); every gate here uses the frozen `game` profile on the applied tree.
