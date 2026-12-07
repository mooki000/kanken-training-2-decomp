# Known Issues — `c031-wave4-hwr-misc`

## Scope & Summary

`c031-wave4-hwr-misc` lands **`10`** brand-new Phase 2 functions (**`+3,924 B`**) on top of finalized **Seq 27 (`c029-deliv-b-v20-r15`, `62dfa127c`)** under the already-live **`armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`** models (bringing LIVE progress to **`3,103 / 4,545` functions (`68.27%`)**, **`404,004 / 1,120,082 B` (`36.07%`)**):

### 1. PUX HWR 2.0.1 Unblock & `HwrContext` Retirement (`+4` functions / `+1,832 B`)
- **Retires overlapping aggregate `struct HwrContext data_00243834`** completely (`0` remaining code/type declarations) onto **20 non-overlapping zero-initialized `.data` globals** (`data_00243834..data_0024385c`, `0x2c` = 44 bytes, `0` gaps, `0` overlaps) owned once by `src/hwr/hwr_collect_candidates.c`.
- **Retires `src/wave17/func_00156f04.c`**, moving `func_00156f04` into its true `.data`-owning translation unit `src/hwr/hwr_collect_candidates.c`.
- **New matches (`4` pure C, `middleware` profile):**
  - `func_0014db64` (`src/hwr/func_0014db64.c`, `196 B`)
  - `func_00156f74` (`src/hwr/hwr_collect_candidates.c`, `292 B`)
  - `func_0015c9a4` (`src/hwr/func_0015c9a4.c`, `272 B`)
  - `func_0017d214` (`src/hwr/func_0017d214.c`, `1,072 B`)
- **Revised existing HWR units (`3`):** `src/hwr/hwr_collect_candidates.c` (`func_00156f04`, `func_00157098`), `src/hwr/hwr_decode_encoded_strokes.c` (`func_0015d548`), `src/hwr/hwr_get_char_class_mask.c` (`func_0017b178`).
- **Headers (`2`):** `include/game/hwr_image.h` (`struct HwrImage` promoted from local TU definition; `HwrOutputState::count` signed `int`), `include/game/hwr_runtime.h` (`HwrCharBucket` radical-tree fields, C/C++-uniform `struct HwrStroke { unsigned short count; struct HwrPoint points[256]; }`, 20 non-overlapping HWR `.data` globals, and promoted HWR prototypes).

### 2. Cast-Free `DisplayRegistration`, APT Callback, OS Memory/Heap, ECD Copy & Audio Tag Release (`+6` functions / `+2,092 B`)
- **`DisplayRegistration` cast-free upgrade (`+2` functions / `+1,112 B`, `game` profile):**
  - Upgraded `DisplayRegistration::object` in `include/game/display_animation.h` from `struct DisplayObject *` to `struct BoundDisplayObject *`, eliminating all `(struct BoundDisplayObject *)` downcasts from both new units (`src/game/menu/menu_calendar_slot_show_pos.c` `func_0016fcdc` `556 B`, `src/game/user/user_select_top_slot_show_pos.c` `func_001c32f4` `556 B`) and revised `src/game/exam/exam_new_badge_show.c` (`func_001c1ddc`) + `src/game/exam/exam_new_badge_apply_state.c` (`func_001c1e6c`).
- **APT priority-ordered notification registration (`+1` function / `+212 B`, `middleware` profile):**
  - `func_00146590` (`src/sdk/apt/apt_register_callback_node.cpp`), adding `ServiceCallbackNode::priority`, `ServiceCallbackState::notifications_tail`, and non-overlapping `bss_0049eeac` (`StreamMutex`, `0x49eeac..0x49eeb7`, cleanly between 24-byte `bss_0049ee94` and `bss_0049eeb8`) to `include/game/service_callbacks.h`.
- **OS device memory & heap setup (`+1` function / `+248 B`, `middleware` profile):**
  - `func_00106f00` (`src/sdk/os/os_setup_device_memory_and_heap.c`), sibling of accepted `src/sdk/os/os_setup_device_memory.c`, promoting `func_0010be94` to `include/game/memory_arena.h`.
- **ECD buffer copy (`+1` function / `+216 B`, `game` profile):**
  - `func_00111114` (`src/engine/archive/ecd_copy_buffer.c`), promoting `func_00111114` to `include/game/runtime.h` and removing the redundant inline declaration from `src/engine/archive/archive_func_001110f0.c` (`func_001110f0`).
- **Audio manager tag-stack release (`+1` function / `+304 B`, `game` profile):**
  - `func_0012d1d8` (`src/engine/audio/audio_manager_release_tags.c`), unifying `TaskRuntime::tags[48]` + `reservedcc[0x10c - 0xcc]` into `int tags[64]` (`0x100` bytes right before `bgm` at `+0x10c`) and promoting `func_00138cdc`/`func_00138d30` in `include/game/task_runtime.h`, plus updating `src/engine/scene/scene_func_00135054.c` to include `game/scheduler.h`.

## Documented ARMCC Compiler Extensions (`docs/rulings/2026-10-17-armcc-extensions.md`)

Zero directly touched or newly added units in `c031-wave4-hwr-misc` use `__svc`, CP15 named registers, `__current_pc`, `__inline`, `__asm`, or `__packed`. The following directly touched units use permitted ARMCC extensions and require `QUALIFIED` review rows:

1. **Direct `__forceinline` (`3` directly touched functions):**
   - `func_0016fcdc` (`src/game/menu/menu_calendar_slot_show_pos.c`): `static __forceinline` helpers `set_slot_position`, `show_all`
   - `func_001c32f4` (`src/game/user/user_select_top_slot_show_pos.c`): `static __forceinline` helpers `set_slot_position`, `show_all`
   - `func_001c1e6c` (`src/game/exam/exam_new_badge_apply_state.c`): `static __forceinline` helper `set_registration_active`
2. **`__attribute__((used))` (`HWR_SESSION_DATA`) (`1` unit / `3` functions):**
   - `src/hwr/hwr_collect_candidates.c` (`func_00156f04`, `func_00156f74`, `func_00157098`): `#define HWR_SESSION_DATA __attribute__((used))` retains all 20 non-overlapping zero-initialized `.data` globals (`0x00243834..0x0024385f`, `0x2c` bytes) in one contiguous `.data` section under ARMCC `--split_sections` so section-base offsets match without any overlapping aggregate.

*(Any unchanged existing functions reopened in `accept.new_functions(...)` solely because of shared header edits retain their prior finalized ARMCC extension qualifications if applicable.)*

## Linker & Literal Model Scope (`armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`)

- **New Phase 2 functions (`10`):** `0` `branchnop`, `0` `inline_nop`, `0` `inline_insn`, `0` `R1`, `0` `L1`, `0` `U1`.
- **Revised directly touched functions (`6`):**
  - `func_00156f04` (`src/hwr/hwr_collect_candidates.c`): retains its pre-existing `1` `inline_insn` rewrite on `func_001c7a1c` from retired `src/wave17/func_00156f04.c`.
  - `func_001110f0` (`src/engine/archive/archive_func_001110f0.c`): retains its pre-existing `1` `branchnop` rewrite.
- **Unchanged full-ledger model uses outside directly touched units:** The complete builds retain the unchanged Seq 27 `v20` + `L1` model actions (`21` U1 actions + `21` own-unwind companions, `45` removed-helper records, and `1` literal rebinding).

## Preserved `ORIGINAL BUG:` Comments (`12` directly touched files)

- `src/hwr/func_0014db64.c` (`func_0014db64`): `data_00243854` and `data_00243854->table` (`data_00243858`) are not null-checked; `data_00243822` is not bounds-checked against `bss_004c110c` capacity or table bounds.
- `src/hwr/func_0015c9a4.c` (`func_0015c9a4`): `data_0024385c` is not null-checked; `out` is not bounds-checked against `bss_004dff4c`; a zero `stroke_lengths[s]` entry causes unbounded traversal.
- `src/hwr/func_0017d214.c` (`func_0017d214`): `node`, `node->left`, `node->right`, and `data_0024385c` are not null-checked; `first_stroke + k` is not bounds-checked; leaf-list sentinel uses `(const struct RecognitionCandidate *)-1`.
- `src/hwr/hwr_collect_candidates.c` (`func_00156f74`, `func_00157098`): `data_0024385c` is not null-checked before `stroke_count` reads; `data_00243850 += stroke->count * 2` can wrap `unsigned short` after exceeding `0x100`.
- `src/hwr/hwr_decode_encoded_strokes.c` (`func_0015d548`): continuation loop does not recheck the 2046-byte limit before reading subsequent coordinate pairs.
- `src/hwr/hwr_get_char_class_mask.c` (`func_0017b178`): `data_00243854` and `data_00243854->entries` are not null-checked; `(1 << ((e->flags & 0x7f) - 1))` is UB if `(e->flags & 0x7f)` is 0 or > 31.
- `src/game/menu/menu_calendar_slot_show_pos.c` (`func_0016fcdc`): `slots`, `bss_00290e2c[index]`, and `slot->object` in `set_slot_position` are not null-checked.
- `src/game/user/user_select_top_slot_show_pos.c` (`func_001c32f4`): `slots`, `bss_00290fc4[index]`, and `slot->object` in `set_slot_position` are not null-checked.
- `src/game/exam/exam_new_badge_apply_state.c` (`func_001c1e6c`): `slots` and `data_0023efdc[index]` are not null-checked and `index` is not bounds-checked.
- `src/game/exam/exam_new_badge_show.c` (`func_001c1ddc`): upper-bound check accepts negative indices; null `slot->object` is dereferenced.
- `src/sdk/apt/apt_register_callback_node.cpp` (`func_00146590`): `node` is not null-checked before dereferencing `previous`/`next`/`priority`.
- `src/engine/archive/ecd_copy_buffer.c` (`func_00111114`): `destination`, `source`, `func_0019d798` result, and `bss_002d4270.buffer` are not null-checked; header length not checked against `size` or destination capacity.
- `src/engine/audio/audio_manager_release_tags.c` (`func_0012d1d8`): `bss_0029f540.tag_count` is not upper-bounds-checked against the 64-slot `tags` array before indexing `tags[tag_count]`.
