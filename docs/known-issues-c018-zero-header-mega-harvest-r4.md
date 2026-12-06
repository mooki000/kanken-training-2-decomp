# Known Issues — `c018-zero-header-mega-harvest-r4`

## Scope & Remediation Summary (`c018-zero-header-mega-harvest-r3` → `r4`)

- **Scope:** **36** newly matched Phase 2 functions totaling **6,716 B** (`0.5996%` of `1,120,082 B` `.text`), with **zero edits to `include/`**, **zero moves**, and **no linker-model transition** (`armlink5-inline-branchnop-v6` + `anonymous-string-records-v1`, identical to seq 17).
- **Language split:** **23 pure-C units** (`3,860 B`) and **13 C++ units** (`2,856 B`).
- **Remediation from `codex-c018-r3` (`F01`):** Removed the stale duplicate `inline void Pane::AnimateSelf(u32)` (and its unused `GetMaterial`/`GetMaterialNum` inline stubs) from accepted unit `src/nw4c/lyt_Pane__Animate.cpp` so `nw::lyt::Pane::AnimateSelf(u32)` has a single ODR-compliant out-of-line definition in `src/nw4c/lyt_Pane__AnimateSelf.cpp` (`lyt_Pane__Animate.cpp` remains byte-identical `MATCH` at `0x001cdaa4`; `37` review-required functions total: `36` new + `1` revised).
- **Prior remediations from `codex-c018`/`r2` and `claude-c018`/`r2`:**
  - **`codex F01` (`func_001dfcb0`):** Added explicit `ORIGINAL BUG:` comment in `src/game/training/training_item_category_step.c` documenting the preserved unchecked `func_0017a4e8(...)` return passed to `func_0017a49c` / `r41279_item_category`.
  - **`codex F02` (`func_001f44bc`):** Replaced the free `extern "C" func_001f44bc(const InfoBlockBody*, u32)` wrapper with the authentic declared C++ member `const BankFile::Instrument *nw::snd::internal::BankFile::InfoBlockBody::GetInstrument(int programNo) const` (`include/nw/snd/snd_BankFile.h:40`), adding `[INFERENCE]` mangled binding `_ZNK2nw3snd8internal8BankFile13InfoBlockBody13GetInstrumentEi` (`0x001f44bc`) to `config/names.json`.
  - **`codex F03` (`func_00164efc`):** Replaced signed left-shift (`ReadVar`) and signed multiplication (`case 4`) in `src/nw4c/snd/snd_MmlParser_ReadArg.cpp` with defined `u32` intermediates and explicit `ORIGINAL BUG:` comments preserving exact 32-bit wrap behavior without C++ signed-overflow UB.
  - **`codex F04` (`func_0017b4ac`):** Replaced relational pointer comparisons on `const struct RecognitionCandidate *` in `src/hwr/hwr_sort_recognition_candidates.c` with explicit `uintptr_t` address-order comparisons (`<stdint.h>`).
  - **`codex F05` / `claude F04`:** Reconciled every count, table, bug note, and qualification in this checkpoint-specific record (`36` units, `23` pure-C, `13` C++, `18` non-`game`-profiled third-party units, `3` added `[INFERENCE]` names, `12` `ORIGINAL BUG:` comments across `9` functions, plus `claude F02`/`F03` codegen-shape notes below).
- **ELF & static hygiene:** `0` `_ZTV`/`_ZTI`/`_ZTS` definitions across all 36 compiled objects; `0` `__asm`, `0` `offsetof`, `0` `reinterpret_cast`, `0` backward pointer arithmetic, `0` overlapping global aliases, `0` `inline_nop`, `0` `branchnop`, `0` `L1` anonymous string literals.

## 1. Documented ARMCC Extensions (Direct & Inline-Wrapper Sites)

Per `docs/rulings/2026-10-17-armcc-extensions.md`, all **5 units** using documented ARMCC extensions directly or via inline wrapper headers (`include/ctr/ipc.h`, `include/ctr/svc.h`, `include/ctr/cp15.h`) are listed below:

| Function | Source | Profile | Extensions (Direct / Wrapper) | Purpose |
|---|---|---|---|---|
| `func_001362f0` | `src/sdk/misc/ac_ipc_00010000_create_default_config.c` | `game` | `__schedule_barrier()` (2x direct); `svcSendSyncRequest` (`__svc(0x32)`); `ctrIpcCommandBuffer()` & `ctrIpcStaticBufferWords()` (CP15 TLS read) | AC IPC `0x00010000` (`CreateDefaultConfig`): saves/restores TLS+0x180 static-buffer descriptor around `svcSendSyncRequest`. |
| `func_00137c84` | `src/sdk/gx/gsp_ipc_00130042_get_gpu_status.c` | `middleware` | `svcSendSyncRequest` (`__svc(0x32)`); `ctrIpcCommandBuffer()` (CP15 TLS read) | GSP IPC `0x00130042` request/response marshaling. |
| `func_0013effc` | `src/sdk/apt/apt_ipc_00060040_get_applet_info.c` | `middleware` | `svcSendSyncRequest` (`__svc(0x32)`); `ctrIpcCommandBuffer()` (CP15 TLS read) | APT IPC `0x00060040` (`GetAppletInfo`) request/response marshaling. |
| `func_001a00a4` | `src/sdk/crt/crt_aeabi_errno_addr.c` | `game` | `__schedule_barrier()` (1x direct) | ARM EABI `__aeabi_errno_addr` (see codegen-shape qualification in §6). |
| `func_001822d4` | `src/sdk/fs/fs_file_session_require_handle_b.c` | `middleware` | `__current_pc()` (1x direct); `__forceinline` (`CheckResult`) | CTR-SDK FS file-session handle guard passing caller PC to fatal result handler `func_0019d6c4`. |

## 2. Linker-Model Rewrites & Helper Reuse (`1` R1 Caller)

- **`inline_nop` sites:** `0`. **`branchnop` sites:** `0`. **`L1` string-record rewrites:** `0`.
- **`inline_insn` (R1 removed-callee) sites:** **1 unit**:
  - **`func_001dfcb0` (`src/game/training/training_item_category_step.c`, 472 B, `game`):**
    - Reuses the already-accepted helper `r41279_item_category(const struct MenuItem *item)` defined in `src/models/func_001ddde4/item_accessors.c` (declared in `include/game/text.h:55`). Carries the explicit `[INFERENCE]` comment at the call site.
    - Standalone `match.py` note: because `src/models/func_001ddde4/item_accessors.c` also defines an unreferenced sibling helper (`r41279_item_identifier`), standalone `match.py` requires passing a single-helper copy of `r41279_item_category`; full builds A and B link the existing `item_accessors.c` verbatim.

## 3. C++ Units (13 Total, Unchecked by C-Only `interfaces.py` & `argcheck.py`)

All **13 C++ units** (`2,856 B`) define zero `_ZTV`/`_ZTI`/`_ZTS` symbols and match canonical headers:

| Function | Size | Source | Profile | Exported Symbol | Notes |
|---|---:|---|---|---|---|
| `func_00170e58` | 200 B | `src/engine/layout/screen_slot_enable_and_label.cpp` | `game` | `func_00170e58` | Discharges c011-r5 `ResourceEvent*` hold; matches `include/game/pane_descriptors.h:68`. |
| `func_001cfdd8` | 76 B | `src/nw4c/lyt_Material__Animate.cpp` | `game` | `_ZN2nw3lyt8Material7AnimateEv` | Authentic `nw::lyt::Material::Animate()`; GPL-3.0-only notice retained. |
| `func_001cd384` | 184 B | `src/nw4c/lyt_Pane__AnimateSelf.cpp` | `game` | `_ZN2nw3lyt4Pane11AnimateSelfEj` | Authentic `nw::lyt::Pane::AnimateSelf(u32)`; GPL-3.0-only notice retained. |
| `func_00164efc` | 336 B | `src/nw4c/snd/snd_MmlParser_ReadArg.cpp` | `middleware` | `func_00164efc` | NW4C `MmlParser::ReadArg`; defined `u32` intermediates + `ORIGINAL BUG:` notes; GPL-3.0-only notice retained. |
| `func_001d2ec8` | 200 B | `src/nw4c/snd/snd_DriverCmd_AuxSend.cpp` | `middleware` | `func_001d2ec8` | NW4C sequence aux-send command enqueue; GPL-3.0-only notice retained. |
| `func_001d3164` | 104 B | `src/nw4c/snd/snd_DriverCmd_StartStream.cpp` | `middleware` | `func_001d3164` | NW4C sequence start command enqueue; GPL-3.0-only notice retained. |
| `func_001d9bac` | 104 B | `src/nw4c/snd/snd_DriverCmd_StartStreamPlayer.cpp` | `middleware` | `func_001d9bac` | NW4C stream start command enqueue; derives `StreamStartEvent : StreamEvent`. |
| `func_001f44bc` | 68 B | `src/nw4c/snd/snd_bank_file_get_instrument.cpp` | `middleware` | `_ZNK2nw3snd8internal8BankFile13InfoBlockBody13GetInstrumentEi` | Authentic declared `BankFile::InfoBlockBody::GetInstrument(int) const` (`include/nw/snd/snd_BankFile.h:40`); GPL-3.0-only notice retained. |
| `func_0019e81c` | 584 B | `src/sdk/fs/fs_translate_service_result.cpp` | `middleware` | `func_0019e81c` | CTR-SDK `nn::fs` service-result translator reconciled to canonical `ServiceResult`. |
| `func_001c0fb8` | 176 B | `src/game/exam/exam_frame_displays_init.cpp` | `game` | `func_001c0fb8` | Exam frame display initializer; preserves `ORIGINAL BUG:` comment. |
| `func_001779ec` | 152 B | `src/engine/layout/feature_slot_set_visibility_flags.cpp` | `game` | `func_001779ec` | Feature slot visibility flags setter mirroring `src/checkpoint10/func_00177a84.cpp`. |
| `func_001c2a34` | 336 B | `src/game/menu/main_menu_calendar_prepare.cpp` | `game` | `func_001c2a34` | Main menu calendar display setup; preserves `ORIGINAL BUG:` comments. |
| `func_001cb4d0` | 336 B | `src/nw4c/gfx_SceneNode__CreateCallbacks.cpp` | `game` | `_ZN2nw3gfx9SceneNode15CreateCallbacksEPNS_2os10IAllocatorE` | Authentic `nw::gfx::SceneNode::CreateCallbacks(os::IAllocator*)`; GPL-3.0-only notice retained. |

## 4. Non-`game` Profiled Third-Party Units (18 Total: `sdk`: 1, `middleware`: 17)

All **18 non-`game`-profiled units** (`3,480 B`) live exclusively under genuine third-party directories (`src/hwr/`, `src/nw4c/`, `src/sdk/`); **0** non-`game` units exist under `src/game/` or `src/engine/`:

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
| `func_001d2ec8` | 200 B | `src/nw4c/snd/snd_DriverCmd_AuxSend.cpp` | `middleware` | NintendoWare4Ctr (`nw::snd`) |
| `func_001d3164` | 104 B | `src/nw4c/snd/snd_DriverCmd_StartStream.cpp` | `middleware` | NintendoWare4Ctr (`nw::snd`) |
| `func_001d9bac` | 104 B | `src/nw4c/snd/snd_DriverCmd_StartStreamPlayer.cpp` | `middleware` | NintendoWare4Ctr (`nw::snd`) |
| `func_001f44bc` | 68 B | `src/nw4c/snd/snd_bank_file_get_instrument.cpp` | `middleware` | NintendoWare4Ctr (`nw::snd`) |
| `func_0010bef8` | 104 B | `src/sdk/os/os_init_device_memory_arena.c` | `middleware` | CTR-SDK (`nn::os`) |
| `func_00137c84` | 80 B | `src/sdk/gx/gsp_ipc_00130042_get_gpu_status.c` | `middleware` | CTR-SDK (`nn::gx`) |
| `func_0013effc` | 112 B | `src/sdk/apt/apt_ipc_00060040_get_applet_info.c` | `middleware` | CTR-SDK (`nn::apt`) |
| `func_0019e81c` | 584 B | `src/sdk/fs/fs_translate_service_result.cpp` | `middleware` | CTR-SDK (`nn::fs`) |
| `func_001822d4` | 40 B | `src/sdk/fs/fs_file_session_require_handle_b.c` | `middleware` | CTR-SDK (`nn::fs`) |
| `func_0012dbf0` | 140 B | `src/sdk/fs/fs_service_list_append.c` | `sdk` | CTR-SDK (`nn::fs`) |

## 5. Preserved `ORIGINAL BUG:` Comments (12 Distinct Comments Across 9 Functions)

- **Eight unchecked `func_0017a818(...)` allocation sites across 6 functions:** `func_001c1b14` (1), `func_001c3218` (1), `func_001c38ac` (1), `func_001c4340` (1), `func_001c0fb8` (1), `func_001c2a34` (3).
- **Unchecked `func_0019d798(...)` heap-1 allocation site (`codex-c018-r2 F01`):** `func_00135f1c` (`src/engine/system/tagged_buffer_init.c`, 1 comment) dereferences `records[i].active` when `count > 0` without checking whether `func_0019d798` returned `NULL`.
- **Unchecked `func_0017a4e8(...)` lookup site:** `func_001dfcb0` (`src/game/training/training_item_category_step.c`, 1 comment) passes potentially null `page` to `func_0017a49c` / `r41279_item_category`.
- **32-bit wrap arithmetic without input bounds:** `func_00164efc` (`src/nw4c/snd/snd_MmlParser_ReadArg.cpp`, 2 comments: `ReadVar` unbounded 7-bit shift and `case 4` `(max - min + 1) * rand` 32-bit wrap when `min == -32768`, `max == 32767`, `rand == 32768`), expressed with defined `u32` intermediates.

## 6. Codegen-Shape Qualifications (`claude-c018` `F02`/`F03`)

- **`func_001a00a4` (`src/sdk/crt/crt_aeabi_errno_addr.c`):** `if (errno_address == 0) __schedule_barrier();` preserves the original ARMCC flag-setting `cmp` without runtime side effect (codegen-shape qualification).
- **`func_0010bef8` (`src/sdk/os/os_init_device_memory_arena.c`, `codex-c018-r2 F02` / `claude-c018-r2 F01`):** `struct PageInfo` is 4 B (`sizeof(PageInfo) == 4`, `sizeof(PageInfo[2]) == 8`). Declaring `struct PageInfo page[2]` and using `page[0]` preserves the original 24-byte stack frame's slot placement (`scalar` or `page[1]` retains the 24-byte frame size but alters stack-slot offsets; stack-slot placement qualification).

## 7. Discharged Held-Contract Residue Entries (12 Total)

Twelve units historically held in `c010`/`c011` (`docs/rulings/2026-10-25-held-contract-residue.json`) are cleanly discharged without header edits: `func_00135f1c`, `func_00140c98`, `func_001472a4`, `func_00170e58`, `func_00183758`, `func_001af258`, `func_001c1b14`, `func_001c3218`, `func_001c38ac`, `func_001c4340`, `func_001d2f90`, `func_001d9ca0`.

## 8. `config/names.json` Additions (`3` `[INFERENCE]` Symbols, `0` Collisions)

- `_ZN2nw3lyt8Material7AnimateEv` (`0x001cfdd8`, 76 B): `src/nw4c/lyt_Material__Animate.cpp`.
- `_ZN2nw3lyt4Pane11AnimateSelfEj` (`0x001cd384`, 184 B): `src/nw4c/lyt_Pane__AnimateSelf.cpp`.
- `_ZNK2nw3snd8internal8BankFile13InfoBlockBody13GetInstrumentEi` (`0x001f44bc`, 68 B): `src/nw4c/snd/snd_bank_file_get_instrument.cpp` (matches `include/nw/snd/snd_BankFile.h:40`).

## 9. Third-Party License & Provenance Notes (`THIRD_PARTY.md`)

Seven NW4C C++ files retain `SPDX-License-Identifier: GPL-3.0-only` notices citing pinned `ctrdecomp/NintendoWare4Ctr` commit `15ddb5632db5a6f0d2f46e3827fc78df468684bd`, `src/nw4c/LICENSE.txt`, and `THIRD_PARTY.md`: `lyt_Material__Animate.cpp`, `lyt_Pane__AnimateSelf.cpp`, `gfx_SceneNode__CreateCallbacks.cpp`, `snd_MmlParser_ReadArg.cpp`, `snd_DriverCmd_AuxSend.cpp`, `snd_DriverCmd_StartStream.cpp`, and `snd_bank_file_get_instrument.cpp`.
