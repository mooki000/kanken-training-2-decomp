# Known Issues — `c029-deliv-b-v20-r3`

## Resolution of ALL `c029-deliv-b-v20-r2` Review Findings (`codex-c029-r2-a` F01–F08 & `codex-c029-r2-b` F01–F14)

- **Resolved `r2-a F01` & `r2-b F01` (`func_0014077c` native `SoundArchiveLoader`):** Replaced anonymous `LoaderView`/`LoaderVTable` in `src/nw4c/snd/snd_sound_archive_loader_load_wave_archive_table.cpp` with native `nw::snd::internal::SoundArchiveLoader::LoadWaveArchiveTable` (`_ZN2nw3snd8internal18SoundArchiveLoader20LoadWaveArchiveTableEjPNS0_22SoundMemoryAllocatableEj` added to `config/names.json`, `0x188/0x188` byte match, `0` `_ZTV`/`_ZTI`/`_ZTS` definitions).
- **Resolved `r2-b F02` & `r2-b F03` (`scene_02_enter.cpp` & `scene_19_enter.cpp` unsequenced argument UB):** Replaced shared comma-expression `p = ...` inside `func_00174cc8(...)` arguments with full statements separated by sequence points (`;`) storing into local pointers `c0..cN` before calling `func_00174cc8` (`0x5fc/0x5fc` and `0x4a4/0x4a4` exact matches, zero undefined behavior).
- **Resolved `r2-a F02`, `r2-a F03`, `r2-b F04`, `r2-b F05`, `r2-b F06` (`func_0016a3e0` & `func_001d54b0` explicit NW4C dispatch tables):** Deferred `src/nw4c/snd/snd_basic_sound_shutdown.c` (`func_0016a3e0`) and `src/nw4c/snd/snd_seq_track_dtor.c` (`func_001d54b0`) out of `c029-deliv-b-v20-r3` (restoring `include/game/sound_runtime.h` and `src/wave4/func_001d54ac.c` to Seq 26 `232a8cec5`, and removing the `func_001d54b0` decl from `include/game/wave2_pure_c_decls.h`) for dedicated native NW4C C++ reconstruction.
- **Resolved `r2-a F04` & `r2-b F12` (`const void *` descriptor interface erasure):** Embedded `struct ResourceDescriptor base;` as the first member of C-mode `struct NameTable` in `include/game/screen.h` (updating `display_apply_name_table.c` to `table->base.kind`), restored typed `func_0017a818(const struct ResourceDescriptor *, ...)` (with C99 6.7.2.1p13 first-member conversions in the 5 C callers passing `NameTable *`), restored typed `func_0017a938(const struct NameTable *const *, ...)` and `func_001670ec(int, const struct NameTable *const *, ...)` in `include/game/command_state.h` and `src/engine/archive/archive_release_descriptor_table.c`, and deferred `src/engine/scene/scene_component_001ae140_release.c` (`func_001ae140`, sole `ResourceDescriptor **` caller of `func_0017a938`) to the follow-up descriptor-array unification wave.
- **Resolved `r2-a F05` & `r2-b F09` (`func_001b4d58` empty `tick_slot` loop):** Added explicit `[INFERENCE]` code-generation qualification comment in `src/game/question/question_carousel_tick.c` and dedicated qualification section below (preserving `0x170/0x170` match where removing the loop mismatches at `0x164`).
- **Resolved `r2-a F06`, `r2-a F07`, `r2-b F07`, `r2-b F08` (null-base member-address UB):** Replaced `&radar->event` with `(struct ResourceEvent *)radar` in `src/game/record/record_statistics_panel_prepare.c` (`0x1bc/0x1bc`) and `&frame->slots[slot_index]->object->bound` with `(struct BoundDisplayObject *)frame->slots[slot_index]->object` in `src/game/record/category_progress_bars_update.c` (`0xa8/0xa8`), using C99 6.7.2.1p13 null-preserving first-member pointer conversions.
- **Resolved `r2-a F08` (`snd_archive_reader_read_wave_archive_info.cpp` 404 upstream path):** Removed the erroneous `sources/libraries/snd/snd_SoundArchiveFileReader.cpp` header banner from `src/nw4c/snd/snd_archive_reader_read_wave_archive_info.cpp` (documenting it as a clean-room C++ decompilation) and updated `THIRD_PARTY.md` to list only the `3` verified upstream-adapted NW4C C++ files.
- **Resolved `r2-b F10` & `r2-b F11` (missing `ORIGINAL BUG:` comments):** Added explicit `ORIGINAL BUG:` comments in `src/engine/layout/animation_object_advance.c` (`func_00135908`, unchecked `object->bound.bindings[index]`) and `src/engine/audio/audio_manager_fade_channel.c` (`func_0017433c`, unchecked `channel` index outside `-1` against `channels[4]`), and listed both in the inventory below.
- **Resolved `r2-b F13` (`material.h` dual-view wording):** Corrected the contract summary below to note explicitly that `c029` introduces zero new dual struct views while pre-existing `include/game/material.h` (`ColoredDisplayBinding`, `TextureDisplayBinding`) remains outside `c029` scope.
- **Resolved `r2-b F14` (`func_001d4554` NW4C 3.7.5 vs 3.7.4 ABI qualification):** Added explicit `[INFERENCE]` target-version 3.7.5 contract and ownership qualification in `src/nw4c/snd/snd_StreamSoundFileLoader_LoadFileHeader.cpp` and dedicated section below.

---

## Scope & Summary

`c029-deliv-b-v20-r3` applies cleanly on top of finalized **Seq 26 (`c028-pkg5-scene-controllers-r5`, `232a8cec5`)** under the already-live **`armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`** models (**ZERO model transition**, **ZERO new U1 destructors**, **ZERO moves**).

- **Net Phase 2 credit:** **+48** newly matched functions / **+21,732 B** (`+1.94%`, advancing live progress from `3,053 / 4,545` `67.17%`, `380,652 B` `33.98%` to **`3,101 / 4,545` `68.23%`, `402,384 / 1,120,082 B` `35.92%`**).
- **Ledger counts:** **`3,035`** total units (`2,122` checked C + `913` waived C++, `+49` new units = `48` credited + `1` single-symbol R1 helper `src/models/func_001e5738/radar_display_screen.c`).
- **Directly touched ledger sources (`97` total = `49` new + `48` revised):**
  - **`game` (`82`):** `ARMCC 5.04 b82 -O3 -Otime` (`[INFERENCE]` reproducing profile; 100% of game-specific units).
  - **`middleware` (`12`):** `ARMCC 4.1 b791 -O3 -Otime` (`[INFERENCE]` reproducing profile; genuine NW4C/HWR/CTR-SDK units only).
  - **`sdk` (`3`):** `ARMCC 4.1 b791 -O2 -Otime` (`[INFERENCE]` reproducing profile; genuine CTR-SDK units only).
- **`config/names.json` (`+5` native C++ method names):** `AbilityIntroScene::onEnter` (`0x001ac200`), `UserSelectScene::onEnter` (`0x001ba5b8`), `DevStub19Scene::onEnter` (`0x001e7748`), `UserSetupScene::onInit` (`0x001be248`), and `nw::snd::internal::SoundArchiveLoader::LoadWaveArchiveTable` (`0x0014077c`).
- **Revised/added headers (`32`):**
  - `include/game/archive.h`
  - `include/game/archive_resource.h`
  - `include/game/audio_voice.h`
  - `include/game/category_progress.h`
  - `include/game/character_panel.h`
  - `include/game/command_state.h`
  - `include/game/functions.h`
  - `include/game/hwr_runtime.h`
  - `include/game/item_pages.h`
  - `include/game/messages.h`
  - `include/game/notification.h`
  - `include/game/radar.h`
  - `include/game/render_state.h`
  - `include/game/reset_reference.h`
  - `include/game/resource_runtime.h`
  - `include/game/scene_animation.h`
  - `include/game/scene_classes.h`
  - `include/game/scene_enter_decls.h`
  - `include/game/screen.h`
  - `include/game/screen_transition.h`
  - `include/game/selection_collections.h`
  - `include/game/selection_components.h`
  - `include/game/service_clients.h`
  - `include/game/sound_cache_registration.h`
  - `include/game/sound_format.h`
  - `include/game/sound_track.h`
  - `include/game/stream_manager.h`
  - `include/game/task_runtime.h`
  - `include/game/text.h`
  - `include/game/texture_mapper.h`
  - `include/game/w11_control.h`
  - `include/game/wave2_pure_c_decls.h`

## Contract & Struct Unification Highlights

- **No new dual struct views & zero `#pragma anon_unions`:** Preserves Seq 25–26 canonical structs (`DisplayPane`, `DisplayBinding`, `BoundDisplayObject`, `MenuItem::tables[4]` with `hint_text`, `TopBgPanel`, `CharacterPanel`, `W6DisplayCollection`, `W18DisplayCollection`, `ItemPage`/`ItemPageVTable`) while adding `DisplayBinding::payload` union (`link`/`surface`/`chart`), `BoundDisplayObject::bindings[3]`, `ProgressPanel` (`+0x70` narrowing on `ScreenResourceManager` and `func_001701b4`), unified `AnimationState`, `RadarWidget`/`RadarChart`, typed `func_0017a818(const struct ResourceDescriptor *, ...)` with C-mode `NameTable::base`, and shared `scene_enter_decls.h` / `wave2_pure_c_decls.h`. Pre-existing `include/game/material.h` (`ColoredDisplayBinding`, `TextureDisplayBinding` used by untouched `display_set_pane_color_slot.c`, `display_bind_texture_slot.c`, `src/wave13/func_00181100.cpp`) is outside `c029` scope and remains for follow-up reconciliation.
- **Single-symbol R1 helper update & addition:**
  - New single-symbol R1 helper `src/models/func_001e5738/radar_display_screen.c` (`set_radar_display_screen`, called by `src/game/record/radar_chart_create.c` / `func_001e5738`; note `index` parameter is ignored and historical helper ABI/identity remain `[INFERENCE]`).
  - Revised single-symbol R1 helper `src/game/common/question_hint_accessor.c` (`tier4_item_hint_id`, narrowed from `int` to `const unsigned short *` matching `MenuItem::tables[4]` `hint_text`).

## Explicit Dispatch-Table Qualification (`docs/rulings/2026-10-25-explicit-dispatch-tables.md`)

- **Reopened table installer `func_0015f890` (`src/models/func_0015f890/func_0015f890.cpp`):** Conservatively reopened by `tools/accept.py` via header/R1 dependency closure; installs the explicit `ItemPageVTable` (`data_00223508`, null/VFE cell + `func_0015f890`) onto `ItemPage`.
- **Native-C++ impossibility proof (verified in Seq 25 `docs/known-issues-c027-atomic-scene-v20-r6.md` Section 2 & re-verified in Seq 26):** Under `ARMCC 5.04 b82` (`game`), defining `ItemPage::~ItemPage()` as a native virtual destructor with no second virtual function in the 8-byte `data_00223508` table to serve as an undefined key function unconditionally emits forbidden `_ZTV8ItemPage`/`_ZTI8ItemPage`/`_ZTS8ItemPage` definitions and splits into a 36-byte D0 + 32-byte D1 pair rather than the single 44-byte `func_0015f890`. Accordingly, `func_0015f890` retains its explicit `ItemPageVTable` qualification (`status: "QUALIFIED"`).
- **Zero new explicit dispatch tables:** `c029-deliv-b-v20-r3` introduces zero new manual/explicit dispatch tables (`func_0014077c` uses native `nw::snd::internal::SoundArchiveLoader`, and `func_0016a3e0`/`func_001d54b0` were deferred).

## Source-Level & Target-Version Qualifications (`status: "QUALIFIED"`)

- **`func_001b4d58` (`src/game/question/question_carousel_tick.c`, empty per-slot hook loop):** Lines 48–55 and 74–77 define and call an empty `static void tick_slot(struct WidgetSlot *slot)` across 10 slots. Replacing the loop with `return 10;`, omitting the slot load, or removing the loop body shrinks the emitted extent from `0x170` to `0x164` and fails byte match (`[INFERENCE]` code-generation qualification; historical empty hook identity and outlining remain unproved).
- **`func_001d4554` (`src/nw4c/snd/snd_StreamSoundFileLoader_LoadFileHeader.cpp`, NW4C 3.7.5 vs 3.7.4 ABI drift):** Target NW4C 3.7.5 takes 4 core-register arguments `(StreamFileLoader *self, ResourceBlock *reader, void *buffer, unsigned int buffer_size)`, whereas the public NW4C 3.7.4 header (`include/nw/snd/snd_StreamSoundFileLoader.h`) embeds `m_Reader` inside `StreamSoundFileLoader` and declares `LoadFileHeader(void *, unsigned long)`. Method identity and target-3.7.5 ownership therefore remain `[INFERENCE]` (`status: "QUALIFIED"`).

## Third-Party Provenance (`THIRD_PARTY.md`)

All `3` newly added NW4C C++ units adapted from `ctrdecomp/NintendoWare4Ctr` pinned commit `15ddb5632db5a6f0d2f46e3827fc78df468684bd` (`GPL-3.0-only`) carry SPDX license headers, verified upstream paths (`HTTP 200` at the pinned commit), modification notices, and `THIRD_PARTY.md` attribution (upstream license preserved in `src/nw4c/LICENSE.txt`):
- `src/nw4c/gfx/gfx_ResTextureMapper_Setup.cpp` (`sources/libraries/gfx/res/gfx_ResTextureMapper.cpp`)
- `src/nw4c/snd/snd_StreamSoundFileLoader_LoadFileHeader.cpp` (`sources/libraries/snd/snd_StreamSoundFileLoader.cpp`)
- `src/nw4c/snd/snd_sound_archive_loader_load_wave_archive_table.cpp` (`sources/libraries/snd/snd_SoundArchiveLoader.cpp`)

`src/nw4c/snd/snd_archive_reader_read_wave_archive_info.cpp` and newly added `src/nw4c/snd/*.c` files (`snd_archive_get_wave_archive_ids.c`, `snd_lfo_get_value.c`, `snd_stream_manager_flush.c`) are clean-room decompilations consistent with existing `src/nw4c/snd/*.c`.

## Newly Credited Bound-Callee `inline_nop` Sites (`4` Callers)

All `4` newly credited callers invoking existing 4-byte `BX LR` image functions rewritten via `inline_nop` carry caller-visible `[INFERENCE]` callee-identity provenance comments (original erased NOP bytes do not independently establish historical callee identities):

| Function | Source | Bound `BX LR` Target(s) | `inline_nop` Count |
|---|---|---|---|
| `AbilityIntroScene::onEnter` (`0x001ac200`) | `src/game/scenes/scene_10_enter.cpp` | `func_001ef884` (`0x1ef884`) | `8` |
| `UserSelectScene::onEnter` (`0x001ba5b8`) | `src/game/scenes/scene_02_enter.cpp` | `func_001ef884` (`0x1ef884`) | `4` |
| `DevStub19Scene::onEnter` (`0x001e7748`) | `src/game/scenes/scene_19_enter.cpp` | `func_001ef884` (`0x1ef884`) | `3` |
| `func_00214d18` (`0x00214d18`) | `src/sdk/apt/apt_static_init.c` | `__aeabi_atexit` (`0x164ebc`) | `2` (plus 1 direct tail call) |

## Complete R1 Caller & Companion Helper Inventory (`49` Callers)

All `49` R1 callers (`3` new `c029` callers + `46` unchanged Seq 26 R1 callers conservatively reopened by `tools/accept.py` due to header changes) carry `[INFERENCE]` removed-callee provenance qualifications (`status: "QUALIFIED"`):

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
| `func_001c09e8` | `src/game/user/user_setup_name_input_update.c` | `src/models/func_001b9f18/drawing_state.c` |
| `func_001ddde4` | `src/models/func_001ddde4/func_001ddde4.c` | `src/models/func_001ddde4/item_accessors.c`, `src/models/func_001ddde4/item_identifier.c` |
| `func_001dfcb0` | `src/game/training/training_item_category_step.c` | `src/models/func_001ddde4/item_accessors.c` |
| `func_001e0afc` | `src/models/func_001e0afc/training_initialize_grouped_reset.cpp` | `src/models/func_001e0afc/removed_initializers.c` |
| `func_001e52a8` | `src/game/extra/name_edit_input_update.c` | `src/models/func_001bd68c/drawing_state.c` |
| `func_001e5738` | `src/game/record/radar_chart_create.c` | `src/models/func_001e5738/radar_display_screen.c` |
| `func_001e5d38` | `src/models2/counted_resources/func_001e5d38.cpp` | `src/models/func_001730ec/item_accessors.c` |
| `func_001e6df8` | `src/game/common/item_page_set_populate.c` | `src/models/func_001e6df8/item_page_limit.c` |
| `func_001eade0` | `src/wave18/func_001eade0.cpp` | `src/models/object_registration/style_owner.c` |
| `func_001ed874` | `src/models/func_001ed874/func_001ed874.cpp` | `src/models/func_001ed874/category_initializers.c`, `src/models/func_001ed874/handle_panel_initializer.c`, `src/models/func_001ed874/selector_initializer.c` |
| `func_001f580c` | `src/checkpoint10/func_001f580c_default.c` | `src/models/object_registration/resource_service_lock.c` |
| `func_00216518` | `src/wave20/func_00216518.cpp` | `src/engine/scene/helpers/destroy_text_writer_copy.c` |

## Documented ARMCC Compiler Extensions (`docs/rulings/2026-10-17-armcc-extensions.md`, `20` files)

- `include/game/command_state.h`: __forceinline
- `include/game/screen.h`: __forceinline
- `include/game/service_clients.h`: CP15 TLS (via `ctr/ipc.h`)
- `include/game/sound_track.h`: `__svc` (via `ctr/svc.h`)
- `include/game/stream_manager.h`: `__svc` (via `ctr/svc.h`)
- `src/engine/layout/message_layout_set_slot_enabled.c`: __forceinline
- `src/engine/layout/widget_controller_set_slot_enabled.c`: __forceinline
- `src/game/common/scroll_widget_drag_update.c`: __forceinline
- `src/game/extra/dev_scene_19_slider_clamp.c`: __forceinline
- `src/game/extra/name_edit_input_update.c`: __forceinline
- `src/game/question/question_carousel_tick.c`: __forceinline
- `src/game/user/user_setup_name_input_update.c`: __forceinline
- `src/nw4c/snd/snd_archive_get_wave_archive_ids.c`: __forceinline
- `src/nw4c/snd/snd_stream_manager_flush.c`: __forceinline, __schedule_barrier, CP15 (via `ctr/cp15.h`)
- `src/sdk/apt/apt_register_handle_dtor.c`: `__svc` (via `ctr/svc.h`)
- `src/sdk/apt/apt_static_init.c`: __schedule_barrier, `__svc` (via `ctr/svc.h`)
- `src/sdk/gx/gsp_ipc_00020084_write_hw_regs_with_mask.c`: __schedule_barrier, __svc, CP15 TLS (via `ctr/ipc.h`)
- `src/sdk/misc/cam_suspend_for_sleep.c`: CP15 TLS (via `ctr/ipc.h`)
- `src/sdk/misc/cfg_acquire_s_session.cpp`: CP15 TLS (via `ctr/ipc.h`), `__svc` (via `ctr/svc.h`)
- `src/sdk/misc/cfg_release_s_session.c`: __forceinline, CP15 TLS (via `ctr/ipc.h`), `__svc` (via `ctr/svc.h`)

## Complete Review-Scope Preserved `ORIGINAL BUG:` Inventory

### Directly Touched Files with `ORIGINAL BUG:` Comments (`40` files)

- `include/game/archive.h`: /* ORIGINAL BUG: the native serialized table indexes its one-element tail
- `src/engine/archive/archive_load_ecd_dictionary_image.c`: /* ORIGINAL BUG: func_001971a0 (Archive_GetEntryData) can return NULL if entry lookup fails; dereferenced unchecked. */
- `src/engine/archive/archive_load_ecd_font_image.c`: /* ORIGINAL BUG: func_001971a0 (Archive_GetEntryData) can return NULL if entry lookup fails; dereferenced unchecked. */
- `src/engine/audio/audio_manager_fade_channel.c`: /* ORIGINAL BUG: caller-supplied channel values other than -1 are not
- `src/engine/audio/audio_manager_start_slot.c`: /* ORIGINAL BUG: caller-supplied slot values outside -1..15 (other than 16) are not bounds-checked. */
- `src/engine/layout/animation_object_advance.c`: /* ORIGINAL BUG: object->bound.bindings[index] is dereferenced without a null check. */
- `src/engine/layout/animation_update_all.c`: /* ORIGINAL BUG: obj->bound.bindings[0] is dereferenced without a null check. */; /* ORIGINAL BUG: object->bound.bindings[0] is dereferenced without a null check. */
- `src/engine/layout/display_layer_clear_group.c`: /* ORIGINAL BUG: unlinking a non-head node clears cur->next = 0 before
- `src/engine/layout/message_layout_set_slot_enabled.c`: /* ORIGINAL BUG: layout is not checked for null and index is not bounds-checked
- `src/engine/scene/scene_component_001b41b8_release.c`: /* ORIGINAL BUG: unchecked allocation return from func_0019ffa8 */
- `src/engine/scene/scene_component_001b64b0_release.c`: /* ORIGINAL BUG: unchecked allocation return from func_0019ffa8 */
- `src/engine/scene/scroll_bar_set_offset.c`: /* ORIGINAL BUG: checks state->slots[1] instead of state->slots[2] and does not check ->asset before dereferencing. */; /* ORIGINAL BUG: state->drag_touch is dereferenced without a null check. */
- `src/game/ability/ability_icons_prepare.c`: /* ORIGINAL BUG: table (bss_00290e98[index]) is not null-checked before; /* ORIGINAL BUG: handles is not null-checked before indexing handles[i]. */
- `src/game/common/scroll_widget_drag_update.c`: /* ORIGINAL BUG: last_pos is overwritten with cur before computing
- `src/game/exam/exam_new_badge_init.c`: /* ORIGINAL BUG: label setup is not skipped if allocation fails. */
- `src/game/extra/name_edit_input_update.c`: /* ORIGINAL BUG: updating the cursor position assumes display_object is non-null. */
- `src/game/question/handwriting_build_hint_boxes.c`: /* ORIGINAL BUG: buf[12] is written without bounds checking if a line exceeds 11 characters. */
- `src/game/question/question_carousel_tick.c`: /* ORIGINAL BUG: component->inputs[i] is dereferenced without a null check. */
- `src/game/record/category_progress_bars_update.c`: /* ORIGINAL BUG: count is not bounds-checked against slots[5..16] (12 bar slots). */
- `src/game/record/radar_chart_create.c`: /* ORIGINAL BUG: a missing chart is nevertheless dereferenced by this loop. */
- `src/game/record/radar_widget_init_buffers.c`: /* ORIGINAL BUG: a missing chart is not checked before its buffers are written. */
- `src/game/record/record_category_loader_step.c`: /* ORIGINAL BUG: cat from func_00167590 is not bounds-checked against [0, 11]. */; /* ORIGINAL BUG: cat_count and entries[i].category are not bounds-checked against 12. */
- `src/game/record/record_mountain_release.c`: /* ORIGINAL BUG: unchecked allocation return from func_0019ffa8. */
- `src/game/record/record_mountain_set_marker.c`: /* ORIGINAL BUG: screen->slots[1] is dereferenced without a null check. */; /* ORIGINAL BUG: ratio is not clamped to [0, 1] before indexing the mountain point tables. */
- `src/game/record/record_mountain_set_progress.c`: /* ORIGINAL BUG: screen->slots[3] is dereferenced before any null check
- `src/game/record/record_statistics_panel_prepare.c`: /* ORIGINAL BUG: break only exits the inner bit loop; word_count > 1 would continue past index 12. */
- `src/game/scenes/scene_02_enter.cpp`: /* ORIGINAL BUG: failed allocations from operator new / W11PositionCommand are forwarded as null
- `src/game/scenes/scene_10_enter.cpp`: /* ORIGINAL BUG: failed allocations from operator new / W11PositionCommand are forwarded as null
- `src/game/scenes/scene_19_enter.cpp`: /* ORIGINAL BUG: failed allocations from operator new / W11PositionCommand are forwarded as null
- `src/game/title/title_bottom_logo_prepare.c`: /* ORIGINAL BUG: table (bss_00290d28[i]) is dereferenced without a null check,
- `src/game/user/user_grade_badge_set.c`: /* ORIGINAL BUG: data_0023f014[0] is dereferenced without a null check. */
- `src/game/user/user_setup_name_input_update.c`: /* ORIGINAL BUG: updating the cursor position assumes second_asset is non-null. */
- `src/hwr/hwr_rebuild_segment_chain.c`: /* ORIGINAL BUG: data_0024385c and stroke index s (0..31) are not bounds-checked. */
- `src/hwr/hwr_recompute_active_segments.c`: /* ORIGINAL BUG: data_0024385c and stroke_count (0..31) are not bounds-checked. */
- `src/nw4c/gfx/gfx_ResTextureMapper_Setup.cpp`: /* ORIGINAL BUG: successful setup of a null texture is followed by dereference. */
- `src/nw4c/snd/snd_StreamSoundFileLoader_LoadFileHeader.cpp`: /* ORIGINAL BUG: func_0017ded4 returns null on unsupported reference types,
- `src/nw4c/snd/snd_archive_get_wave_archive_ids.c`: /* ORIGINAL BUG: range (from func_00182760) and detail (when range->type != 0x2205); /* ORIGINAL BUG: func_00182760 return value is dereferenced without a null check. */; /* ORIGINAL BUG: func_001409cc return value is dereferenced without a null check. */
- `src/nw4c/snd/snd_func_001f28cc.c`: /* ORIGINAL BUG: unsupported reference types yield null, but the original
- `src/nw4c/snd/snd_lfo_get_value.c`: /* ORIGINAL BUG: lfo->wave (0..255) is not bounds-checked against the
- `src/nw4c/snd/snd_stream_manager_flush.c`: /* ORIGINAL BUG: command->serial is dereferenced before checking if (command). */

### Unchanged Reopened Review-Required Sources with `ORIGINAL BUG:` Comments (`10` files; also documented in Seq 25–26)

- `src/game/scenes/scene_02_init.cpp`: /* ORIGINAL BUG: x and y are uninitialized; func_00179030 returns without writing
- `src/game/scenes/scene_08_init.cpp`: /* ORIGINAL BUG: data_0023ecf4 is allocated with a non-throwing tagged allocator at
- `src/game/scenes/scene_10_flow.cpp`: /* ORIGINAL BUG: data_0023ecf4 is allocated with a non-throwing tagged allocator at
- `src/game/scenes/scene_11_question_setup.cpp`: /* ORIGINAL BUG: data_0023ecf4 (allocated via non-throwing startup allocator) is passed; /* ORIGINAL BUG: func_0017a4e8 may return null; page is passed unchecked to tier4_page_count. */; /* ORIGINAL BUG: page and item lookups are dereferenced unchecked. */
- `src/game/scenes/scene_12_question_setup.cpp`: /* ORIGINAL BUG: data_0023ecf4 (allocated via non-throwing startup allocator) is passed; /* ORIGINAL BUG: func_0017a4e8 may return null; page is passed unchecked to tier4_page_count. */; /* ORIGINAL BUG: page and item lookups are dereferenced unchecked. */
- `src/game/training/training_item_category_step.c`: /* ORIGINAL BUG: data_0023ecf4 (allocated via non-throwing startup allocator) is passed; /* ORIGINAL BUG: func_0017a4e8 may return NULL when the page table is empty or
- `src/models/func_001a2814/func_001a2814_tu.cpp`: /* ORIGINAL BUG: func_00179030 returns without writing x and y
- `src/models/func_001ddde4/func_001ddde4.c`: /* ORIGINAL BUG: data_0023ecf4 (allocated via non-throwing startup allocator) is passed; /* ORIGINAL BUG: the original dereferences page/item lookup results unchecked. */
- `src/models/func_001e0afc/training_initialize_grouped_reset.cpp`: * ORIGINAL BUG: passes data_0023ecf4 directly to TU924_page_count without
- `src/models2/training_visibility/func_00169018.c`: /* ORIGINAL BUG: func_0017a4e8 may return NULL for an empty or
