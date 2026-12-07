# Known Issues — `c036-wave2-authors`

## Scope & Summary

`c036-wave2-authors` is staged on top of main `42a1374d9`, which holds the staged (unfinalized) sources of
**`c035-stockpile-wave1-r2`**; it is composed and gated over `config/matches.json` (Seq 28) plus
`config/candidates/c035-stockpile-wave1-r2.json` (composed first) plus this checkpoint's candidates, under the
live models **`armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`** (gates v1.23 also admit
`armlink5-inline-branchnop-v21`; this checkpoint stays on v20). It packages the second wave of author matches
(`scratch/claude-int/INTAKE.md` plus the `matched` entries of the still-running authors' manifests at packaging
time).

It lands **`8`** brand-new Phase 2 functions, **`+4,404 B`** (per-function sizes from `config/catalogue.json`).
If finalized after c035-r2 as prepared, progress would move from the c035-r2 projection `3,134 / 4,545`
functions (`68.95%`) and `412,404 / 1,120,082 B` (`36.82%`) to **`3,142 / 4,545` (`69.13%`)** and
**`416,808 / 1,120,082 B` (`37.21%`)**. These are projected candidate totals, not LIVE progress; the packager's
candidate build `pk-c036-wave2-authors-r2base-try1` reports exactly these credited totals (`PASS`, `code.bin`
and ExeFS `.code` identical).

**Review footprint: `63` functions** = `8` new + `1` revised existing unit (`func_0011f6c8`, declaration only) +
`54` reopened unchanged R1 callers. The composed ledger has **`56`** R1 callers: the `54` of the c035-r2 ledger
and `2` new ones (`func_001690a8`, `func_001a40bc`).

### New functions

| Function | Size | Profile | Source | Author | Name |
| --- | ---: | --- | --- | --- | --- |
| `func_00140970` | 80 B | `middleware` | `src/nw4c/snd_WaveArchiveFileReader__InitializeFileTable.cpp` | claude-snd | `nw::snd::internal::WaveArchiveFileReader::InitializeFileTable()` |
| `func_001690a8` | 592 B | `game` | `src/game/question/question_handwriting_refresh_item.c` | claude-a4-mid-low | `func_001690a8` |
| `func_001e5194` | 276 B | `game` | `src/game/scenes/scene_14_update.cpp` | claude-a1-scenes-twins | `NameEditScene::onUpdate()` |
| `func_001e489c` | 2,296 B | `game` | `src/game/scenes/scene_14_enter.cpp` | claude-scene-nearmiss | `NameEditScene::onEnter()` |
| `func_001a40bc` | 764 B | `game` | `src/game/scenes/scene_09_init.cpp` | claude-scene-nearmiss | `TrainingScene::onInit()` |
| `func_0014ae4c` | 104 B | `game` | `src/sdk/os/os_memory_block_arena_unlink.cpp` | claude-small-nm | `func_0014ae4c` |
| `func_001c3670` | 192 B | `game` | `src/game/scenes/user_select_create_slot_assets.cpp` | claude-small-nm | `func_001c3670` |
| `func_0012d680` | 100 B | `sdk` | `src/sdk/misc/am_ipc_10070102_list_dlc_ticket_infos.c` | claude-small-fresh | `func_0012d680` |
| **Total (8)** | **4,404 B** | | | | |

New uncredited R1 helper unit (`functions: []`, removed by the linker model):
`src/game/common/question_item_accessors.c` (`tier4_item_hint_detail_text`, `tier4_item_name_count`).

Profiles are unique: each unit was also compiled under the other frozen profiles and mismatches there
(`func_00140970` under `game`/`sdk`, `func_0014ae4c` under `middleware`/`sdk`, `func_0012d680` under
`game`/`middleware`, `func_001c3670` under `middleware`). The game-profile unit under `src/sdk/os/` follows its
accepted neighbours and callers `os_memory_block_arena_free.c` (`func_00148004`) and
`svc_unmap_memory_block_checked.c` (`func_0018f6c8`), both `game`.

## Held-Contract Residue Discharged (`docs/rulings/2026-10-25-held-contract-residue.json`)

Three new functions are on the ruled residue list. Each is reopened through this ordinary checkpoint with the
evidence below; no rule is relaxed.

- **`func_001e5194` (`NameEditScene::onUpdate`) and `func_001e489c` (`NameEditScene::onEnter`).** Their residue
  pointers are the scene-native classification records (VFE/key-function owner of the scene classes; private
  integrator records). That family was adopted after the ruling by `c027-atomic-scene-v20` and
  `c028-pkg5-scene-controllers`: the native `ScreenResourceManager` scene hierarchy with its constructors, U1
  D0 removal and destructors is accepted, and the same-class siblings that were on the same residue list are
  credited as native members (`NameEditScene` constructor `func_001e5658`, destructor `func_001e567c`, `onExit`
  `func_001e440c`, `onSubUpdate` `func_001e3f38`), together with `83` other scene-family functions of the list.
  Both units are plain member definitions of that adopted class; they emit no vtable, no key function and no
  special member. The prior attempt in `r003-wave-a-and-r008-r2` was rejected for `DisplayObject*` ->
  `DisplayData*`/`BoundDisplayObject*` casts (`claude-r003-r2 F04`, `codex-r003-r2 F03`) and a
  `reinterpret_cast<const wchar_t *>` bridge (`F06`); these sources contain no cast between display models
  (`set_display_color` uses the `ResourceEvent::bound` member and its `base` member) and no reinterpret cast.
- **`func_001c3670`.** Its residue pointer is the `wave-w2` package-level disposition
  (`…/WAVES-disposition.json#/gated_package_residue_candidates/0`, private), the contract wave whose gate failed as
  a package; no tracked record names a function-specific blocker (`[INFERENCE]`). The unit adds no type, cast or
  declaration: it implements the accepted prototype `void func_001c3670(struct AssetSlot **slots)`
  (`include/game/resource_runtime.h:152`) called by the accepted `func_001ba338`
  (`src/game/scenes/scene_02_init.cpp`, passes `slots5`), over the canonical `AssetSlot`, `NameTable`
  (`bss_00290f8c`) and `ResourceEvent` types.

`func_001ae9e4`, the other function under the same `wave-w2` pointer, is **not** packaged (see Targets Not
Packaged).

## Reopened Scope: Revised Unit, Headers, Names

### Revised existing unit (`1` function, `32 B`, re-MATCHes)

| Function | Size | Source | Change |
| --- | ---: | --- | --- |
| `func_0011f6c8` | 32 B | `src/sdk/misc/am_dlc_records_wrapper.c` | local `extern` of `func_0012d680` -> `#include "game/archive_ipc.h"` (the credited callee's single declaration) |

`interfaces.py` reported the local declaration as an `inline-declaration` policy finding once `func_0012d680` is
credited; with the prototype in `game/archive_ipc.h` the composed ledger has `0` policy findings.

### Headers (`7` modified, `0` new, `0` removed)

- **`include/nw/snd/snd_WaveArchiveFileReader.h`** (dated GPL-3.0 §5(a) notice; the only `include/nw/...`
  change): `bool m_IsAvailable` after `m_pLoadTable` (`+0x0c`, `[INFERENCE]` name) and `IsAvailable()` returns it
  (upstream tested `m_pHeader`). Width evidence, every original access of `+0x0c` in the reader functions is one
  byte: `strb` in the constructor `0x00183c84` (`0x00183ca4`, `0x00183ce4`), `ldrb` in `func_00140970`
  (`0x00140970`, `0x001409a0`), `func_00183bfc`, `func_00183bc8`, `func_00140dac`, `func_00140dd4` and
  `func_001391d8`. The accepted C view `struct ArchiveReader` (`include/game/archive.h`) already types it
  `unsigned char initialized` at `+0x0c`. The author's `IsLoaded` change (evidenced only by the dropped
  `func_00183d3c`) is **not** taken.
- `include/game/archive.h`: removed the unused C declaration `func_00140970(struct ArchiveReader *)` (no source
  referenced it), so the credited native member is the function's only declaration path.
- `include/game/archive_ipc.h`: `func_0012d680` prototype (`CtrResult`, as its twin `func_0012d550`).
- `include/game/deferred_callback.h`: `extern const MemberCallback data_00218628;` passed by
  `TrainingScene::onInit`; the original constant is `{0x10, 1}`, the same encoding as the accepted
  `data_00218640` used by the twin `MyKankenScene::onInit` (`scene_08_init.cpp`).
- `include/game/item_pages.h`: prototypes of the two R1 helpers `tier4_item_hint_detail_text`,
  `tier4_item_name_count` next to `tier4_item_hint_id`.
- `include/game/scene_classes.h` (layout-preserving):
  - `TrainingScene::elapsed` (`float`, `+0xac`, was `unsigned reservedac`): the only original access by a
    catalogued `TrainingScene` member is `vstr s16, [r4, #0xac]` in `onInit`; same field as the twin
    `MyKankenScene::elapsed`.
  - `QuestionHandwritingScene::first_flag` `unsigned char` -> `signed char` (`+0x3ec`). `[INFERENCE]`
    signedness: `func_001690a8` forms `r4 + 0x300` before its byte load (`ldrbeq r0, [r6, #0xec]`) although
    the neighbouring `free_mode` (`+0x3ed`, `bool`) is loaded directly, i.e. the access was planned within
    `ldrsb`'s 8-bit offset range. Every original access is one byte (`strb` in `func_001de638` and
    `func_001e0afc`, `ldrb [r4, #0x3ec]` compared with `1` in the uncredited `func_001dfe88`; an equality test
    against `1` needs no sign extension, so that direct `ldrb` is consistent with either signedness). The only
    other accepted user, `func_001e0afc` (`= 1` store), re-MATCHes.
- `include/game/text.h`: `MenuItem::hint_detail_text` (`const unsigned short *`, `+0x1c`, was
  `unsigned reserved1c`); same word width; read by `func_001690a8` as the second hint line.
- None of these headers defines a partially opaque `*VTable`.

All `98` R1 caller and helper sources are byte-identical to main `42a1374d9` (the staged c035-r2 sources)
except the three paths this checkpoint adds (`question_handwriting_refresh_item.c`, `question_item_accessors.c`,
`scene_09_init.cpp`); relative to c035-r2 the header set differs in exactly the seven files above.

### `config/names.json`

`+4` entries, `0` renames, `0` removals, all `[INFERENCE]`; each is a further name on an address with no other
C++ name, and each cited cell or call site was re-read from the original image (each scene cell is the
function's only reference in the image):

- `_ZN13NameEditScene7onEnterEv` (`0x001e489c`, also `NameEditScene_Enter`): slot[2] of `_ZTV13NameEditScene`
  (`0x002237d8`), cell `0x002237e8` = address point `0x002237e0` + `0x08`.
- `_ZN13NameEditScene8onUpdateEv` (`0x001e5194`, also `NameEditScene_Update`): slot[4], cell `0x002237f0` =
  `0x002237e0` + `0x10`.
- `_ZN13TrainingScene6onInitEv` (`0x001a40bc`, also `TrainingScene_Prepare`): slot[3] of `_ZTV13TrainingScene`
  (`0x00223568`), cell `0x0022357c` = address point `0x00223570` + `0x0c`.
- `_ZN2nw3snd8internal21WaveArchiveFileReader19InitializeFileTableEv` (`0x00140970`): both catalogue callers
  construct a stack reader with `WaveArchiveFileReader(file, true)` (`bl 0x00183c84` with `r2 = 1`) and call
  `0x00140970` on it (`0x001408d8` in `func_0014077c`, `0x00185a08` in `func_00185934`), the upstream
  `LoadWaveArchiveTable` shape.

Cells from the address points: `0x002237e0` = `{0x001e567c, 0, 0x001e489c, 0x001e4494, 0x001e5194, 0x001e440c,
0x001e3f38}`, `0x00223570` = `{0x001a7444, 0, 0x001a43b8, 0x001a40bc, 0x001a73e8, 0x001a407c, 0x001a2d9c}`,
matching the existing D1/`onExit`/`onSubUpdate`/`onUpdate` names.

## Reopened Removed-Helper (R1) Callers

Every header change reopens every credited R1 caller (`accept.linker_review_summary` over-binds revised
headers). The composed ledger has **`56`** R1 callers (`23,060 B`):

- **`54` reopened unchanged callers**: the `48` of Seq 28, the `5` added by c035 (`func_00214d18`,
  `func_00171208`, `func_00171994`, `func_001e30a0`, `func_001b8424`) and `func_001c21c8` (added by c035-r2,
  `register_display_collection_cleanup`). Caller and helper sources are byte-identical to main `42a1374d9`, and
  their rewrite rows in `pk-c036-wave2-authors-r2base-try1` are unchanged.
- **`2` new R1 callers**: `func_001690a8` (accepted helper `tier4_item_hint_id` in
  `src/game/common/question_hint_accessor.c` and the two helpers of the new unit
  `src/game/common/question_item_accessors.c`) and `func_001a40bc` (accepted helpers `initialize_selector`,
  `initialize_handle_panel`, `initialize_category_panel` of `src/models/func_001ed874/`, as its twin
  `func_001a8224`).

**Qualification for every R1 row (`[INFERENCE]`):** the selected `armlink5-inline-branchnop-v20` R1 rewrites
establish the surviving instructions only, not the historical existence, identity or outlining of the removed
candidate-only helpers named in each row. No helper receives credit; every caller carries a visible
`[INFERENCE]` note.

| Function | Size | Profile | Caller source | Removed helper(s) (R1 rows) | Helper source(s) | Notes |
|---|---:|---|---|---|---|---|
| `func_0010be58` | 60 B | `game` | `src/models/func_0010be58/func_0010be58.c` | `result_failure_bits` (1 `inline_insn`) | `src/models/func_0010be58/result_failure_bits.c` |  |
| `func_00112628` | 36 B | `sdk` | `src/models/linear_buffer/func_00112628.c` | `InitializeLinearBufferAllocator` (1 `inline_insn`) | `src/models/linear_buffer/linear_buffer_allocator.c` |  |
| `func_00112b5c` | 36 B | `sdk` | `src/models/linear_buffer/func_00112b5c.c` | `InitializeLinearBufferAllocator` (1 `inline_insn`) | `src/models/linear_buffer/linear_buffer_allocator.c` |  |
| `func_001131d4` | 36 B | `sdk` | `src/models/linear_buffer/func_001131d4.c` | `InitializeLinearBufferAllocator` (1 `inline_insn`) | `src/models/linear_buffer/linear_buffer_allocator.c` |  |
| `func_00134190` | 124 B | `game` | `src/wave20/func_00134190.cpp` | `destroy_text_writer_copy` (1 `inline_nop`) | `src/engine/scene/helpers/destroy_text_writer_copy.c` |  |
| `func_0013f06c` | 164 B | `middleware` | `src/models/func_0013f06c/func_0013f06c_unbound.cpp` | `frame_heap_release_lock`, `frame_heap_release_unlock` (2 `inline_nop`) | `src/models/func_0013f06c/frame_heap_unbound_hooks.c` |  |
| `func_0015f890` | 44 B | `game` | `src/models/func_0015f890/func_0015f890.cpp` | `completeTextResourceDestruction` (1 `inline_nop`) | `src/models/func_0015f890/text_base_destruction.c` | installs explicit `ItemPageVTable` `data_00223508` |
| `func_0015f8f0` | 500 B | `game` | `src/game/scenes/scene_12_question_setup.cpp` | `r41279_item_identifier`, `tier4_page_count`, `tier4_panel_set_answer_id` (4 `inline_insn`) | `src/game/common/item_page_count_accessor.c`, `src/game/common/panel_answer_id_setter.c`, `src/models/func_001ddde4/item_identifier.c` |  |
| `func_00161650` | 168 B | `game` | `src/game/scenes/scene_12_exit_impl.cpp` | `release_choice_transient` (1 `inline_nop`) | `src/engine/scene/helpers/release_choice_transient.c` |  |
| `func_00167284` | 88 B | `game` | `src/wave19/func_00167284.c` | `register_animation_state_cleanup` (1 `inline_nop`) | `src/models/object_registration/animation_state.c` | plus 1 non-R1 `inline_nop` (bound callee) |
| `func_001686dc` | 748 B | `game` | `src/game/scenes/scene_11_question_setup.cpp` | `r41279_item_identifier`, `tier4_item_hint_id`, `tier4_page_count`, `tier4_panel_set_answer_id` (5 `inline_insn`) | `src/game/common/item_page_count_accessor.c`, `src/game/common/panel_answer_id_setter.c`, `src/game/common/question_hint_accessor.c`, `src/models/func_001ddde4/item_identifier.c` |  |
| `func_00168d14` | 168 B | `game` | `src/models/func_00168d14/func_00168d14.c` | `set_character_panel_minimum` (1 `inline_insn`) | `src/models/func_00168d14/character_panel_minimum.c` |  |
| `func_00169018` | 144 B | `game` | `src/models2/training_visibility/func_00169018.c` | `r41279_item_category` (1 `inline_insn`) | `src/models/func_001ddde4/item_accessors.c` |  |
| `func_001690a8` | 592 B | `game` | `src/game/question/question_handwriting_refresh_item.c` | `tier4_item_hint_detail_text`, `tier4_item_hint_id`, `tier4_item_name_count` (7 `inline_insn`) | `src/game/common/question_hint_accessor.c`, `src/game/common/question_item_accessors.c` | **new in c036** (new helper unit) |
| `func_0016e270` | 144 B | `game` | `src/wave12/func_0016e270.cpp` | `register_prompt_manager_cleanup` (1 `inline_nop`) | `src/models/object_registration/prompt_manager.c` | plus 1 non-R1 `inline_nop` (bound callee) |
| `func_00171208` | 96 B | `game` | `src/game/menu/my_kanken_fade_out_start.cpp` | `set_scene_index` (1 `inline_insn`) | `src/models/func_00171208/scene_index_setter.c` | added by c035 |
| `func_00171994` | 96 B | `game` | `src/game/training/training_fade_out_start.cpp` | `set_scene_index` (1 `inline_insn`) | `src/models/func_00171208/scene_index_setter.c` | added by c035 |
| `func_00172e00` | 96 B | `game` | `src/models/func_00172e00/transition-qualified-removed.cpp` | `set_completion` (1 `inline_insn`) | `src/models/func_00172e00/transition-C-setter.c` |  |
| `func_00173078` | 116 B | `game` | `src/checkpoint12/intake-r29/final_func_00173078/func_00173078.cpp` | `item_page_kind` (1 `inline_insn`) | `src/checkpoint12/intake-r29/final_func_00173078/item_page_kind.c` |  |
| `func_001730ec` | 116 B | `game` | `src/models/func_001730ec/func_001730ec_removed.c` | `w19_item_category`, `w19_item_value` (2 `inline_insn`) | `src/models/func_001730ec/item_accessors.c`, `src/models/func_001730ec/item_value.c` |  |
| `func_00176e24` | 608 B | `game` | `src/engine/scene/scene_release_components.c` | `release_deferred_list16`, `release_deferred_list20` (2 `inline_nop`) | `src/engine/scene/helpers/release_deferred_lists.c` |  |
| `func_001819f4` | 88 B | `game` | `src/wave18/func_001819f4.c` | `register_drawing_input_cleanup` (1 `inline_nop`) | `src/models/object_registration/drawing_input.c` | plus 1 non-R1 `inline_nop` (bound callee) |
| `func_00185bfc` | 92 B | `game` | `src/wave7/func_00185bfc.c` | `register_stream_manager_cleanup` (1 `inline_nop`) | `src/models/object_registration/stream_manager.c` | plus 1 non-R1 `inline_nop` (bound callee) |
| `func_00185d1c` | 88 B | `game` | `src/wave4/func_00185d1c.c` | `register_object_manager_cleanup` (1 `inline_nop`) | `src/models/object_registration/object_manager.c` | plus 1 non-R1 `inline_nop` (bound callee) |
| `func_001916e8` | 88 B | `game` | `src/wave7/func_001916e8.c` | `register_stream_manager_cleanup` (1 `inline_nop`) | `src/models/object_registration/stream_manager.c` | plus 1 non-R1 `inline_nop` (bound callee) |
| `func_001a00f8` | 264 B | `game` | `src/models/func_001a00f8/func_001a00f8.c` | `r4040_transition_active` (1 `inline_insn`) | `src/models/func_001a00f8/transition_active.c` |  |
| `func_001a2814` | 480 B | `game` | `src/models/func_001a2814/func_001a2814_tu.cpp` | `tu441_update_secondary` (1 `inline_nop`) | `src/models/func_001a2814/tu441_removed_helpers.c` |  |
| `func_001a3ee0` | 412 B | `game` | `src/models/func_001a2814/func_001a2814_tu.cpp` | `tu441_transition_active` (1 `inline_insn`) | `src/models/func_001a2814/tu441_removed_helpers.c` |  |
| `func_001a40bc` | 764 B | `game` | `src/game/scenes/scene_09_init.cpp` | `initialize_category_panel`, `initialize_handle_panel`, `initialize_selector` (3 `inline_nop`) | `src/models/func_001ed874/category_initializers.c`, `src/models/func_001ed874/handle_panel_initializer.c`, `src/models/func_001ed874/selector_initializer.c` | **new in c036** |
| `func_001a8048` | 412 B | `game` | `src/models/transition_setters/func_001a8048_value_setter.c` | `transition_active` (1 `inline_insn`) | `src/models/transition_setters/transition_active.c` |  |
| `func_001a8224` | 700 B | `game` | `src/game/scenes/scene_08_init.cpp` | `initialize_category_panel`, `initialize_handle_panel`, `initialize_selector` (3 `inline_nop`) | `src/models/func_001ed874/category_initializers.c`, `src/models/func_001ed874/handle_panel_initializer.c`, `src/models/func_001ed874/selector_initializer.c` |  |
| `func_001ab680` | 2,212 B | `game` | `src/game/scenes/scene_10_flow.cpp` | `tier4_pageset_set_content` (2 `inline_insn`) | `src/game/common/item_pageset_set_content.c` |  |
| `func_001ac040` | 448 B | `game` | `src/game/scenes/scene_10_init.cpp` | `initialize_category_panel`, `initialize_handle_panel`, `initialize_selector` (3 `inline_nop`) | `src/models/func_001ed874/category_initializers.c`, `src/models/func_001ed874/handle_panel_initializer.c`, `src/models/func_001ed874/selector_initializer.c` |  |
| `func_001b0978` | 956 B | `game` | `src/game/scenes/scene_04_init.cpp` | `initialize_category_panel`, `initialize_handle_panel` (2 `inline_nop`) | `src/models/func_001ed874/category_initializers.c`, `src/models/func_001ed874/handle_panel_initializer.c` |  |
| `func_001b48c8` | 88 B | `game` | `src/checkpoint10/func_001b48c8.c` | `register_sound_resource_cache_cleanup` (1 `inline_nop`) | `src/models/object_registration/sound_resource_cache.c` | plus 1 non-R1 `inline_nop` (bound callee) |
| `func_001b8424` | 1,252 B | `game` | `src/game/dictionary/kanji_dict_detail_step.c` | `tier4_menu_row_selected` (2 `inline_insn`) | `src/game/common/menu_row_accessors.c` | added by c035; direct `__forceinline` |
| `func_001b8908` | 664 B | `game` | `src/models/func_001b8908/func_001b8908_removed.cpp` | `L034_get_selected`, `L034_set_input_enabled` (4 `inline_insn`) | `src/models/func_001b8908/panel_accessors.c` | direct `__forceinline` |
| `func_001b9f18` | 700 B | `game` | `src/models/func_001b9f18/func_001b9f18.cpp` | `scene_drawing_state` (1 `inline_insn`) | `src/models/func_001b9f18/drawing_state.c` |  |
| `func_001ba338` | 640 B | `game` | `src/game/scenes/scene_02_init.cpp` | `initialize_user_geometry` (1 `inline_nop`) | `src/engine/scene/helpers/init_user_geometry.c` |  |
| `func_001bbfc4` | 604 B | `game` | `src/game/scenes/scene_16_detail_update.cpp` | `tier4_menu_row_selected` (2 `inline_insn`) | `src/game/common/menu_row_accessors.c` |  |
| `func_001bd68c` | 696 B | `game` | `src/models/func_001bd68c/func_001bd68c.cpp` | `r41262_drawing_state` (1 `inline_insn`) | `src/models/func_001bd68c/drawing_state.c` | revised in c035 (`query[0]`), unchanged here |
| `func_001bdc7c` | 252 B | `game` | `src/game/scenes/scene_17_init.cpp` | `initialize_handle_panel`, `initialize_selector` (2 `inline_nop`) | `src/models/func_001ed874/handle_panel_initializer.c`, `src/models/func_001ed874/selector_initializer.c` | direct `__forceinline` |
| `func_001c09e8` | 840 B | `game` | `src/game/user/user_setup_name_input_update.c` | `scene_drawing_state` (1 `inline_insn`) | `src/models/func_001b9f18/drawing_state.c` | direct `__forceinline` |
| `func_001c21c8` | 184 B | `game` | `src/game/menu/menu_calendar_view_get_instance.cpp` | `register_display_collection_cleanup` (1 `inline_nop`) | `src/models/object_registration/display_collection.c` | added by c035-r2 (new helper unit); plus 1 non-R1 `inline_nop` (`func_00215ec4`, guard release) |
| `func_001ddde4` | 464 B | `game` | `src/models/func_001ddde4/func_001ddde4.c` | `r41279_item_category`, `r41279_item_identifier` (3 `inline_insn`) | `src/models/func_001ddde4/item_accessors.c`, `src/models/func_001ddde4/item_identifier.c` |  |
| `func_001dfcb0` | 472 B | `game` | `src/game/training/training_item_category_step.c` | `r41279_item_category` (1 `inline_insn`) | `src/models/func_001ddde4/item_accessors.c` |  |
| `func_001e0afc` | 1,740 B | `game` | `src/models/func_001e0afc/training_initialize_grouped_reset.cpp` | `TU924_page_count`, `TU924_reset_optional`, `TU924_reset_prompts` (1 `inline_insn`, 2 `inline_nop`) | `src/models/func_001e0afc/removed_initializers.c` | also the other `first_flag` user |
| `func_001e30a0` | 464 B | `game` | `src/game/training/question_handwriting_input_step.c` | `scene_drawing_state` (1 `inline_insn`) | `src/models/func_001b9f18/drawing_state.c` | added by c035 |
| `func_001e52a8` | 944 B | `game` | `src/game/extra/name_edit_input_update.c` | `r41262_drawing_state` (1 `inline_insn`) | `src/models/func_001bd68c/drawing_state.c` | direct `__forceinline` |
| `func_001e5d38` | 116 B | `game` | `src/models2/counted_resources/func_001e5d38.cpp` | `w19_item_category` (1 `inline_insn`) | `src/models/func_001730ec/item_accessors.c` |  |
| `func_001e6df8` | 328 B | `game` | `src/game/common/item_page_set_populate.c` | `set_item_page_limit` (1 `inline_insn`) | `src/models/func_001e6df8/item_page_limit.c` |  |
| `func_001eade0` | 248 B | `game` | `src/wave18/func_001eade0.cpp` | `register_style_owner_cleanup` (1 `inline_nop`) | `src/models/object_registration/style_owner.c` | plus 1 non-R1 `inline_nop` (bound callee) |
| `func_001ed874` | 828 B | `game` | `src/models/func_001ed874/func_001ed874.cpp` | `initialize_category_panel`, `initialize_handle_panel`, `initialize_selector` (3 `inline_nop`) | `src/models/func_001ed874/category_initializers.c`, `src/models/func_001ed874/handle_panel_initializer.c`, `src/models/func_001ed874/selector_initializer.c` |  |
| `func_001f580c` | 96 B | `middleware` | `src/checkpoint10/func_001f580c_default.c` | `register_resource_service_lock_cleanup` (1 `inline_nop`) | `src/models/object_registration/resource_service_lock.c` |  |
| `func_00214d18` | 132 B | `sdk` | `src/sdk/apt/apt_static_init.c` | `register_waitable_handle_cleanup` (1 `inline_nop`) | `src/models/object_registration/waitable_handle.c` | added by c035; plus 1 non-R1 `inline_nop` (`func_00164ebc`); `__schedule_barrier()` |
| `func_00216518` | 124 B | `game` | `src/wave20/func_00216518.cpp` | `destroy_text_writer_copy` (1 `inline_nop`) | `src/engine/scene/helpers/destroy_text_writer_copy.c` |  |
| **Total (56)** | **23,060 B** | | | | | |

## Explicit Dispatch / Callback Tables (`docs/rulings/2026-10-25-explicit-dispatch-tables.md`)

- **Reopened unchanged R1 function `func_0015f890`** (`src/models/func_0015f890/func_0015f890.cpp`): installs the
  explicit typed dispatch table `data_00223508` into `ItemPage::vtable` (`include/game/item_pages.h`), whose
  typed `destroy` slot is consumed by `func_00172f50` (`src/checkpoint10/func_00172f50.cpp`). Requires a
  `QUALIFIED` row; historical class spelling remains `[INFERENCE]`.
- **No new or revised unit** defines, installs or calls through an explicit table. The three scene units are
  member definitions whose vtable cells are installed by the accepted native constructors.
  `TrainingScene::onInit` passes the typed `MemberCallback` constant `data_00218628` to the accepted
  `func_00177b10`, exactly as the accepted `MyKankenScene::onInit` passes `data_00218640`; it is a
  pointer-to-member constant, not a dispatch table.

## Documented ARMCC Compiler Extensions (`docs/rulings/2026-10-17-armcc-extensions.md`)

Each function below requires a `QUALIFIED` review row. Checked by grepping every new, revised and reopened source
for the extension keywords and for calls of every `__forceinline`/`__inline`/`NW_FORCE_INLINE` function declared
under `include/`, and by disassembling every new unit object for `svc`/`mrc`/`mcr`.

- **New `func_0012d680`:** `__svc` (`svcSendSyncRequest`, `svc #0x32`, `include/ctr/svc.h`), a CP15 named-register
  read (`ctrGetThreadLocalStorage`, `mrc p15, 0, r4, c13, c0, 3`, header-inlined `__forceinline` in
  `include/ctr/cp15.h`) and the header-inlined `__forceinline` `ctrIpcTransportFailure` (`include/ctr/ipc.h`);
  the same set as its accepted twin `func_0012d550`.
- **New `func_001e489c`:** header-inlined `__forceinline` `W11BaseCommand::operator new(size_t) throw()`
  (`include/game/command_state.h`) for every `new W11PositionCommand(...)`, as in the accepted scene enter units.
- **Reopened unchanged R1 callers:** direct `__forceinline` in `func_001b8908`, `func_001bdc7c`, `func_001c09e8`,
  `func_001e52a8` and `func_001b8424`; `__schedule_barrier()` in `func_00214d18` (output-shaping, as recorded in
  c035/c035-r2). `func_001c21c8` uses none.
- **None elsewhere:** no other new or revised function uses `__forceinline`, `__inline`, `__schedule_barrier`,
  `__svc`, CP15 named registers, `__current_pc`, `__asm`, `__packed`, `__weak` or `__attribute__((used))`
  (`static inline`/`inline` helpers in `scene_09_init.cpp` and the snd unit are standard C++).

## Linker & Literal Model Uses (`armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`)

- **New functions:**
  - `func_001690a8`: `7` R1 `inline_insn` at `0x001690dc`, `0x00169108` (`tier4_item_hint_id`), `0x001690ec`,
    `0x001690fc` (`tier4_item_hint_detail_text`), `0x001691a0`, `0x001691bc`, `0x001691f8`
    (`tier4_item_name_count`).
  - `func_001a40bc`: `3` R1 `inline_nop` at `0x001a4140` (`initialize_selector`), `0x001a414c`
    (`initialize_handle_panel`), `0x001a4180` (`initialize_category_panel`).
  - `func_001e489c`: `6` non-R1 `inline_nop` at `0x001e4914`, `0x001e49b4`, `0x001e4a54`, `0x001e4af4`,
    `0x001e4b78`, `0x001e4ca4` on the bound return-only `func_001ef884` (`void *(void *)`, accepted
    `src/wave4/func_001ef884.c`), called by `release_parameters` on each non-null parameter before
    `func_001852f4`; its role as the parameter destructor is `[INFERENCE]` (comment in the source).
  - All other new functions and the revised `func_0011f6c8`: `0` rewrites.
- **No new `L1`, `U1` or literal rebinding.** Full-ledger model uses in `pk-c036-wave2-authors-r2base-try1`: `56`
  R1 callers (c035-r2: `54`), `50` removed-helper records (c035-r2: `48`; `+tier4_item_hint_detail_text`,
  `+tier4_item_name_count`), `21` U1 removals with their own-unwind companions, `1` L1 function and `1` literal
  rebinding, all unchanged from c035-r2. No model transition (the ledger stays on v20 although gates v1.23
  admit v21), so no `model_reviews` rows.

## Caller-Contract Audit (`tools/argcheck.py`)

- Whole-ledger argcheck on the composed ledger exits `2` solely for inherited outside-scope findings:
  `57` flagged functions / `99` issue records, the c035-r2 counts. **No function in the `63`-row review scope
  has an issue row.**
- `declared_inputs_not_observed` note on a new function: `func_0012d680` (`r0`-`r2`) at its sole caller, the
  revised wrapper `func_0011f6c8`, which forwards all five arguments unchanged; prototype retained.
- C++ units are not parsed by the tool and were checked by hand: `func_0014ae4c` and `func_001c3670` are
  `extern "C"` definitions with exactly the parameter types of their header prototypes
  (`memory_arena.h:34`, `resource_runtime.h:152`) and accepted callers (`func_00148004`/`func_0018f6c8`,
  `func_001ba338`, `r0` = the slot table); the scene members and `InitializeFileTable` are reached only through
  their vtable cells or the uncredited `func_0014077c`/`func_00185934` (`r0` = the stack reader).
  `func_001690a8` keeps the accepted `training_screen.h` prototype used by its callers `func_00168dd0` and
  `func_001df028`.
- `tools/interfaces.py check --allow-unchecked-cpp` on the composed ledger: `0` disagreements, `0` policy
  findings (C++ units ODR-checked only).

## Interface Notes and Qualifications for Reviewers

- **`func_001e489c` (qualification):** the third command of group 4 is spelled with explicit storage from
  `func_0019d788` (the allocator `W11BaseCommand::operator new` calls) and placement new, and the per-group null
  guards mix `if` and conditional-expression spellings; all are output-equivalent to the plain
  new-expressions of the siblings and were chosen because they reproduce the original register allocation
  (`[INFERENCE]` original spelling; commented in the source). The same explicit-storage spelling is used by the
  accepted `scene_02_enter.cpp`, `scene_10_enter.cpp`, `scene_17_enter.cpp` and `scene_19_enter.cpp`.
- **`func_001c3670` (qualification):** the local copy `entries` of the `slots` parameter only shapes register
  allocation (slot table in `r6`, descriptor table in `r7`); behaviour is unchanged (commented in the source).
- **`func_001a40bc`:** the phase reset sits in a `static inline` helper; written inline ARMCC coalesces the phase
  constant with the loaded selection and the function is 4 B short (author note). Same structure as the accepted
  twin `scene_08_init.cpp`.
- **`func_0014ae4c`:** a unit-local, anonymous-namespace `ScopedLock` locks through its argument and unlocks its
  stored mutex (`func_00192bd8`/`func_00195d74`, the `StreamLockGuard` pair). The canonical `StreamLockGuard`
  (`include/game/stream_manager.h`, member-initializer form) was tried and mismatches (`+0x09`); the unit-local
  guard assigns the member in the constructor body. It is not part of any cross-unit interface.
- **`func_0012d680`:** the unit-local `DlcTicketInfoCommand` view of the IPC buffer follows the accepted twin
  `func_0012d550`; reply words 1 and 2 are read back through the request's `count` and `id_low` slots
  (commented). `data_0024377c` is the accepted `CtrHandle` (`game/archive_ipc.h`).
- **`func_00140970`:** native member over the canonical `nw::snd::internal::WaveArchiveFileReader`; the TU writes
  `GetWaveFileCount()` `inline` with the retail "`0` when unavailable" test (dated modification notice). The
  accepted C providers of the same reader object (`func_00183bfc`, `func_00183bc8`, `func_00140dd4`,
  `func_00140dac` over `struct ArchiveReader`/`S140dac`) are inherited and untouched; this unit neither calls nor
  is called by them.
- **New local `extern` declarations** are only for uncredited symbols declared nowhere else: `func_001696b8`,
  `func_001ddc98` and the four-key template `data_00218788` in `func_001690a8`'s unit.
- **Inherited and untouched:** `func_0016a888` (accepted) calls the uncredited reader constructor `0x00183c84`
  through the C `ArchiveReader` declaration in `game/archive.h`.

## Preserved `ORIGINAL BUG:` Comments

- `src/game/question/question_handwriting_refresh_item.c` (`func_001690a8`): `data_0023ecf4` (non-throwing tagged
  startup allocation) reaches `func_0017a4e8`, which reads `set->count` unconditionally; the page it returns (null
  for an empty set or missing page table) reaches `func_0017a49c`, which dereferences it; the returned item is
  read unchecked by the inlined accessors (`[INFERENCE]` reachability).
- `src/game/scenes/scene_14_enter.cpp` (`func_001e489c`): allocation failure is never reported and never ends the
  function; null `ParameterValue`/`VectorParameter`/`ArrayOwner` results are stored in the arrays passed to the
  component setup calls, and a failed `W11PositionCommand` allocation is passed to `func_00174cc8` as a null
  command.
- `src/game/scenes/user_select_create_slot_assets.cpp` (`func_001c3670`): neither `bss_00290f8c[index]`
  (dereferenced for `count`) nor the `func_0017a818` result (passed to `func_0017a968` as `&object->bound.base`,
  offset `0`) is null-checked.

No other new or revised body dereferences an unchecked pointer, indexes out of range, relies on integer or shift
UB, reads uninitialized storage or loops without bound.

## Author Decisions Resolved

- **`snd_VoiceManager.cpp` also defines accepted C `func_0015477c`:** moot; `func_0017e500` is not packaged (below)
  and no unit redefines `0x0015477c`.
- **`ut_LinkList.h` assertion variant:** not adopted (it breaks accepted `func_001cdcfc`).
- **`0x0017f458` names collision:** the accepted `_ZN14SoundVoiceBaseC1Ev` is kept; no `BasicSoundPlayer` name is
  added.
- **`func_0018d51c` replacing the accepted `snd_SoundArchiveLoader__b94b2919de9e.cpp`:** not done; the unit and
  its credited `LoadWaveArchiveImpl` (`0x001311c4`) are unchanged.
- **Held `0x0014eec8`:** not packaged (callee aliases, below). `0x00153960` is not on the held list (near-miss
  residue); not packaged for the same reason.
- **Header overlays not merged:** `14` of the `15` claude-snd overlay headers (`nn/os.h` `LightEvent` and size-only
  `InterCoreBlockingQueue`, `nn/snd.h`, `snd_BankFileReader.h`, `snd_BasicSound.h`, `snd_Channel.h`,
  `snd_CurveLfo.h`, `snd_DriverCommandManager.h`, `snd_Global.h`, `snd_HardwareManager.h`, `snd_SoundArchive.h`,
  `snd_SoundArchiveLoader.h`, `snd_Util.h`, `snd_VoiceManager.h`, `snd_WaveFile.h`) and the claude-a5-mid-high
  `snd_BankFileReader.h`/`snd_SoundArchiveLoader.h` edits serve only the units dropped below; the
  `snd_WaveArchiveFileReader.h` edit is reduced to the field and `IsAvailable()`. The scene authors' overlay
  `scene_classes.h` copies predate c035; only their two needed edits are applied on top of c035.

## Targets Not Packaged

**Native NW4C units that would bind new member names onto accepted C-view providers** (standing
non-adopting-provider rule: `c012` holds for `0x00183d3c`/`0x0018d51c`, `codex-c023-r2-b F10`, the c034/c035
drops of `0x0014077c`/`0x001473d4`). Each needs a native adoption of the listed providers first (a separate
provider-adoption checkpoint); all MATCH under the authors' overlays and names.

| Function | Size | Native identity | New alias -> accepted provider it would bind |
|---|---:|---|---|
| `func_0018d51c` | 524 B | `SoundArchiveLoader::LoadBank` | `BankFileReader::GetWaveIdTable` -> `func_00185a6c(const struct BankReader *)` (`src/nw4c/snd/snd_func_00185a6c.c`); `SoundArchive::detail_GetWaveArchiveIdTable` -> `func_00140ec4(const struct ArchiveHandle *, unsigned)` (`src/nw4c/snd/snd_func_00140ec4.c`); held residue |
| `func_001d417c` | 288 B | `SoundArchiveLoader::detail_LoadWaveArchiveByBankFile` | `BankFileReader::GetWaveIdTable` -> `func_00185a6c` (as above); held residue |
| `func_00192ec8` | 584 B | `SoundArchiveLoader::LoadData` | `SoundArchive::IsAvailable` -> `func_0018d850(const struct SoundArchivePlayerView *)` (`snd_func_0018d850.c`); `GetSoundType` -> `func_00131920(const struct SoundArchivePlayerView *, unsigned)` (`snd_func_00131920.c`); `GetItemPrefetchFileId` -> `func_00131948(const struct SoundArchive *, unsigned)` (C view in `game/sound_archive.h`, `snd_func_00131948.c`) |
| `func_0018d728` | 296 B | `SoundArchiveLoader::LoadImpl` | `SoundArchive::detail_ReadFileInfo` -> `func_00138edc(const SoundArchive *, unsigned, ArchiveFileLocation *)` (`src/wave18/func_00138edc.cpp`); `nn::snd::CTR::FlushDataCache(uptr, size_t)` -> `unsigned func_00183030(void *, unsigned)` (`src/sdk/snd/dsp_flush_data_cache_thunk.c`); `nn::os::GetDeviceMemorySize/Address` -> `func_0019d048`/`func_0019d058` (`CTR_OS_GetDeviceMemorySize/Address`); held residue |
| `func_00183d3c` | 372 B | `SoundArchiveLoader::LoadIndividualWave` | `WaveArchiveFileReader::SetWaveFile` -> `func_00183bc8(const struct ArchiveReader *, …)`; `GetWaveFile` -> `func_00183bfc(const struct ArchiveReader *, unsigned)`; `GetWaveFileSize` -> `func_00140dac(struct S140dac *, int)` (`src/engine/system/sys_pilot_a_mixed_helpers.c`); `GetWaveFileOffsetFromFileHead` -> `func_00140dd4(const ArchiveReader *, int)` (`src/checkpoint10/wave_native_table.cpp`); plus the `LoadImpl` set; held residue (`c012` hold 23) |
| `func_0016a29c` | 228 B | `SoundArchiveLoader::detail_GetFileAddressByItemId` | `SoundArchive::ReadSoundInfo` -> `func_001858dc(const SoundArchive *, unsigned, SoundBasicInfo *)` (`src/checkpoint10/func_001858dc_recovery.cpp`); `ReadBankInfo` -> `0x00185aec`, already named `SoundArchiveAccessors::readBankFileId` (`src/retries/func_00185aec.cpp`); `detail_ReadGroupInfo` -> `func_001f16f8(const SoundArchive *, unsigned, SoundArchiveWaveInfo *)` (`src/checkpoint10/func_001f16f8_recovery.cpp`) |
| `func_00153960` | 408 B | `driver::Voice::Alloc` | `nn::snd::CTR::AllocVoice` -> `func_00153fec` (`src/sdk/snd/ndsp_channel_alloc_handle.c`); `FreeVoice` -> `func_001829d0` (`ndsp_channel_free_handle.c`); `VoiceManager::DropLowestPriorityVoice` -> `int func_0015477c(struct TaskPool *, int)` (`src/nw4c/snd/snd_voice_func_0015477c.c`); drop callbacks `Voice::SdkVoiceDropCallbackFunc(Multi)` -> `func_00154624` (`snd_func_00154624.c`), `func_00154674` (`src/checkpoint14/channel_drop.cpp`) |
| `func_0014eec8` | 588 B | `driver::Voice::Calc` | `nn::snd::CTR::Voice::SetPitch/SetVolume/EnableMonoFilter/EnableBiquadFilter/SetBiquadFilterCoefficients` -> `func_0014fc78`/`func_0015274c`/`func_001525f0`/`func_0014fbcc`/`func_0015263c` (`src/sdk/snd/ndsp_voice_func_*.c`); `Util::CalcLpfFreq` -> `func_0014fe14` (`src/checkpoint11/sound_scale_lookup-r3.cpp`); `HardwareManager::GetOutputVolume` -> `func_00151a1c` (`snd_func_00151a1c.c`); held residue |
| `func_0017e500` | 244 B | `driver::VoiceManager::AllocVoice` | `Voice::Free` -> `func_00183550(struct AudioVoiceGroup *)` (`src/retries/func_00183550.cpp`); `Voice::Stop` -> `func_001835b8(struct AudioVoiceGroup *)` (`src/checkpoint11/intake-r7/nf191/func_001835b8.cpp`); held residue |
| `func_001d5528` | 56 B | `driver::ChannelManager::Alloc` | `ut::internal::LinkListImpl::insert` -> `func_00191154(struct PoolList *, …)` (`src/wave6/func_00191154.c`; `codex-c023-r2-b F10`); held residue |
| `func_001d4464` | 76 B | `ExternalSoundPlayer::GetLowestPrioritySound` | no callee; its accepted C caller `func_001d4410` (`src/nw4c/snd/snd_func_001d4410.c`) declares it as `struct SoundInstance *func_001d4464(const struct SoundSelectionList *)` (`include/game/sound_runtime.h:277`), so a native definition splits the provider/caller contract |

**Other drops:**

- `func_0014381c` (`SoundDataManager::SoundDataManager()`, 64 B, held): the source adds only an external
  `_ZTVN2nw3snd16SoundDataManagerE` (`0x002244ec`) table-address witness; the `held-fixes` SOUND-DATA-MANAGER hold
  (table cells owned by accepted non-native providers `0x001d0324`, `0x001f1864`, `0x001f1800`; D0 transaction
  excluded) is not discharged.
- `func_00185bb0` (`LinkListImpl::erase(iterator, iterator)`, 76 B, held): matches only in the four-method upstream
  TU, which needs the accepted C `PoolList` providers `func_0018d868`, `func_00191154`, `func_00191178` rehomed as
  native members while `23` other accepted sources and two headers (`game/functions.h`, `game/pool_list.h`) use
  their C `PoolList` prototypes.
- `func_001ae9e4` (156 B, held): C teardown over unit-local reserved-byte stand-ins (`RecordOwner`,
  `OwnedRecord`) for the native static object at `bss 0x00246fd8` whose constructor `0x001ae908` and registration
  (`func_001ada1c`, `c012` hold) are unadopted; the record is recovered from a member destructor's return by
  `offsetof` arithmetic.
- `func_001c46c0` (80 B, held): unit-local `PooledObject` class with thirteen placeholder virtual slots
  (`slot00`..`slot12`) and reserved `BlockPool`/`PooledObjectOwner` stand-ins for the table at `0x00223a90`, an
  invented partially opaque virtual owner.
- `func_0017e858` (100 B): its local `extern "C" int func_00180d10(ServiceCoordinator *, int, short)` disagrees
  with the accepted definition (`src/wave15/func_00180d10.c`, unit-local `union DriverContext *` receiver);
  reconciling needs a shared declaration over that accepted unit.
- `func_00151724` (244 B): MATCHes only under the unadopted `armlink5-inline-branchnop-v21`.

## Post-review corrections (integrator, after finalize as seq 30)

Both reviews (`claude-c036-a`, `claude-c036-b`) passed with qualifications and no blocker/major. These
document corrections answer their minor findings and notes; no source, header or ledger changed.

- **Additional output-shaping spellings (qualifications):**
  - `func_001e5194` (`src/game/scenes/scene_14_update.cpp`): the inverted branch nesting in
    `set_display_color` (`else if (type != 5) { if (type == 6) … } else …`) is required for the match;
    the switch form of the accepted `scene_03_init.cpp` helper and flat `else if` orders mismatch
    (claude-c036-a F01, claude-c036-b F01).
  - `func_001a40bc` (`src/game/scenes/scene_09_init.cpp`): the static inline `init_phases` helper and its
    block-local `int layer = 1` are required (either change makes the function 4 B short); the earlier
    "same structure as `scene_08_init.cpp`" sentence is wrong (claude-c036-a F02, claude-c036-b F03).
  - `func_001e489c` (`src/game/scenes/scene_14_enter.cpp`): besides the declared mixed null checks and
    explicit placement new, building each `ParameterValue` with raw `::operator new` plus a field store
    (instead of `ParameterSelection(N)`, as accepted `scene_10_enter.cpp` also does) is required; the
    header-inlined `__forceinline` placement `W11BaseCommand::operator new(size_t, void *)` belongs in the
    ARMCC extension inventory (claude-c036-a F05, claude-c036-b F04).
  - `func_00140970`: `GetWaveFileCount` written `inline` only shapes output (otherwise an extra
    uncredited function is emitted) (claude-c036-b F05).
- **Profiles:** `func_001e5194` also matches under `middleware`; `game` is kept as the plausible profile
  for a scene unit by its accepted neighbours. Every other new unit matches only under its ledger profile
  (claude-c036-b F02).
- **Held-residue pointer:** `func_001e489c`'s residue entry points to the contract-waves record
  (`contract-waves/WAVES.json#/stable_residue_candidates/42`, private), not to the scene-native
  classification cited above; reviewer claude-c036-a found no remaining contract conflict in the body
  ([INFERENCE]: the private record was not available to either reviewer) (claude-c036-a F04, claude-c036-b F09).
- **Base:** the stage commit was replayed onto finalized seq 29, not onto unfinalized `42a1374d9`
  (claude-c036-b F09). Sizes and totals are unaffected.
- **Names:** stale `unmatched_function` labels on the three newly credited scene addresses are cleaned
  up in the next checkpoint (claude-c036-b F10).
