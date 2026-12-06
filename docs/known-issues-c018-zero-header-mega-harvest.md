# Known Issues — `c019-zero-header-mega-harvest` (Pre-Verification Draft)

## Scope & Baseline Independence

- **Scope:** 36 newly matched functions totaling **6,716 B** (`0.5996%` of `1,120,082 B` `.text`), harvested across 11 completed/paused worker directories with **zero edits to `include/`**.
- **Language split:** 23 pure-C units (3,860 B) and 13 C++ units (2,856 B).
- **Verification baseline:**
  - `tools/match.py` (`armlink5-inline-branchnop-v6` + `anonymous-string-records-v1`): **33/33 literal `MATCH`**.
  - `tools/match.py` (`armlink5-inline-branchnop-v18` + `anonymous-string-records-v1`): **33/33 literal `MATCH`**.
  - `include/` compatibility: **0 assembly differences** across all 33 units when compiled against finalized seq-17 (`9db0a283f`) `include/` vs live `HEAD` `include/` (zero dependence on unfinalized `r003` headers).
  - `tools/interfaces.py check --allow-unchecked-cpp` on merged live ledger (`accept/r003-wave-a-and-r008/matches.json` + all 33 packaged units): **0 disagreements, 0 policy warnings, 0 errors, 0 unchecked C units**.
  - `tools/argcheck.py` on all 21 harvested pure-C functions: **0 issues, 0 unchecked**.
  - ELF symbol audit: **0 `_ZTV`/`_ZTI`/`_ZTS` emissions** across all 33 compiled objects.
  - Overlap audit: **0 overlap** with seq-17 `config/matches.json`, `accept/r003-wave-a-and-r008/matches.json`, `wave-b-scenes`, `scenes-tier4`, `wave-gh-gpu-heap`, or `nw4c-cutover`.
  - Static hygiene audit: **0 `__asm`**, **0 `offsetof`**, **0 `reinterpret_cast`**, **0 backward pointer arithmetic**, **0 overlapping global aliases**, **0 empty codegen loops**, **0 `inline_nop`**, **0 `branchnop`**, **0 `L1` anonymous string literals**.

## 1. Documented ARMCC Extensions (Direct & Inline-Wrapper Sites)

Per `docs/rulings/2026-10-17-armcc-extensions.md`, every unit using a documented ARMCC extension directly or through an inline wrapper header (`include/ctr/ipc.h`, `include/ctr/svc.h`, `include/ctr/cp15.h`) is listed below:

| Function | Source | Profile | Extensions (Direct / Wrapper) | Purpose |
|---|---|---|---|---|
| `func_001362f0` | `src/sdk/misc/ac_ipc_00010000_create_default_config.c` | `game` | `__schedule_barrier()` (2x direct); `svcSendSyncRequest` (`__svc(0x32)`); `ctrIpcCommandBuffer()` & `ctrIpcStaticBufferWords()` (`ctrGetThreadLocalStorage()` CP15 `mrc p15, 0, ..., c13, c0, 3`) | AC IPC command `0x00010000` (`CreateDefaultConfig`): saves/restores TLS+0x180 static-buffer descriptor via canonical `CtrIpcWideValue` union around `svcSendSyncRequest`. |
| `func_00137c84` | `src/sdk/gx/gsp_ipc_00130042_get_gpu_status.c` | `middleware` | `svcSendSyncRequest` (`__svc(0x32)`); `ctrIpcCommandBuffer()` (CP15 TLS read) | GSP IPC command `0x00130042` request/response marshaling. |
| `func_0013effc` | `src/sdk/apt/apt_ipc_00060040_get_applet_info.c` | `middleware` | `svcSendSyncRequest` (`__svc(0x32)`); `ctrIpcCommandBuffer()` (CP15 TLS read) | APT IPC command `0x00060040` (`GetAppletInfo`) request/response marshaling. |
| `func_001a00a4` | `src/sdk/crt/crt_aeabi_errno_addr.c` | `game` | `__schedule_barrier()` (1x direct) | ARM EABI `__aeabi_errno_addr`: matches ARMCC's flag-setting address computation (`adds`/`cmp` null check whose only consequence is a scheduling barrier). |
| `func_001822d4` | `src/sdk/fs/fs_file_session_require_handle_b.c` | `middleware` | `__current_pc()` (1x direct); `__forceinline` (local helper `CheckResult`) | CTR-SDK FS file-session handle guard passing caller PC to fatal result handler `func_0019d6c4`. |

## 2. Linker-Model Rewrites & Helper Reuse

- **`inline_nop` sites:** **0**.
- **`branchnop` sites:** **0**.
- **Anonymous string literal (`L1`) rewrites:** **0**.
- **`inline_insn` (R1 removed-callee) sites:** **1** unit:
  - **`func_001dfcb0` (`src/game/training/training_item_category_step.c`, 472 B, `game`):**
    - Reuses the **already accepted** helper `r41279_item_category(const struct MenuItem *item)` defined in `src/models/func_001ddde4/item_accessors.c` (declared in `include/game/text.h:55`). No duplicate helper file is added to `candidates.json`.
    - Carries the explicit `[INFERENCE]` comment at the call site matching the accepted precedent in `src/models2/training_visibility/func_00169018.c`.
    - **Standalone `match.py` note (`claude-r003 F07`):** Because `src/models/func_001ddde4/item_accessors.c` also defines a sibling helper (`r41279_item_identifier`) not called by `func_001dfcb0`, running standalone `match.py --extra-source src/models/func_001ddde4/item_accessors.c` exits 2 on the unused sibling. Passing a single-helper scratch copy containing only `r41279_item_category` verifies literal `MATCH` (`1 inline_insn`, `REMOVED r41279_item_category (8 bytes)`) on both `v6` and `v18`; the full link binds the existing `item_accessors.c` exact.

## 3. C++ Units (Unchecked by C-Only `interfaces.py` & `argcheck.py`)

All 12 C++ units were hand-audited for ABI signature compatibility, ODR consistency, canonical header usage, and zero unintended `_ZTV`/`_ZTI`/`_ZTS` symbol emissions:

| Function | Size | Source | Profile | Exported Symbol | Notes |
|---|---:|---|---|---|---|
| `func_00170e58` | 200 B | `src/engine/layout/screen_slot_enable_and_label.cpp` | `game` | `func_00170e58` | Discharges c011-r5 `ResourceEvent*` hold; matches `include/game/pane_descriptors.h:68` (`extern "C"`) and both C callers (`bottom_bg_set_slot_thunk.c`, `question_bg_toggle_pair.c`). |
| `func_001cfdd8` | 76 B | `src/nw4c/lyt_Material__Animate.cpp` | `game` | `_ZN2nw3lyt8Material7AnimateEv` | Authentic NW4C `nw::lyt::Material::Animate()`; bound via `extra_names.json` (`_ZN2nw3lyt8Material7AnimateEv`). GPL-3.0-only notice retained. |
| `func_001cd384` | 184 B | `src/nw4c/lyt_Pane__AnimateSelf.cpp` | `game` | `_ZN2nw3lyt4Pane11AnimateSelfEj` | Authentic NW4C `nw::lyt::Pane::AnimateSelf(u32)`; bound via `extra_names.json` (`_ZN2nw3lyt4Pane11AnimateSelfEj`). GPL-3.0-only notice retained. |
| `func_00164efc` | 336 B | `src/nw4c/snd/snd_MmlParser_ReadArg.cpp` | `middleware` | `func_00164efc` | NW4C `MmlParser::ReadArg` adapted against `include/game/audio_voice.h`. GPL-3.0-only notice retained. |
| `func_001d2ec8` | 200 B | `src/nw4c/snd/snd_DriverCmd_AuxSend.cpp` | `middleware` | `func_001d2ec8` | NW4C sequence aux-send command enqueue; derives `SequenceAuxSendSound : SequenceSound` and `AuxSendEvent : StreamEvent` (0 casts). GPL-3.0-only notice retained. |
| `func_001d3164` | 104 B | `src/nw4c/snd/snd_DriverCmd_StartStream.cpp` | `middleware` | `func_001d3164` | NW4C sequence start command enqueue; derives `SequenceStartSound : SequenceSound` and `SequenceStartCmdEvent : StreamEvent` (0 casts), uses `game/runtime.h`. GPL-3.0-only notice retained. |
| `func_001d9bac` | 104 B | `src/nw4c/snd/snd_DriverCmd_StartStreamPlayer.cpp` | `middleware` | `func_001d9bac` | NW4C stream start command enqueue; derives `StreamStartEvent : StreamEvent`, embeds `SoundPlaybackState playback` at `+0x124` (`StreamSound` leaves `+0x121` opaque in header). |
| `func_0019e81c` | 584 B | `src/sdk/fs/fs_translate_service_result.cpp` | `middleware` | `func_0019e81c` | CTR-SDK `nn::fs` service-result translator reconciled to canonical `ServiceResult` (`include/game/service_result.h`). |
| `func_001c0fb8` | 176 B | `src/game/exam/exam_frame_displays_init.cpp` | `game` | `func_001c0fb8` | Exam frame display initializer using canonical `DisplayHandle` (`include/game/screen.h`) and `bss_00290e60` (`include/game/pane_descriptors.h`). Preserves `ORIGINAL BUG:` comment. |
| `func_001779ec` | 152 B | `src/engine/layout/feature_slot_set_visibility_flags.cpp` | `game` | `func_001779ec` | Feature slot visibility flags setter mirroring accepted `src/checkpoint10/func_00177a84.cpp` (same `+0x18`/`+0x4c`/stride `0x54` layout). |
| `func_001c2a34` | 336 B | `src/game/menu/main_menu_calendar_prepare.cpp` | `game` | `func_001c2a34` | Main menu calendar display setup using canonical `W6DisplayCollection` (`include/game/display_groups.h`) and `bss_00290d8c`. Preserves `ORIGINAL BUG:` comments. |
| `func_001cb4d0` | 336 B | `src/nw4c/gfx_SceneNode__CreateCallbacks.cpp` | `game` | `_ZN2nw3gfx9SceneNode15CreateCallbacksEPNS_2os10IAllocatorE` | Authentic NW4C `nw::gfx::SceneNode::CreateCallbacks(os::IAllocator*)`; symbol `_ZN2nw3gfx9SceneNode15CreateCallbacksEPNS_2os10IAllocatorE` ALREADY exists in `config/names.json`. GPL-3.0-only notice added. |

## 4. Non-`game` Profiled Third-Party Units (`sdk` / `middleware`)

Exactly **15 units** (2,860 B) use a non-`game` profile (`sdk`: 1, `middleware`: 14). **100% live under genuine third-party directories (`src/sdk/`, `src/nw4c/`, `src/hwr/`)**; **0** non-`game` units exist under `src/game/` or `src/engine/`. (One candidate, `func_00172994`, was excluded and recorded in `held_for_review.json` because it lived under `src/engine/audio/` and only matched under `middleware`.)

| Function | Size | Source | Profile | Third-Party Subsystem |
|---|---:|---|---|---|
| `func_00158f28` | 612 B | `src/hwr/hwr_compute_histogram_quartiles.c` | `middleware` | PUX HWR 2.0.1 |
| `func_00140c98` | 52 B | `src/nw4c/snd/snd_sound_type1_is_enabled.c` | `middleware` | NintendoWare4Ctr (`nw::snd`) |
| `func_001472a4` | 236 B | `src/nw4c/snd/snd_sound_subsystem_init.c` | `middleware` | NintendoWare4Ctr (`nw::snd`) |
| `func_001d2f90` | 88 B | `src/nw4c/snd/snd_sequence_auxiliary_command.c` | `middleware` | NintendoWare4Ctr (`nw::snd`) |
| `func_001d9ca0` | 68 B | `src/nw4c/snd/snd_stream_buffer_release.c` | `middleware` | NintendoWare4Ctr (`nw::snd`) |
| `func_00164efc` | 336 B | `src/nw4c/snd/snd_MmlParser_ReadArg.cpp` | `middleware` | NintendoWare4Ctr (`nw::snd`) |
| `func_001d2ec8` | 200 B | `src/nw4c/snd/snd_DriverCmd_AuxSend.cpp` | `middleware` | NintendoWare4Ctr (`nw::snd`) |
| `func_001d3164` | 104 B | `src/nw4c/snd/snd_DriverCmd_StartStream.cpp` | `middleware` | NintendoWare4Ctr (`nw::snd`) |
| `func_001d9bac` | 104 B | `src/nw4c/snd/snd_DriverCmd_StartStreamPlayer.cpp` | `middleware` | NintendoWare4Ctr (`nw::snd`) |
| `func_0010bef8` | 104 B | `src/sdk/os/os_init_device_memory_arena.c` | `middleware` | CTR-SDK (`nn::os`/`nn::fs`/`nn::gx`/`nn::apt`) |
| `func_00137c84` | 80 B | `src/sdk/gx/gsp_ipc_00130042_get_gpu_status.c` | `middleware` | CTR-SDK (`nn::os`/`nn::fs`/`nn::gx`/`nn::apt`) |
| `func_0013effc` | 112 B | `src/sdk/apt/apt_ipc_00060040_get_applet_info.c` | `middleware` | CTR-SDK (`nn::os`/`nn::fs`/`nn::gx`/`nn::apt`) |
| `func_0019e81c` | 584 B | `src/sdk/fs/fs_translate_service_result.cpp` | `middleware` | CTR-SDK (`nn::os`/`nn::fs`/`nn::gx`/`nn::apt`) |
| `func_001822d4` | 40 B | `src/sdk/fs/fs_file_session_require_handle_b.c` | `middleware` | CTR-SDK (`nn::os`/`nn::fs`/`nn::gx`/`nn::apt`) |
| `func_0012dbf0` | 140 B | `src/sdk/fs/fs_service_list_append.c` | `sdk` | CTR-SDK (`nn::os`/`nn::fs`/`nn::gx`/`nn::apt`) |

## 5. Preserved `ORIGINAL BUG:` Sites

All six display-panel initialization functions below preserve the original game's unchecked `func_0017a818(...)` return pointer before `if (table->count > 0) func_0017a968(&object->base, ...)` and carry explicit `/* ORIGINAL BUG: label setup is not skipped if allocation fails. */` comments:

- `func_001c1b14` (`src/engine/layout/display_handle_group_init_9.c`)
- `func_001c3218` (`src/engine/layout/display_handle_group_init_3.c`)
- `func_001c38ac` (`src/engine/layout/display_handle_group_init_19.c`)
- `func_001c4340` (`src/engine/layout/display_handle_group_init_18.c`)
- `func_001c0fb8` (`src/game/exam/exam_frame_displays_init.cpp`)
- `func_001c2a34` (`src/game/menu/main_menu_calendar_prepare.cpp`)

## 6. Discharged Held-Contract Residue Entries (`docs/rulings/2026-10-25-held-contract-residue.json`)

Twelve units from `wave-dei-held` were historically held in `c010`/`c011` and are included here ONLY because their underlying contract defects have been completely discharged without header edits:

| Function | Final Source | Profile | Contract Discharge Summary |
|---|---|---|---|
| `func_00135f1c` | `src/engine/system/tagged_buffer_init.c` | `game` | Updated stale TaggedBufferState field names to canonical bss_0049cbc0.allocation.{buffer,count,capacity} from game/runtime.h, game/exp_heap.h, and game/startup.h. |
| `func_00140c98` | `src/nw4c/snd/snd_sound_type1_is_enabled.c` | `middleware` | Reconciled prototype to canonical const struct SoundType1Details* from game/sound_format.h and passed &details->option_flags to func_0018279c. |
| `func_001472a4` | `src/nw4c/snd/snd_sound_subsystem_init.c` | `middleware` | Updated stale SoundSubsystem field accesses to canonical manager->master_volume.active and manager->master_volume.output_mode in game/audio_voice.h. |
| `func_00170e58` | `src/engine/layout/screen_slot_enable_and_label.cpp` | `game` | Discharged c011-r5 WidgetSlot.object ResourceEvent* vs DisplayObject* hold by reading ResourceEvent* directly and upcasting &object->base (0 casts). |
| `func_00183758` | `src/nw4c/snd/snd_voice_stop.c` | `game` | Reconciled to `AudioVoice` (`include/game/audio_voice.h` + `game/scene_lifecycle.h`); removed redundant inline `extern func_001835b8`; upgraded to `game` profile. |
| `func_001af258` | `src/engine/layout/screen_set_four_slots_active.c` | `game` | Discharged c011-r5 WidgetSlot.object hold in pure C by reading struct ResourceEvent* and upcasting &object->base to func_0015ea68 (0 casts). |
| `func_001c1b14` | `src/engine/layout/display_handle_group_init_9.c` | `game` | Converted to pure C receiving canonical struct ResourceEvent* from func_0017a818 and upcasting &object->base to func_0017a968 (0 casts). |
| `func_001c3218` | `src/engine/layout/display_handle_group_init_3.c` | `game` | Discharged c012r4 collect-r31 hold in pure C using canonical struct ResourceEvent* from func_0017a818 and upcasting &object->base to func_0017a968 (0 casts). |
| `func_001c38ac` | `src/engine/layout/display_handle_group_init_19.c` | `game` | Converted to pure C using game/property_descriptor.h (bss_002910b4[20]), canonical struct ResourceEvent* from func_0017a818, and &object->base upcast (0 casts). |
| `func_001c4340` | `src/engine/layout/display_handle_group_init_18.c` | `game` | Converted to pure C using game/property_descriptor.h (bss_0029101c[19]), canonical struct ResourceEvent* from func_0017a818, and &object->base upcast (0 casts). |
| `func_001d2f90` | `src/nw4c/snd/snd_sequence_auxiliary_command.c` | `middleware` | Discharged C011R6-SWEEP-02 (92/88 C++ placement-new mismatch & prior downcast) by writing clean pure C receiving raw void* arena memory from func_0019147c into struct SequenceAuxiliaryEvent* and upcasting &event->base to func_00191458 (0 casts). |
| `func_001d9ca0` | `src/nw4c/snd/snd_stream_buffer_release.c` | `middleware` | Discharged `c010` downcast hold with pure-C derived `struct BufferReleaseEvent` and `&event->base` upcast (0 casts); rehomed to `src/nw4c/snd/` as NW4C sound command callback. |

## 7. Proposed `config/names.json` Additions (`extra_names.json`)

Two `[INFERENCE]` C++ mangled symbols are required for the two newly matched NintendoWare4Ctr `nw::lyt` units (`src/nw4c/gfx_SceneNode__CreateCallbacks.cpp` uses `_ZN2nw3gfx9SceneNode15CreateCallbacksEPNS_2os10IAllocatorE`, which is already in `config/names.json`). Both entries were verified to have **0 symbol or address collisions** against both `HEAD` and `seq-17` (`9db0a283f`) `config/names.json`:

- `_ZN2nw3lyt8Material7AnimateEv` -> `0x001cfdd8` (`1899992`): [INFERENCE] Exact ARMCC C++ mangled symbol for nw::lyt::Material::Animate() emitted by src/nw4c/lyt_Material__Animate.cpp; byte-exact MATCH at 0x001cfdd8 (76 B) under game profile.
- `_ZN2nw3lyt4Pane11AnimateSelfEj` -> `0x001cd384` (`1889156`): [INFERENCE] Exact ARMCC C++ mangled symbol for nw::lyt::Pane::AnimateSelf(u32) emitted by src/nw4c/lyt_Pane__AnimateSelf.cpp; byte-exact MATCH at 0x001cd384 (184 B) under game profile.

## 8. Third-Party License & Provenance Notes (`THIRD_PARTY.md`)

Six NW4C C++ files retain `SPDX-License-Identifier: GPL-3.0-only` headers pointing to pinned `ctrdecomp/NintendoWare4Ctr` commit `15ddb5632db5a6f0d2f46e3827fc78df468684bd`, `src/nw4c/LICENSE.txt`, and `THIRD_PARTY.md`:

- `src/nw4c/lyt_Material__Animate.cpp`
- `src/nw4c/lyt_Pane__AnimateSelf.cpp`
- `src/nw4c/gfx_SceneNode__CreateCallbacks.cpp`
- `src/nw4c/snd/snd_MmlParser_ReadArg.cpp`
- `src/nw4c/snd/snd_DriverCmd_AuxSend.cpp`
- `src/nw4c/snd/snd_DriverCmd_StartStream.cpp`


## 9. Additional Zero-Header Units Folded In From Finished `hwr-cl08-finisher` & `nw4c-close-finisher` (+3 functions, +620 B)

- `func_0017b4ac` (`src/hwr/hwr_sort_recognition_candidates.c`, 264 B, `middleware`, pure C): PUX HWR 2.0.1 quicksort on canonical `struct RecognitionList` (`include/game/hwr_runtime.h`). `0` casts, `0` ARMCC extensions, `0` argcheck issues.
- `func_0015ad74` (`src/hwr/hwr_classify_stroke_direction.c`, 288 B, `middleware`, pure C): PUX HWR 2.0.1 16-direction stroke octant classifier. `0` headers, `0` casts, `0` ARMCC extensions, `0` argcheck issues.
- `func_001f44bc` (`src/nw4c/snd/snd_bank_file_get_instrument.cpp`, 68 B, `middleware`, C++): Authentic NW4C `nw::snd::internal::BankFile::InfoBlockBody::GetInstrument` using canonical `<nw/snd/snd_BankFile.h>`. Retains `SPDX-License-Identifier: GPL-3.0-only` notice; `0` `_ZTV`/`_ZTI`/`_ZTS` emissions.
