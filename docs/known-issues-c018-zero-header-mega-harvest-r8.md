# Known Issues — `c018-zero-header-mega-harvest-r8`

## Scope & Remediation Summary (`c018-zero-header-mega-harvest-r7` → `r8`)

- **Scope:** **24** newly matched Phase 2 functions totaling **4,680 B** (`0.4178%` of `1,120,082 B` `.text`), with **zero revised existing units**, **zero edits to `include/`**, **zero moves**, and **no linker-model transition** (`armlink5-inline-branchnop-v6` + `anonymous-string-records-v1`, identical to seq 17). Total review-required functions: **24**.
- **Language split:** **19 pure-C units** (`3,156 B`) and **5 C++ units** (`1,524 B`).
- **Remediation from `codex-c018-r7` (`F01`–`F04`) & `claude-c018-r7` (`F01`):**
  - **`codex-c018-r7 F01`–`F03` (`nw::lyt::Pane` / `nw::lyt::Material` pre-migration conflicts):** Withdrew `src/nw4c/lyt_Pane__AnimateSelf.cpp` (`func_001cd384`, 184 B) and `src/nw4c/lyt_Material__Animate.cpp` (`func_001cfdd8`, 76 B), removed their two `config/names.json` entries, and restored the three previously touched `src/nw4c/lyt_Pane__*.cpp` units (`lyt_Pane__Animate.cpp`, `lyt_Pane__FindMaterialByName.cpp`, `lyt_Pane__UnbindAnimation.cpp`) back to finalized seq 17 (`9db0a283f`). Those `nw::lyt::Pane`/`Material` methods are deferred until legacy `LayoutPane`/`LayoutMaterial`/`SceneNode` providers (`src/wave8/func_001cfd94.cpp`, `func_001f01a0.cpp`, `func_001f01a8.cpp`, `src/wave12/func_001f1174.c`, `func_001f1184.c`, `src/wave16/func_001cfd24.cpp`) are reconciled together in the NW4C layout migration checkpoint.
  - **`codex-c018-r7 F04` / `claude-c018-r7 F01`:** Updated this record to match the exact 24-unit scope (zero `lyt_Pane` / `lyt_Material` units revised or added).
- **Prior remediations retained from `r1`–`r7`:**
  - Withdrew `feature_slot_set_visibility_flags.cpp`, the three local sound extension-struct units (`snd_DriverCmd_StartStreamPlayer.cpp`, `snd_DriverCmd_AuxSend.cpp`, `snd_DriverCmd_StartStream.cpp`), the five `DisplayHandle *` group wrapper units (`display_handle_group_init_{9,3,19,18}.c`, `exam_frame_displays_init.cpp`), and `main_menu_calendar_prepare.cpp` (`W6DisplayCollection`).
  - Retained `ORIGINAL BUG:` comments on `func_001dfcb0`, `func_00135f1c`, and `func_00164efc`; authentic declared C++ member `BankFile::InfoBlockBody::GetInstrument(int) const`; defined `u32` intermediates in `MmlParser::ReadArg`; `uintptr_t` address-order comparisons in `hwr_sort_recognition_candidates.c`.
- **Documented follow-ups noted in prior rounds:**
  - `src/nw4c/snd/snd_MmlParser_ReadArg.cpp` (`func_00164efc`): uses a local global-namespace `struct MmlParser` and `extern "C"` wrapper matching existing `game/audio_voice.h` types; migrating it to the namespaced `nw::snd::internal::driver::MmlParser::ReadArg` member is queued for the NW4C sound canonical-header pass.
  - `src/sdk/crt/crt_aeabi_errno_addr.c` (`func_001a00a4`): locally completes opaque `struct RuntimeLibraryContext` (`{reserved00, errno_value}`) and uses `if (errno_address == 0) __schedule_barrier();` (recorded codegen-shape qualification in §6); moving the struct completion into `include/game/runtime_library_context.h` and adjudicating C-library ownership are queued as follow-ups.
- **ELF & static hygiene:** `0` `_ZTV`/`_ZTI`/`_ZTS` definitions across all 24 compiled objects; `0` `__asm`, `0` `offsetof`, `0` `reinterpret_cast`, `0` backward pointer arithmetic, `0` overlapping global aliases, `0` `inline_nop`, `0` `branchnop`, `0` `L1` anonymous string literals.

## 1. Documented ARMCC Extensions (Direct & Inline-Wrapper Sites)

Per `docs/rulings/2026-10-17-armcc-extensions.md`, all **5 units** using documented ARMCC extensions directly or via inline wrapper headers (`include/ctr/ipc.h`, `include/ctr/svc.h`, `include/ctr/cp15.h`) are listed below:

| Function | Source | Profile | Extensions (Direct / Wrapper) | Purpose |
|---|---|---|---|---|
| `func_001362f0` | `src/sdk/misc/ac_ipc_00010000_create_default_config.c` | `game` | `__schedule_barrier()` (2x direct); `svcSendSyncRequest` (`__svc(0x32)`); `ctrIpcCommandBuffer()` & `ctrIpcStaticBufferWords()` (CP15 TLS read) | AC IPC `0x00010000` (`CreateDefaultConfig`): saves/restores TLS+0x180 static-buffer descriptor around `svcSendSyncRequest`. |
| `func_00137c84` | `src/sdk/gx/gsp_ipc_00130042_get_gpu_status.c` | `middleware` | `svcSendSyncRequest` (`__svc(0x32)`); `ctrIpcCommandBuffer()` (CP15 TLS read) | GSP IPC `0x00130042` request/response marshaling. |
| `func_0013effc` | `src/sdk/apt/apt_ipc_00060040_get_applet_info.c` | `middleware` | `svcSendSyncRequest` (`__svc(0x32)`); `ctrIpcCommandBuffer()` (CP15 TLS read) | APT IPC `0x00060040` (`GetAppletInfo`) request/response marshaling. |
| `func_001a00a4` | `src/sdk/crt/crt_aeabi_errno_addr.c` | `game` | `__schedule_barrier()` (1x direct) | ARM EABI `__aeabi_errno_addr` (see codegen-shape qualification in §6). |
| `func_001822d4` | `src/sdk/fs/fs_file_session_require_handle_b.c` | `middleware` | `__current_pc()` (1x direct); `__forceinline` (`CheckResult`) | CTR-SDK FS file-session handle guard passing caller PC to fatal result handler `func_0019d6c4`. |

## 2. Linker-Model Rewrites & Helper Reuse (`1` New R1 Caller)

- **New-unit rewrites (`24` new units):** `0` new `inline_nop` sites, `0` new `branchnop` sites, `0` new `L1` string-record pools. (Across the full `2,775`-unit checkpoint receipts `a` and `b`, inherited seq 17 units account for `212` `branchnop` sites, `66` `inline_nop` sites, and `1` `L1` anonymous string pool with `49` records.)
- **New `inline_insn` (R1 removed-callee) sites:** **1 unit**:
  - **`func_001dfcb0` (`src/game/training/training_item_category_step.c`, 472 B, `game`):**
    - Reuses the already-accepted helper `r41279_item_category(const struct MenuItem *item)` defined in `src/models/func_001ddde4/item_accessors.c` (declared in `include/game/text.h:55`). Carries the explicit `[INFERENCE]` comment at the call site.
    - Standalone `match.py` note: because `src/models/func_001ddde4/item_accessors.c` also defines an unreferenced sibling helper (`r41279_item_identifier`), standalone `match.py` requires passing a single-helper copy of `r41279_item_category`; full builds A and B link the existing `item_accessors.c` verbatim.

## 3. C++ Units (5 Total, Unchecked by C-Only `interfaces.py` & `argcheck.py`)

All **5 C++ units** (`1,524 B`) define zero `_ZTV`/`_ZTI`/`_ZTS` symbols:

| Function | Size | Source | Profile | Exported Symbol | Notes |
|---|---:|---|---|---|---|
| `func_00170e58` | 200 B | `src/engine/layout/screen_slot_enable_and_label.cpp` | `game` | `func_00170e58` | Discharges c011-r5 `ResourceEvent*` hold; matches `include/game/pane_descriptors.h:68`. |
| `func_00164efc` | 336 B | `src/nw4c/snd/snd_MmlParser_ReadArg.cpp` | `middleware` | `func_00164efc` | NW4C `MmlParser::ReadArg`; defined `u32` intermediates + `ORIGINAL BUG:` notes; GPL-3.0-only notice retained. |
| `func_001f44bc` | 68 B | `src/nw4c/snd/snd_bank_file_get_instrument.cpp` | `middleware` | `_ZNK2nw3snd8internal8BankFile13InfoBlockBody13GetInstrumentEi` | Authentic declared `BankFile::InfoBlockBody::GetInstrument(int) const` (`include/nw/snd/snd_BankFile.h:40`); GPL-3.0-only notice retained. |
| `func_0019e81c` | 584 B | `src/sdk/fs/fs_translate_service_result.cpp` | `middleware` | `func_0019e81c` | CTR-SDK `nn::fs` service-result translator reconciled to canonical `ServiceResult`. |
| `func_001cb4d0` | 336 B | `src/nw4c/gfx_SceneNode__CreateCallbacks.cpp` | `game` | `_ZN2nw3gfx9SceneNode15CreateCallbacksEPNS_2os10IAllocatorE` | Authentic `nw::gfx::SceneNode::CreateCallbacks(os::IAllocator*)` called by accepted `src/nw4c/gfx_SceneNode.cpp`; GPL-3.0-only notice retained. |

## 4. Non-`game` Profiled Third-Party Units (15 Total: `sdk`: 1, `middleware`: 14)

All **15 non-`game`-profiled units** (`3,072 B`) live exclusively under genuine third-party directories (`src/hwr/`, `src/nw4c/`, `src/sdk/`); **0** non-`game` units exist under `src/game/` or `src/engine/`:

| Function | Size | Source | Profile | Third-Party Subsystem |
|---|---:|---|---|---|
| `func_00158f28` | 612 B | `src/hwr/hwr_compute_histogram_quartiles.c` | `middleware` | PUX HWR 2.0.1 |
| `func_0015ad74` | 288 B | `src/hwr/hwr_classify_stroke_direction.c` | `middleware` | PUX HWR 2.0.1 |
| `func_0017b4ac` | 264 B | `src/hwr/hwr_sort_recognition_candidates.c` | `middleware` | PUX HWR 2.0.1 |
| `func_00140c98` | 52 B | `src/nw4c/snd/snd_sound_type1_is_enabled.c` | `middleware` | NintendoWare4Ctr (`nw::snd`) |
| `func_001472a4` | 236 B | `src/nw4c/snd/snd_sound_subsystem_init.c` | `middleware` | NintendoWare4Ctr (`nw::snd`) |
| `func_001d2f90` | 88 B | `src/nw4c/snd/snd_sequence_auxiliary_command.c` | `middleware` | NintendoWare4Ctr (`nw::snd`) |
| `func_001d9ca0` | 68 B | `src/nw4c/snd/snd_stream_buffer_release.c` | `middleware` | NintendoWare4Ctr (`nw::snd`) |
| `func_00164efc` | 336 B | `src/nw4c/snd/snd_MmlParser_ReadArg.cpp` | `middleware` | NintendoWare4Ctr (`nw::snd`) |
| `func_001f44bc` | 68 B | `src/nw4c/snd/snd_bank_file_get_instrument.cpp` | `middleware` | NintendoWare4Ctr (`nw::snd`) |
| `func_0010bef8` | 104 B | `src/sdk/os/os_init_device_memory_arena.c` | `middleware` | CTR-SDK (`nn::os`) |
| `func_00137c84` | 80 B | `src/sdk/gx/gsp_ipc_00130042_get_gpu_status.c` | `middleware` | CTR-SDK (`nn::gx`) |
| `func_0013effc` | 112 B | `src/sdk/apt/apt_ipc_00060040_get_applet_info.c` | `middleware` | CTR-SDK (`nn::apt`) |
| `func_0019e81c` | 584 B | `src/sdk/fs/fs_translate_service_result.cpp` | `middleware` | CTR-SDK (`nn::fs`) |
| `func_001822d4` | 40 B | `src/sdk/fs/fs_file_session_require_handle_b.c` | `middleware` | CTR-SDK (`nn::fs`) |
| `func_0012dbf0` | 140 B | `src/sdk/fs/fs_service_list_append.c` | `sdk` | CTR-SDK (`nn::fs`) |

## 5. Preserved `ORIGINAL BUG:` Comments (4 Distinct Comments Across 3 Functions)

- **Unchecked `func_0019d798(...)` heap-1 allocation site (`codex-c018-r2 F01`):** `func_00135f1c` (`src/engine/system/tagged_buffer_init.c`, 1 comment) dereferences `records[i].active` when `count > 0` without checking whether `func_0019d798` returned `NULL`.
- **Unchecked `func_0017a4e8(...)` lookup site:** `func_001dfcb0` (`src/game/training/training_item_category_step.c`, 1 comment) passes potentially null `page` to `func_0017a49c` and passes its returned item to `r41279_item_category`.
- **32-bit wrap arithmetic without input bounds:** `func_00164efc` (`src/nw4c/snd/snd_MmlParser_ReadArg.cpp`, 2 comments: `ReadVar` unbounded 7-bit shift and `case 4` `(max - min + 1) * rand` 32-bit wrap when `min == -32768`, `max == 32767`, `rand == 32768`), expressed with defined `u32` intermediates.

## 6. Codegen-Shape Qualifications (`claude-c018` `F02`/`F03` & `claude-c018-r8` `F01`)

- **`func_001a00a4` (`src/sdk/crt/crt_aeabi_errno_addr.c`):** `if (errno_address == 0) __schedule_barrier();` preserves the original ARMCC flag-setting `cmp` without runtime side effect (codegen-shape qualification).
- **`func_0010bef8` (`src/sdk/os/os_init_device_memory_arena.c`, `codex-c018-r2 F02` / `claude-c018-r2 F01`):** `struct PageInfo` is 4 B (`sizeof(PageInfo) == 4`, `sizeof(PageInfo[2]) == 8`). Declaring `struct PageInfo page[2]` and using `page[0]` preserves the original 24-byte stack frame's slot placement (`scalar` or `page[1]` retains the 24-byte frame size but alters stack-slot offsets; stack-slot placement qualification).
- **Semantically neutral register-allocation/scheduling locals recorded per `claude-c018-r8 F01` (zero dead code, identical semantics):**
  - `func_001951dc` (`src/engine/archive/archive_release_toc_entry.c`): scoped `int invalid_id = -1; entry->id = invalid_id;` preserves ARMCC's store schedule.
  - `func_0012dbf0` (`src/sdk/fs/fs_service_list_append.c`): `unsigned zero = 0;` and single-case `switch (result >> 31)` preserve ARMCC's register allocation and branch sequence.
  - `func_0013effc` (`src/sdk/apt/apt_ipc_00060040_get_applet_info.c`): local aliases `out_pid`/`out_media`/`out_reg`/`out_load`/`out_attr` preserve ARMCC's argument save order across `svcSendSyncRequest`.
  - `func_00137c84` (`src/sdk/gx/gsp_ipc_00130042_get_gpu_status.c`): local aliases `out2`/`out4` preserve ARMCC's argument register assignment across `svcSendSyncRequest`.
  - `func_0019e81c` (`src/sdk/fs/fs_translate_service_result.cpp`): local `Result selected = code;` preserves ARMCC's switch-result register assignment.

## 7. Discharged Held-Contract Residue Entries (8 Total)

Eight units historically held in `c010`/`c011` (`docs/rulings/2026-10-25-held-contract-residue.json`) are cleanly discharged without header edits: `func_00135f1c`, `func_00140c98`, `func_001472a4`, `func_00170e58`, `func_00183758`, `func_001af258`, `func_001d2f90`, `func_001d9ca0`.

## 8. `config/names.json` Additions (`1` `[INFERENCE]` Symbol, `0` Collisions)

- `_ZNK2nw3snd8internal8BankFile13InfoBlockBody13GetInstrumentEi` (`0x001f44bc`, 68 B): `src/nw4c/snd/snd_bank_file_get_instrument.cpp` (matches `include/nw/snd/snd_BankFile.h:40`).

## 9. Third-Party License & Provenance Notes (`THIRD_PARTY.md`)

Three NW4C C++ files (`gfx_SceneNode__CreateCallbacks.cpp`, `snd_MmlParser_ReadArg.cpp`, `snd_bank_file_get_instrument.cpp`) retain `SPDX-License-Identifier: GPL-3.0-only` notices citing pinned `ctrdecomp/NintendoWare4Ctr` commit `15ddb5632db5a6f0d2f46e3827fc78df468684bd`, `src/nw4c/LICENSE.txt`, and `THIRD_PARTY.md`.
