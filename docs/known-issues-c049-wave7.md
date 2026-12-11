# Known issues — `c049-wave7`

## Scope

Functions checkpoint for the staged matches of three Fable author lanes of 2026-12-10 that c047 did not take:
fable-lane2 (`nw::ut::FrameHeap::Alloc` and `RecordState`), fable-lane1 (two header-overlay C views) and
fable-lane3 (eight ScreenResourceManager component singleton getters with their destructors), plus the
post-review corrections that the seq 39 and seq 40 finalizes carried forward (**Carried post-review fixes**).

**Base.** `c176703ef` (`c048-snd-native-views`, staged on main; its prepare PASS is recorded at `16a2b756f`,
which adds only `accept/c048-snd-native-views/`) on finalized seq 40 (`c047-fable-wave1`, finalize `07f7ec3ff`).
Every gate and the candidate build compose `config/matches.json` (seq 40) **plus** the candidate files of c048
and this checkpoint, in that order: **3,173 units, 3,265 functions**. This checkpoint shares no function, unit,
move or name key with c048 and no modified header (c048 changes `nw/snd/*`, `game/archive.h`,
`game/event_route.h`, `game/sound_*.h`); it is rebased if c048 changes. `config/names.json` is c048's file plus
this checkpoint's changes (below). Models: **`armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`**,
frozen profiles only.

Proposes **12 new functions / 1,768 B** and **5 moves** (392 B, no new credit). Projected candidate totals,
not LIVE progress: the composed base (seq 40 + c048) is 3,253 / 4,545 functions (71.57%) and 445,608 /
1,120,082 B (39.78%); with c049 **3,265 / 4,545 (71.84%)** and **447,376 / 1,120,082 B (39.94%)**. Sizes are
catalogue extents (`config/catalogue.json`). By lane: fable-lane2 2 / 324 B (middleware), fable-lane1 2 / 164 B
(one middleware, one game), fable-lane3 8 / 1,280 B (game).

**Review footprint: 92 functions** = 12 new + 5 moved (11 candidate units, 2,160 B) + 7 functions of the 5
revised units (`func_0010c4f4`, `func_00107358`, `func_0017a9b4`, `func_0017a71c`, and `func_001b7cf8` with the
unchanged `func_001b6904`/`func_001b6b9c` of the same unit) + 4 carried-fix units (`func_0011359c`,
`func_00182280`, `func_0010be58`, `func_00175ab8`) + 64 further R1 caller functions (the 65 of the composed base
less `func_0010be58`, counted as a carried-fix unit; the 2 new R1 callers are candidates). Outside the review
scope, every other unit that includes a modified header re-MATCHes unchanged (**Header-dependent units**).

## New functions (`12`, `1,768 B`)

| Function | Bytes | Profile | Source | Notes and qualifications |
|---|---:|---|---|---|
| `func_001383e8` | 184 | middleware | `src/nw4c/ut/ut_FrameHeap_Alloc_RecordState.cpp` | `nw::ut::FrameHeap::Alloc(u32, int)` (new binding), pinned upstream `ut_FrameHeap.cpp:45` body unchanged, with `AllocFromHead` (`:70`) and `AllocFromTail` (`:87`) expanded; the two private members carry the `inline` keyword (link-shaping qualification, below), in upstream order. Output-shaping header change in `nw/ut/ut_Inlines.h` (below). R1: the two removed release hooks (`inline_nop` +0x20, +0xac). Three `ORIGINAL BUG:` labels in the unit (below). MISMATCH under `game` (fable-lane2). |
| `func_0013f110` | 140 | middleware | same unit | `FrameHeap::RecordState(u32)` (already bound), upstream `:140` body unchanged; expands `AllocFromHead`. R1: `inline_nop` +0xc, +0x78. |
| `func_0011481c` | 104 | middleware | `src/sdk/font/nnfont_disp_string_buffer_init.c` | [INFERENCE] Text display buffer initializer (the CTR-SDK font library's twin of `nw::font::DispStringBuffer::DispStringBuffer(u32)`, declared at pinned `include/nw/font/font_DispStringBuffer.h:36`); address name kept. Output-shaping (commented): the layout arithmetic reads back the just-stored `capacity`, only the capacity query `func_00122350` takes the parameter, and the record cursor is formed before the bitmap byte count (parameter in all three places: 10 rows; bitmap first: 4). The two `static` helpers are readability only: written out as expressions, and with `static __inline` (the lane's spelling), the bytes are the same; no extension is used. game/sdk: 18 rows. |
| `func_001c218c` | 60 | game | `src/engine/graphics/command_capture_construct.c` | [INFERENCE] Element constructor of the 32-byte `CommandCapture` records (no direct caller; the graphics initializers `0x10a838`/`0x1f5258` construct arrays of 8 with stride 32). What closed it: the two 8-byte members are 64-bit integers (one four-register zero store); member assignments in declaration order, no shaping. Returns its argument like the other C-view constructors (a `void` spelling gives the same bytes). middleware 11 rows, sdk 15. |
| `func_001ada1c` | 88 | game | `src/game/common/statistics_panel_instance.cpp` | [INFERENCE] `W19SelectionPanel` singleton getter: native function-local static, the accepted shape of `func_001b6400`/`func_001b44fc` (guard release and `__aeabi_atexit` registration are the two `inline_nop` rewrites). Destructor declared; binding `_ZN17W19SelectionPanelD1Ev` → `0x001ae9e4` (uncredited body, literal at `0x001ada70`). |
| `func_001b50bc` | 88 | game | `src/game/common/character_panel_instance.cpp` | [INFERENCE] `CharacterPanel` singleton getter (2 `inline_nop`); its destructor is the moved `func_001b63ec` (below). |
| `func_001acc88` | 176 | game | `src/game/common/selection_set2_instance.cpp` | [INFERENCE] `SelectionSet2` singleton getter with the inline constructor in `game/selection_collections.h`. Output-shaping (commented in the header): two sibling inline steps `reset_masks(32); allocate_cells();` (one flat body, a helper calling a helper, or one base class: 7 rows) and `word_count = (width + 31) / 32` (a literal 1, a constant expression or `sizeof` merges three stores into one `stm`; packager probe: the literal is refused at link, other layout). |
| `func_001acf28` | 200 | game | `src/game/common/handle_panel10_instance.cpp` | [INFERENCE] `W6HandlePanel10` singleton getter. Output-shaping (header): a constant two-word count with the slot loop in the constructor body; a width-derived count gives 10-11 rows (packager probe: `(width * 2 + 31) / 32` mismatches from +0x2c), a second slot helper another size. |
| `func_001aea80` | 176 | game | `src/game/common/progress_panel_instance.cpp` | [INFERENCE] `ProgressPanel` singleton getter with the inline constructor in `game/screen.h` (same two shaping spellings as `SelectionSet2`); `ProgressSlot` gains the constructor that clears only its event pointer. |
| `func_001b7360` | 196 | game | `src/game/common/choice_collection_instance.cpp` | [INFERENCE] `ChoiceCollection` singleton getter over the existing `HandleCollection<ChoiceDisplayHandle, 55>` constructor; no shaping spelling. Its destructor `func_001b7cf8` becomes native in place (revised units). |
| `func_001af370` | 180 | game | `src/game/common/selector_instance.cpp` | [INFERENCE] `W6Selector` singleton getter. `game/selection.h` names the opaque 0x1c-byte prefix (`bits_per_word`, `word_count`, `masks[5]`: the constructor stores 32, 5 and five zeros) and adds the inline constructor and `SelectorReference()`. Output-shaping (header): `word_count = sizeof(masks) * 8 / bits_per_word` (count over the stored width); a constant 5 or a parameter-only expression gives 2-5 rows (packager probe: literal 5 mismatches from +0x29). Destructor declared; binding `_ZN10W6SelectorD1Ev` → `0x001af554` (uncredited body, a lane1 near miss). |
| `func_0015eae0` | 176 | game | `src/game/common/top_bg_panel_instance.cpp` | [INFERENCE] `TopBgPanel` singleton getter with the inline constructor in `game/screen.h` (same two shaping spellings as `SelectionSet2`). `TopBgPanel::slots` is retyped from `WidgetSlot *` (0x34 B) to `SelectionCell *`: the constructor allocates 4-byte cells holding only the event pointer, and the three accepted readers use only that pointer (revised units). |
| **Total (12)** | **1,768** | | | |

## Moved functions (`5`, `392 B`; every one re-MATCHes at its new path)

Each accepted destructor provider becomes the native destructor of its class in the getter's unit (same body;
`this` for the parameter; ARM C++ destructors return `this`, so the bytes are unchanged), its C declaration is
removed, and its retired source is deleted. Rule 6 forbids binding the new destructor names onto the accepted
C providers instead. No other accepted unit names any of them.

| Function | Bytes | From (retired) | To | Native identity |
|---|---:|---|---|---|
| `func_001b63ec` | 20 | `src/game/question/question_answer_frame_dtor.c` | `src/game/common/character_panel_instance.cpp` | `CharacterPanel::~CharacterPanel()` (`D1`/`D2`) |
| `func_001aced0` | 88 | `src/game/common/selection_set2_dtor.cpp` | `src/game/common/selection_set2_instance.cpp` | `SelectionSet2::~SelectionSet2()` |
| `func_001ad288` | 88 | `src/engine/layout/layout_resource_runtime_001ad288.c` | `src/game/common/handle_panel10_instance.cpp` | `W6HandlePanel10::~W6HandlePanel10()` |
| `func_001af304` | 108 | `src/engine/layout/quad_slot_owner_destroy.c` | `src/game/common/progress_panel_instance.cpp` | `ProgressPanel::~ProgressPanel()`; the retired unit's private `QuadSlotOwner`/`QuadSlotItem` views are replaced by the shared `ProgressPanel`/`ProgressSlot` (`field04`/`field08`/`field0c` = `table`/`flag`/`timer`) |
| `func_0015eba4` | 88 | `src/game/common/top_bg_panel_dtor.c` | `src/game/common/top_bg_panel_instance.cpp` | `TopBgPanel::~TopBgPanel()`; body unchanged apart from the cell type |
| **Total (5)** | **392** | | | |

All profiles are unchanged (`game`).

## Revised existing units (in place, re-MATCH)

| Source | Functions | Profile | Change |
|---|---|---|---|
| `src/wave12/func_0010c4f4.cpp` | `func_0010c4f4` | game | Parameter type `SizedBuffer` → `ResetStateData` (the one model of the text display buffer, below); includes `game/input_device.h` instead of `game/object_pool.h`. |
| `src/engine/graphics/command_capture_record.c` | `func_00107358` | game | Its private `struct CommandCapture` moves to the new `game/command_capture.h` (`reserved08[6]` becomes the two 64-bit ticks, a float and a byte; `count` unchanged). Keeps its accepted `static __forceinline recordCount` (inherited qualification). |
| `src/game/common/selection_collections_destroy.cpp` | `func_001b7cf8` (+ `func_001b6904`, `func_001b6b9c` unchanged) | game | `extern "C" ChoiceCollection *func_001b7cf8(ChoiceCollection *)` becomes `ChoiceCollection::~ChoiceCollection()` (same body), like the two native destructors already in the unit. |
| `src/game/common/top_bg_panel_set_all_slots_enabled.cpp` | `func_0017a9b4` | game | `WidgetSlot *` → `SelectionCell *` (type only). |
| `src/game/common/top_bg_panel_set_slot_enabled.cpp` | `func_0017a71c` | game | `WidgetSlot *` → `SelectionCell *` (type only). |

The four carried-fix units are listed in **Carried post-review fixes**.

Removed: the five retired sources of the moves.

## Shared layouts and headers (`9` modified, `1` new)

| Header | Change |
|---|---|
| `nw/ut/ut_Inlines.h` | Pinned upstream header; dated modification notice. `RoundUp(ValueT*, unsigned int)`, `RoundDown(ValueT*, unsigned int)` and `AddOffsetToPtr(void*, T)` lose the `inline` keyword (plain function templates; bodies unchanged); a site comment at each. **Output-shaping, justified by bytes** (as c047 justified `nn::math::Clamp`): measured with the unchanged upstream `Alloc`/`RecordState` bodies under `middleware`, the upstream text (`inline` on all three) loads `m_TailAllocator` before the rounding arithmetic (Alloc's head path loads it with `m_HeadAllocator` in one `ldm`), where retail loads it after: **Alloc 12 differing rows, RecordState 6**. Every proper subset of the three without the keyword still mismatches Alloc (RoundUp only 7 rows, RoundDown only 5, AddOffsetToPtr only 13, RoundUp+RoundDown 4, RoundUp+AddOffsetToPtr 8, RoundDown+AddOffsetToPtr 15; RecordState matches once `RoundUp(ValueT*)` loses it); all three without it: both MATCH. No other overload is changed. |
| `game/input_device.h` | `struct ResetStateData` grows from the 9-byte prefix used by `func_0010c480` to the full 0x20-byte header: `reserved00` → `capacity`, `reserved06[2]` → `unsigned short draw_count`, new `reserved09[3]`, `draw_flags`, `commands`, `command_size`, `command_capacity`, `text_color_offset` (no source used either old field name). New 44-byte `struct DisplayGlyphRecord` (only its size is used). [INFERENCE] names; the comments cite the layouts of the NintendoWare twins `nw::font::DispStringBuffer` (pinned `font_DispStringBuffer.h:22`) and `internal::CharAttribute` (`:12`), which they equal field for field. |
| `game/sized_buffer.h` | `func_0011481c` and `func_0010c4f4` retyped from `struct SizedBuffer` (an unrelated 12-byte object of `game/object_pool.h` whose +8 word is a size; this buffer has a byte flag there) to `struct ResetStateData`, so the buffer has one model. |
| `game/command_capture.h` (**new**) | The one definition of the 32-byte `struct CommandCapture` (from the accepted `command_capture_record.c`): `reserved00`, `count`, `long long first_tick`, `long long second_tick`, `float reserved18`, `unsigned char reserved1c`, `reserved1d[3]`, and the `func_001c218c` prototype. [INFERENCE] tick names: the uncredited `func_0010ace8` stores `svcGetSystemTick` results at +8 and +0x10. |
| `game/exclusive_access.h` | Carried fix c047 b-F01: the svc 0x22 wrapper at `0x00185108` is declared as `func_00185108` (was its project label `CTR_SVC_ArbitrateAddress`); the arbiter comment names `func_0010be58` instead of the label `CTR_OS_InitializeAddressArbiter`. |
| `game/character_panel.h` | `~CharacterPanel()` declared; the C declaration of `func_001b63ec` removed. |
| `game/selection_components.h` | `~W19SelectionPanel()` declared. |
| `game/selection_collections.h` | Inline constructors (two shaping spellings, commented) and declared destructors for `SelectionSet2` and `W6HandlePanel10`; `~ChoiceCollection()`; the C declarations of `func_001aced0`, `func_001ad288`, `func_001b7cf8` removed. |
| `game/selection.h` | `W6Selector`'s `reserved00[0x1c]` becomes `bits_per_word`, `word_count`, `masks[5]` (offsets of `handle` +0x1c and `resources` +0x20 unchanged; the only other accepted user, `func_00174210`, reads those two); inline constructor (shaping spelling commented) and declared destructor; `SelectorReference()` clears the event pointer. |
| `game/screen.h` | Includes `game/selection_collections.h` (`SelectionCell`, placement new, the allocation tag `data_002232d5`); `TopBgPanel::slots` retyped to `SelectionCell *[24]` with inline constructor and declared destructor; `ProgressSlot()` and the `ProgressPanel` inline constructor and declared destructor. The other `TopBgPanel` users (`top_bg_set_pair.c`, `top_bg_set_slot.c`, `top_bg_show_thunk.c`, `scene_component_slot54_tick.c`) do not touch `slots`. |

**`FrameHeap` private members (qualification, link-shaping).** `AllocFromHead`/`AllocFromTail` are defined with
the `inline` keyword, at their upstream places (after `Alloc`, before `RecordState`), and the source says why.
Compiled as the upstream text (no keyword), `Alloc` and `RecordState` are byte-identical before linking (packager
object comparison), but the object also defines both members out of line: the image has no copy of either
([INFERENCE] armlink removed the unreferenced sections), v20 has no rule for that, and the in-place link refuses
the unbound `_ZN2nw2ut9FrameHeap13AllocFromHeadEji`. No spelling without the keyword avoids the out-of-line copy
short of defining them in the class in the pinned `ut_FrameHeap.h`. fable-lane2 had them before their callers;
the upstream order also MATCHes and is used.

**One model per object.** `SizedBuffer` keeps its own users (`func_001932d8`, `game/object_pool.h`); the text
display buffer is only `ResetStateData`. `CommandCapture` now has one definition. `TopBgPanel` cells and the
selection cells are one 4-byte `SelectionCell` type, matching the 4-byte allocations of the inlined constructors;
`WidgetSlot` (0x34 B) remains for the objects that are that size.

**Library identities (rule 13).** `func_0011481c` keeps its address name and the C view, like its accepted
siblings `func_0010c504` (size), `func_0010c480` (clear) and `func_0010c4f4` (placement wrapper) in `src/sdk/font`:
a native spelling against `include/nw/font/font_DispStringBuffer.h` also reproduces the bytes (fable-lane1) but
would put `nw::font` names on the CTR-SDK copy and alias the accepted C providers (`func_00122350`,
`func_0010c4f4`, `func_0010c504`). The struct tags are project C names ([INFERENCE], not emitted); no library
identity is claimed. `frame_heap_release_lock`/`_unlock` are the accepted removed-helper names of the
FreeByState unit (inherited).

## `config/names.json`

**+15 / −4** keys (2,527 → 2,538):

- Added `_ZN2nw2ut9FrameHeap5AllocEji` (`0x001383e8`): pinned `ut_FrameHeap.cpp:45`, declared
  `include/nw/ut/ut_FrameHeap.h:34`; matched body (0xb8).
- Added the destructor names of the eight getters' classes, each evidenced by the `__aeabi_atexit` registration
  literal in its getter: `_ZN14CharacterPanelD1Ev`/`D2Ev` (`0x001b63ec`), `_ZN13SelectionSet2D1Ev`/`D2Ev`
  (`0x001aced0`), `_ZN15W6HandlePanel10D1Ev`/`D2Ev` (`0x001ad288`), `_ZN13ProgressPanelD1Ev`/`D2Ev` (`0x001af304`),
  `_ZN16ChoiceCollectionD1Ev`/`D2Ev` (`0x001b7cf8`), `_ZN10TopBgPanelD1Ev`/`D2Ev` (`0x0015eba4`) (matched bodies;
  D2 = same-entry alias, no virtual bases), `_ZN17W19SelectionPanelD1Ev` (`0x001ae9e4`) and `_ZN10W6SelectorD1Ev`
  (`0x001af554`) (kind `unmatched_function`: bodies uncredited; bound because the getters' literals relocate to
  them).
- Removed the four game labels these replace: `SelectionSet2_Dtor`, `W6HandlePanel10_Dtor`,
  `ChoiceCollection_Dtor`, `TopBgPanel_Dtor` (their evidence named the retired sources).
- `CTR_SVC_ArbitrateAddress` (`0x00185108`) stays as an existing label; no source references it any more.

No library-internal project name is added. `readability_report.py --check`: PASS.

## `ORIGINAL BUG:` comments (c048 rule)

Applied as stated in `docs/known-issues-c048-snd-native-views.md` (an unchecked use the original code performs
for input the function accepts, trigger stated exactly; assertions do not count; callers not expected to supply
the trigger noted as `[INFERENCE]`):

- `FrameHeap::Alloc` / `AllocFromHead` / `AllocFromTail` (in the new unit): **three labels.** A size above
  `0xfffffffc` rounds up to 0 and the request succeeds with a zero-byte block; in `AllocFromHead` an alignment
  of 0 makes `RoundUp` return 0 (NULL block, `endAddress = size`: the tail test passes for a size not above the
  tail, `FillAllocMemory` gets `size - m_HeadAllocator`, the head moves to address `size`, NULL is returned), and a
  size carrying `newBlock + size` past `0xffffffff` passes the tail test whenever the wrapped end is not above
  the tail; in `AllocFromTail` a size above the tail address wraps to a high address that passes the head test
  and becomes the new tail and the returned block. Each label says `[INFERENCE]` the program's callers are not
  expected to supply the trigger. A non-power-of-two alignment is not labelled: the rounded block stays inside
  `[head, head + alignment - 1]` and the bounds test still holds. `RecordState` passes fixed arguments (16,
  `MIN_ALIGNMENT`).
- `func_0011481c` writes only the 0x20-byte header into caller storage; the record and bitmap sizes it derives
  from `count` use the same arithmetic as the accepted size function `func_0010c504`. No label.
- `func_001c218c`, the eight getters and the moved destructors: no unchecked use (the destructors test every
  slot pointer). **Withdrawn:** `quad_slot_owner_destroy.c`'s "owner is not null-checked" label; the receiver of
  `ProgressPanel::~ProgressPanel()` is the static object of its getter (registered with `__aeabi_atexit`), so
  the described misbehaviour is not reachable.

## Reopened removed-helper (R1) callers

Every `include/` change reopens all removed-helper callers: the **65** of the composed base (seq 40 + c048) plus
the **2 new** `FrameHeap` functions, which call the FreeByState release hooks
(`src/models/func_0013f06c/frame_heap_unbound_hooks.c`, `--extra-source`), as `func_0013f06c` does:
**67 functions in 64 units, 123 rows, 29,380 B** (seq 40 + c048: 65 / 63 / 119 / 29,056 B).
Each row is **QUALIFIED [INFERENCE]**: the selected `armlink5-inline-branchnop-v20` R1 rewrites establish the
surviving instructions only, not the historical existence, identity or outlining of the removed candidate-only
helpers. In the candidate build receipt every linker-rewrite row of the 332 functions that had rows in c048's
prepare build `build/c048-snd-native-views-a` (receipt `accept/c048-snd-native-views/receipts/`) is equal in
caller, rule, offset, target, word, removed symbol, size and helper unit (object paths and link-order
`section_index` aside; the moved units' rows compared at their new paths); the only additions are the 10 new
functions with rows: the 4 R1 rows above and the 2 runtime `inline_nop` rows of each of the eight getters
(targets `0x00164e3c`, [INFERENCE] the `__aeabi_atexit` registration, and `0x00215ec4` `__cxa_guard_release`, as
in the accepted getters `func_001b6400`/`func_001b44fc`; no removed callee), 342 functions in all. Columns:
caller, catalogue size, source, removed helper(s) with byte offsets in the caller.
`func_0010be58` is also a carried-fix unit (below). The unchanged `func_0015f890` explicitly installs the
`ItemPage` dispatch table at `00223508` (`func_00172f50` consumes the destructor slot): qualified project-side
table reconstruction, not proof of the historical C++ type or a new native vtable alias. Inherited
output-shaping qualifications of these rows (seq 37 list: `func_001a40bc`, `func_001a0250`, `func_001b8c14`,
`func_001de2c0`, `func_001616f8`, `func_001bc5ac`, `func_00179ad8`, `func_001ddfb4`) are unchanged.

| Caller | Size | Source | Removed helper and call offsets |
|---|---:|---|---|
| `func_0010be58` | 60 B | `src/models/func_0010be58/func_0010be58.c` | `result_failure_bits` (inline_insn: +0x24) |
| `func_00112628` | 36 B | `src/models/linear_buffer/func_00112628.c` | `InitializeLinearBufferAllocator` (inline_insn: +0xc) |
| `func_00112b5c` | 36 B | `src/models/linear_buffer/func_00112b5c.c` | `InitializeLinearBufferAllocator` (inline_insn: +0xc) |
| `func_001131d4` | 36 B | `src/models/linear_buffer/func_001131d4.c` | `InitializeLinearBufferAllocator` (inline_insn: +0xc) |
| `func_00134190` | 124 B | `src/wave20/func_00134190.cpp` | `destroy_text_writer_copy` (inline_nop: +0x60) |
| `func_001383e8` | 184 B | `src/nw4c/ut/ut_FrameHeap_Alloc_RecordState.cpp` | **new:** `frame_heap_release_lock` (inline_nop: +0x20); `frame_heap_release_unlock` (inline_nop: +0xac) |
| `func_0013f06c` | 164 B | `src/models/func_0013f06c/func_0013f06c_unbound.cpp` | `frame_heap_release_lock` (inline_nop: +0xc); `frame_heap_release_unlock` (inline_nop: +0x90) |
| `func_0013f110` | 140 B | `src/nw4c/ut/ut_FrameHeap_Alloc_RecordState.cpp` | **new:** `frame_heap_release_lock` (inline_nop: +0xc); `frame_heap_release_unlock` (inline_nop: +0x78) |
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

- **Extensions.** No new function, moved function or new header uses an ARMCC extension (no `__forceinline`,
  `__inline`, `__declspec(noinline)`, `__softfp`, `__weak`, `__svc`, CP15 register, intrinsic, register pinning
  or asm); fable-lane1's `static __inline` helpers in `func_0011481c` are plain `static` (same bytes). Revised
  units: `command_capture_record.c` keeps its accepted direct `__forceinline` (`recordCount`). Includers of
  `game/exclusive_access.h` (`func_0012e560`, `func_0012e620`, `func_00136714`, `func_00186424`, `func_0019ec14`,
  `func_00145da8`, `func_00182280`, `func_001863b0`, `func_0011359c`) keep `__ldrex`/`__strex`/`__clrex`
  (approved intrinsics); `func_0010be58` now includes the header in C, where only the C declarations apply.
  `game/screen.h` keeps its existing `static __forceinline widget_display`. Reopened unchanged R1 callers with a
  direct `__forceinline`: `func_001b8908`, `func_001bdc7c`, `func_001c09e8`, `func_001e52a8`, `func_001b8424`;
  `func_00214d18` keeps `__schedule_barrier()`. Each such row is QUALIFIED.
- **Carried extension inventory (c046 b-F02).** `func_0013e2b8` (`src/sdk/misc/ac_ipc_00240042_add_deny_ap_type.c`:
  CP15 thread-local register, `__svc(0x32)`, `__schedule_barrier`, forced-inline IPC helpers) and `func_001f5944`
  (`src/sdk/snd/ndsp_publication_event_init.cpp`: `__schedule_barrier`) belong in the seq 39 inventory. Neither
  includes a header modified here, so neither is reopened by this checkpoint.
- **Dispatch tables.** No new or moved unit defines, installs or calls through an explicit table.
- **v20 and literal v1.** No rewrite row of an existing function changes (above). New rows: the 4 R1 `inline_nop`
  rows of the `FrameHeap` pair and 2 `inline_nop` rows in each getter (`__aeabi_atexit` registration and guard
  release erased by armlink, as in the accepted getters). The one literal-rebinding unit
  (`descriptors_question_prompts.cpp`) and every U1/special-member record equal c048's prepare build (object path
  and section index aside); the new and moved units have no literal rebinding and no U1 record. No model
  transition.

## Caller-contract audit (`tools/argcheck.py`)

Composed ledger (seq 40 + c048 + c049), flock'd: exits 2 with the inherited review list; summary **3,265
functions, 103 issues, 60 flagged, 593 notes, 903 unchecked** (c048's composed run: 3,253 / 103 / 60 / 590 / 897).
Compared per function and kind (declaration lines ignored) with c048's run: **no issue added or removed**; three
notes added, all `declared_inputs_not_observed` on the retyped buffer pair, which the new C unit now lets argcheck
parse (before, only the unchecked C++ unit `func_0010c4f4.cpp` declared `func_0010c4f4`):

- `func_0010c4f4` r0 (`game/sized_buffer.h`), site `0x001022b4` in the uncredited `func_00102074`: **adjudicated
  false positive.** r0 there is the result of the allocation call immediately before, which ends the previous
  basic block; the audit only looks for writes inside the call-site block.
- `func_0011481c` r0, r1 (once per prototype: `sized_buffer.h` and the definition): its only call is the tail
  branch from `func_0010c4f4`, which passes both arguments through unchanged. Expected for a tail-only callee.

The other new functions are C++ units (unchecked) or have no credited C caller site with a finding.

## Carried post-review fixes

From **Post-review corrections (seq 39 finalize)** in `docs/known-issues-c046-wave6.md` and **(seq 40 finalize)**
in `docs/known-issues-c047-fable-wave1.md`. Each edit keeps its unit and every includer MATCHing.

| Item | Source | Change |
|---|---|---|
| c047 b-F01 | `include/game/exclusive_access.h` | svc 0x22 wrapper declared `func_00185108` (was the label `CTR_SVC_ArbitrateAddress`); both arbitration helpers call it. Reopens its 9 includers (above) and `func_0010be58`; all re-MATCH. |
| c047 a-F02 | `src/sdk/os/os_critical_section_leave.cpp` (`func_00182280`) | Its value-returning helper is renamed `negate_and_read_counter`; `os_critical_section_release_all.cpp` keeps `negate_counter` (returns nothing). Not emitted; same bytes. |
| c047 a-F03 + note | `src/checkpoint10/collect-r2/func_0011359c.cpp` | Comment cites `src/sdk/os/os_mutex_try_lock.c` (was the pre-r002 path `src/sdk/func_0010be14.c`) and says the `(unsigned *)` view of the `int *` parameter is this unit's own accepted spelling while the header's helpers convert values, not pointers. Comment only. |
| c047 note | `src/models/func_0010be58/func_0010be58.c` | The duplicate `extern CtrHandle data_00243128;` is dropped; the unit includes `game/exclusive_access.h`, its one declaration. Still MATCH (with its R1 helper `result_failure_bits.c`). |
| c047 note | `include/game/exclusive_access.h` | The arbiter comment named the project label `CTR_OS_InitializeAddressArbiter`; it names `func_0010be58`. |
| c046 a-F01 / b-F01 | `src/engine/layout/display_set_handle_color.c` (`func_00175ab8`) | Both output-shaping spellings commented, re-probed here: the dispatch passes the stored `handle->color[0..3]` bytes (the incoming-argument spelling compiles to 0xd0 bytes against 0xd4), and `set_handle_color` stays a separate static function (its body written in `func_00175ab8` mismatches from +0x15). |
| c046 b-F02 | (this document) | `func_0013e2b8` and `func_001f5944` extensions listed under **Extensions**. |

Not addressed (no byte effect; recorded notes only): c047's other notes on its own document (note count, R1
header row, base text, assertion wording, `StepUpdater` comment, `CTR_OS_*` labels kept `unmatched_function`);
c046's `func_00193a8c` command-cursor retyping (a later packet), `func_00165420` cast spelling, `CharacterPanel`
destructor note (**resolved here**: `CharacterPanel` now has a C++ destructor), `W6ListGroup` and
`AllocationSystem` notes, `func_00130e24`'s local union.

## Targets not packaged

| Item | Lane | Reason |
|---|---|---|
| `MmlParser::CommandProc` `0x001f30ec` and its `snd_MoveValue.h`/`snd_CurveLfo.h` overlays | fable-lane2 | An experiment, not a staged match: blocked by the linker model (null D1/D0 vtable cells) and opaque `nw::snd` driver layouts (lane MANIFEST). |
| `nw::lyt::Pane::Pane(const res::Pane *)` `0x0016b120`, `func_001927b8` | fable-lane1 | Held / dropped in c047 (unchanged reasons there). |
| `func_001b4310` and `game/w11_control.h` | fable-lane3 | In progress in the lane's private root; not in its MANIFEST. |

Nothing assigned to this checkpoint was dropped. The lanes' near misses (`remaining` in each MANIFEST) are not
matches and are not listed here.

## Gates (composed seq 40 + c048 + c049)

- `tools/match.py` (frozen profiles, v20, literal v1; R1 helper units as `--extra-source`): **MATCH** for all
  11 candidate units (12 new + 5 moved functions), the 5 revised and 4 carried-fix units, all 64 R1 caller units
  and every unit that includes a modified header: **1,376 units / 1,452 functions, 0 failures**. The 23
  removed-helper units (`functions: []`) among the includers are not matchable alone; each is compiled and
  linked as the `--extra-source` of its R1 callers, which MATCH.
- `tools/interfaces.py check --matches <composed> --allow-unchecked-cpp`: 3,173 units, 2,043 checked, 1,130
  unchecked (C++); **0 disagreements, 0 policy findings** (ODR agreement covers the header classes).
- `tools/argcheck.py` (flock'd): as above; no new issue.
- `tools/readability_report.py --check`: PASS.
- One serialized fresh candidate build on this composition, `pk-c049-wave7-try1`: **PASS, 3,265 / 4,545
  functions; 447,376 / 1,120,082 B**; `credited_functions_exact`, `code_bin_identical`, `exefs_code_identical`;
  its receipt's source hashes (3,173 units), `config/names.json` hash and header hashes (804 headers) equal the
  committed files. It compiles every unit of the composed ledger, so every header dependent re-MATCHes in it too.
- `git diff --check` clean; no ROM bytes, keys, disassembly or compilers committed.

## Header-dependent units

Ten modified or new headers. Units of the composed ledger whose `#include` closure reaches one (static
resolution, may over-approximate): **1,387 units**: the 11 candidate units, 9 revised/carried-fix units, 23
removed-helper units and **1,344 accepted units outside the review scope** (1,412 functions; 50 of them R1
caller units), all re-MATCHed above.

| Header | Composed includers |
|---|---:|
| `include/nw/ut/ut_Inlines.h` | 1,351 |
| `include/game/selection_collections.h` | 890 |
| `include/game/screen.h` | 882 |
| `include/game/selection.h` | 468 |
| `include/game/character_panel.h` | 137 |
| `include/game/selection_components.h` | 107 |
| `include/game/input_device.h` | 19 |
| `include/game/exclusive_access.h` | 10 |
| `include/game/command_capture.h` (new) | 2 |
| `include/game/sized_buffer.h` | 2 |

`selection_collections.h` reaches 890 units because `screen.h` now includes it. fable-lane2 and fable-lane3
also compared objects: every accepted includer of their headers compiled to an identical object with and
without the change, except the units these lanes replace. The per-header lists are in the packager's private
`scratch/pk/c049/includers_all.json`.

## Coordination

- c048 (staged, under review): no shared function, unit, move, name key or modified header; it is inside the
  composed base of every gate above.
- c044-linklist-native (HELD): no shared header.
- Linker model v22 (in progress): `FrameHeap`'s `inline` qualification is the out-of-line-copy elimination that
  armlink performed; a rule dropping unreferenced emitted functions would let the upstream text stand.

## Post-review corrections (seq 42 finalize)

Both blind reviews (`claude-c049-a`, `claude-c049-b`) returned `PASS_WITH_QUALIFICATIONS` with no blocker or major finding. Open items, none with a byte effect:

- **a-F02:** `0x001383e8` is now the native `nw::ut::FrameHeap::Alloc`, but `game/cleanup_registry.h` still declares it as the C function `func_001383e8(struct FrameHeap *, …)` and the accepted `func_001d995c` calls it that way; the native form (`context->heap->Alloc(...)` with an `nw::ut::FrameHeap *` field) matches in all three affected units and replaces the declaration in the next functions checkpoint.
- **a-F01:** the `ut_Inlines.h` notice says no accepted unit expands the three templates; `func_00183d3c`, `func_0014077c` and `func_00146678` do, and match with and without the keyword.
- **a-F03 / b-F01:** the base text describes c048 as staged on seq 40 (the base is seq 41 plus the v1.24 adoption); `func_0011481c`'s "game/sdk: 18 rows" is the sdk count (game gives 22); the getters' `__aeabi_atexit` target is `0x00164ebc`, not `0x00164e3c`.
- **b-F02:** the includer count is 1,291 units (`ut_Inlines.h` 736 compile-time includers, not 1,351), and the "outside the review scope" figure counts 50 in-scope R1 caller units.
- **Notes:** `func_001c218c` is a compiler-generated element constructor (the static initializer `func_001f5258` passes it to `__aeabi_vec_ctor_nocookie_nodtor`); FrameHeap's "upstream body unchanged" omits the LockHeap/UnlockHeap → project-hook substitution, and the out-of-class `inline` on AllocFromHead/AllocFromTail is ill-formed (no diagnostic required) in other units that include the header; `TopBgPanel : HandleCollection<SelectionCell, 24>` also matches `func_0015eae0`, so the per-class two-step constructors are a choice; `CommandCapture` +0/+4 play parallel roles; `ResetStateData` keeps its old tag and field names while modelling the whole display-string buffer header.
