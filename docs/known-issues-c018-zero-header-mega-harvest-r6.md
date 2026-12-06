# Known Issues — `c018-zero-header-mega-harvest-r6`

## Scope & Remediation Summary (`c018-zero-header-mega-harvest-r5` → `r6`)

- **Scope:** **27** newly matched Phase 2 functions totaling **5,276 B** (`0.4710%` of `1,120,082 B` `.text`), plus **3** revised accepted `nw::lyt::Pane` units (`lyt_Pane__Animate.cpp` `0x001cdaa4`, `lyt_Pane__FindMaterialByName.cpp` `0x001cd914`, `lyt_Pane__UnbindAnimation.cpp` `0x001cd8a0`) = **30 review-required functions total**, with **zero edits to `include/`**, **zero moves**, and **no linker-model transition** (`armlink5-inline-branchnop-v6` + `anonymous-string-records-v1`, identical to seq 17).
- **Language split (new units):** **19 pure-C units** (`3,156 B`) and **8 C++ units** (`2,120 B`). Including the **3** revised accepted C++ `lyt_Pane__*.cpp` units (`lyt_Pane__Animate.cpp` 108 B, `lyt_Pane__FindMaterialByName.cpp` 196 B, `lyt_Pane__UnbindAnimation.cpp` 100 B), **11** of the 30 review-required units are C++.
- **Remediation from `codex-c018-r5` (`F01`–`F03`) & `claude-c018-r5` (`F04`):**
  - **`codex-c018-r5 F01`–`F03` (parallel `DisplayHandle *` wrapper types conflicting with accepted scene/cleanup receiver types):** Withdrew all five `DisplayHandle *` wrapper units (`src/engine/layout/display_handle_group_init_9.c` `func_001c1b14`, `display_handle_group_init_3.c` `func_001c3218`, `display_handle_group_init_19.c` `func_001c38ac`, `display_handle_group_init_18.c` `func_001c4340`, and `src/game/exam/exam_frame_displays_init.cpp` `func_001c0fb8`) so they can be reconciled onto canonical shared `W17SmallCollection` / `AssetSlot` / `WidgetSlot` headers in a subsequent header-editing checkpoint. All 27 remaining new units and 3 revised `lyt_Pane__*.cpp` units already passed both `claude-c018-r5` and `codex-c018-r5` with zero blockers.
  - **`claude-c018-r5 F04` (documentation profile fix):** Corrected `src/nw4c/lyt_Pane__UnbindAnimation.cpp` existing profile from `game` to `middleware` in §3 and §4 to match the ledger and both build receipts.
- **Prior remediations retained from `r1`–`r5`:**
  - **`codex-c018-r3/r4 F01` (ODR inline stub cleanup):** Removed stale `inline Pane::AnimateSelf(u32)` / `Pane::GetMaterial()` / `Pane::GetMaterial(u32)` / `Pane::GetMaterialNum()` definitions from accepted `src/nw4c/lyt_Pane__Animate.cpp`, `src/nw4c/lyt_Pane__FindMaterialByName.cpp`, and `src/nw4c/lyt_Pane__UnbindAnimation.cpp`. All three remain byte-identical `MATCH` (`0x001cdaa4`, `0x001cd914`, `0x001cd8a0`). Zero inline/non-inline ODR conflicts remain for any symbol defined or referenced by this checkpoint. (One unrelated pre-existing untouched inline helper remains in accepted `src/nw4c/lyt_Layout__UnbindAllAnimation.cpp:41`, deferred to a separate `lyt_Layout.cpp` TU merge pass.)
  - **`codex-c018-r4 F02`:** Withdrew `feature_slot_set_visibility_flags.cpp` and the three local sound extension-struct units (`snd_DriverCmd_StartStreamPlayer.cpp`, `snd_DriverCmd_AuxSend.cpp`, `snd_DriverCmd_StartStream.cpp`).
  - **`codex F01`–`F04`, `codex-c018-r2 F01`:** Retained `ORIGINAL BUG:` comments on `func_001dfcb0`, `func_00135f1c`, and `func_00164efc`; authentic declared C++ member `BankFile::InfoBlockBody::GetInstrument(int) const`; defined `u32` intermediates in `MmlParser::ReadArg`; `uintptr_t` address-order comparisons in `hwr_sort_recognition_candidates.c`.
- **Documented follow-ups noted by `claude-c018-r5` (`F01`–`F03`) & `codex-c018-r5` (`F04`):**
  - `src/nw4c/snd/snd_MmlParser_ReadArg.cpp` (`func_00164efc`): currently uses a local global-namespace `struct MmlParser` and `extern "C"` wrapper matching existing `game/audio_voice.h` types; no ODR violation or accepted-unit conflict exists, and migrating it to the namespaced `nw::snd::internal::driver::MmlParser::ReadArg` member is queued for the NW4C sound canonical-header pass.
  - `src/sdk/crt/crt_aeabi_errno_addr.c` (`func_001a00a4`): locally completes opaque `struct RuntimeLibraryContext` (`{reserved00, errno_value}`) with no conflicting completion elsewhere, and uses `if (errno_address == 0) __schedule_barrier();` (recorded codegen-shape qualification in §6); moving the struct completion into `include/game/runtime_library_context.h` and adjudicating C-library ownership are queued as follow-ups.
- **ELF & static hygiene:** `0` `_ZTV`/`_ZTI`/`_ZTS` definitions across all 30 review-required compiled objects; `0` `__asm`, `0` `offsetof`, `0` `reinterpret_cast`, `0` backward pointer arithmetic, `0` overlapping global aliases, `0` `inline_nop`, `0` `branchnop`, `0` `L1` anonymous string literals.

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

## 3. C++ Units (8 New + 3 Revised Accepted = 11 Review-Required C++ Units, Unchecked by C-Only `interfaces.py` & `argcheck.py`)

All **8 new C++ units** (`2,120 B`) and **3 revised accepted C++ units** define zero `_ZTV`/`_ZTI`/`_ZTS` symbols and match canonical headers:

### New C++ Units (8 Total, `2,120 B`)

| Function | Size | Source | Profile | Exported Symbol | Notes |
|---|---:|---|---|---|---|
| `func_00170e58` | 200 B | `src/engine/layout/screen_slot_enable_and_label.cpp` | `game` | `func_00170e58` | Discharges c011-r5 `ResourceEvent*` hold; matches `include/game/pane_descriptors.h:68`. |
| `func_001cfdd8` | 76 B | `src/nw4c/lyt_Material__Animate.cpp` | `game` | `_ZN2nw3lyt8Material7AnimateEv` | Authentic `nw::lyt::Material::Animate()`; GPL-3.0-only notice retained. |
| `func_001cd384` | 184 B | `src/nw4c/lyt_Pane__AnimateSelf.cpp` | `game` | `_ZN2nw3lyt4Pane11AnimateSelfEj` | Authentic `nw::lyt::Pane::AnimateSelf(u32)`; GPL-3.0-only notice retained. |
| `func_00164efc` | 336 B | `src/nw4c/snd/snd_MmlParser_ReadArg.cpp` | `middleware` | `func_00164efc` | NW4C `MmlParser::ReadArg`; defined `u32` intermediates + `ORIGINAL BUG:` notes; GPL-3.0-only notice retained. |
| `func_001f44bc` | 68 B | `src/nw4c/snd/snd_bank_file_get_instrument.cpp` | `middleware` | `_ZNK2nw3snd8internal8BankFile13InfoBlockBody13GetInstrumentEi` | Authentic declared `BankFile::InfoBlockBody::GetInstrument(int) const` (`include/nw/snd/snd_BankFile.h:40`); GPL-3.0-only notice retained. |
| `func_0019e81c` | 584 B | `src/sdk/fs/fs_translate_service_result.cpp` | `middleware` | `func_0019e81c` | CTR-SDK `nn::fs` service-result translator reconciled to canonical `ServiceResult`. |
| `func_001c2a34` | 336 B | `src/game/menu/main_menu_calendar_prepare.cpp` | `game` | `func_001c2a34` | Main menu calendar display setup; preserves `ORIGINAL BUG:` comments. |
| `func_001cb4d0` | 336 B | `src/nw4c/gfx_SceneNode__CreateCallbacks.cpp` | `game` | `_ZN2nw3gfx9SceneNode15CreateCallbacksEPNS_2os10IAllocatorE` | Authentic `nw::gfx::SceneNode::CreateCallbacks(os::IAllocator*)`; GPL-3.0-only notice retained. |

### Revised Accepted C++ Units (3 Total, Stale Inline Stubs Removed)

| Function | Size | Source | Existing Profile | Exported Symbol | Change |
|---|---:|---|---|---|---|
| `func_001cdaa4` | 108 B | `src/nw4c/lyt_Pane__Animate.cpp` | `middleware` | `_ZN2nw3lyt4Pane7AnimateEj` | Deleted stale `inline Pane::AnimateSelf(u32)` and unused `inline Pane::GetMaterial*` stubs. |
| `func_001cd914` | 196 B | `src/nw4c/lyt_Pane__FindMaterialByName.cpp` | `game` | `_ZN2nw3lyt4Pane18FindMaterialByNameEPKcb` | Deleted stale `inline Pane::GetMaterial()`, `GetMaterial(u32)`, `GetMaterialNum()` stubs. |
| `func_001cd8a0` | 100 B | `src/nw4c/lyt_Pane__UnbindAnimation.cpp` | `middleware` | `_ZN2nw3lyt4Pane15UnbindAnimationEPNS0_13AnimTransformEb` | Deleted stale `inline Pane::GetMaterial()`, `GetMaterial(u32)`, `GetMaterialNum()` stubs. |

## 4. Non-`game` Profiled Third-Party New Units (15 Total: `sdk`: 1, `middleware`: 14)

All **15 non-`game`-profiled new units** (`3,072 B`) live exclusively under genuine third-party directories (`src/hwr/`, `src/nw4c/`, `src/sdk/`); **0** non-`game` units exist under `src/game/` or `src/engine/` (revised accepted `src/nw4c/lyt_Pane__Animate.cpp` and `src/nw4c/lyt_Pane__UnbindAnimation.cpp` retain their pre-existing `middleware` profile):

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

## 5. Preserved `ORIGINAL BUG:` Comments (7 Distinct Comments Across 4 Functions)

- **Three unchecked `func_0017a818(...)` allocation sites in `func_001c2a34`:** `src/game/menu/main_menu_calendar_prepare.cpp` (3 comments).
- **Unchecked `func_0019d798(...)` heap-1 allocation site (`codex-c018-r2 F01`):** `func_00135f1c` (`src/engine/system/tagged_buffer_init.c`, 1 comment) dereferences `records[i].active` when `count > 0` without checking whether `func_0019d798` returned `NULL`.
- **Unchecked `func_0017a4e8(...)` lookup site:** `func_001dfcb0` (`src/game/training/training_item_category_step.c`, 1 comment) passes potentially null `page` to `func_0017a49c` / `r41279_item_category`.
- **32-bit wrap arithmetic without input bounds:** `func_00164efc` (`src/nw4c/snd/snd_MmlParser_ReadArg.cpp`, 2 comments: `ReadVar` unbounded 7-bit shift and `case 4` `(max - min + 1) * rand` 32-bit wrap when `min == -32768`, `max == 32767`, `rand == 32768`), expressed with defined `u32` intermediates.

## 6. Codegen-Shape Qualifications (`claude-c018` `F02`/`F03`)

- **`func_001a00a4` (`src/sdk/crt/crt_aeabi_errno_addr.c`):** `if (errno_address == 0) __schedule_barrier();` preserves the original ARMCC flag-setting `cmp` without runtime side effect (codegen-shape qualification).
- **`func_0010bef8` (`src/sdk/os/os_init_device_memory_arena.c`, `codex-c018-r2 F02` / `claude-c018-r2 F01`):** `struct PageInfo` is 4 B (`sizeof(PageInfo) == 4`, `sizeof(PageInfo[2]) == 8`). Declaring `struct PageInfo page[2]` and using `page[0]` preserves the original 24-byte stack frame's slot placement (`scalar` or `page[1]` retains the 24-byte frame size but alters stack-slot offsets; stack-slot placement qualification).

## 7. Discharged Held-Contract Residue Entries (8 Total)

Eight units historically held in `c010`/`c011` (`docs/rulings/2026-10-25-held-contract-residue.json`) are cleanly discharged without header edits: `func_00135f1c`, `func_00140c98`, `func_001472a4`, `func_00170e58`, `func_00183758`, `func_001af258`, `func_001d2f90`, `func_001d9ca0`.

## 8. `config/names.json` Additions (`3` `[INFERENCE]` Symbols, `0` Collisions)

- `_ZN2nw3lyt8Material7AnimateEv` (`0x001cfdd8`, 76 B): `src/nw4c/lyt_Material__Animate.cpp`.
- `_ZN2nw3lyt4Pane11AnimateSelfEj` (`0x001cd384`, 184 B): `src/nw4c/lyt_Pane__AnimateSelf.cpp`.
- `_ZNK2nw3snd8internal8BankFile13InfoBlockBody13GetInstrumentEi` (`0x001f44bc`, 68 B): `src/nw4c/snd/snd_bank_file_get_instrument.cpp` (matches `include/nw/snd/snd_BankFile.h:40`).

## 9. Third-Party License & Provenance Notes (`THIRD_PARTY.md`)

Five new NW4C C++ files (`lyt_Material__Animate.cpp`, `lyt_Pane__AnimateSelf.cpp`, `gfx_SceneNode__CreateCallbacks.cpp`, `snd_MmlParser_ReadArg.cpp`, `snd_bank_file_get_instrument.cpp`) and the three revised accepted `lyt_Pane__*.cpp` files retain `SPDX-License-Identifier: GPL-3.0-only` notices citing pinned `ctrdecomp/NintendoWare4Ctr` commit `15ddb5632db5a6f0d2f46e3827fc78df468684bd`, `src/nw4c/LICENSE.txt`, and `THIRD_PARTY.md`.
