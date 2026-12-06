# Known Issues — `c019-unlock-excluded-core`

## Scope & Verified Summary

- **Scope:** **25** newly matched Phase 2 functions totaling **14,092 B** (`+1.2581%` of `1,120,082 B` `.text`), plus **1** zero-credit companion helper unit (`src/models/func_001e6df8/item_page_limit.c`), **27** updated existing accepted callers/HWR units, and **19** orthogonal headers (**17** modified existing + **2** new: `include/game/sound_base_state.h`, `include/game/widget_slots.h`), under **`armlink5-inline-branchnop-v6` + `anonymous-string-records-v1`** (zero linker-model transition relative to seq 18).
- **Language split (25 new credited functions):** **20 pure-C units** (`13,036 B`, incl. `6,720 B` `func_0010e888` and `9` unified PUX HWR 2.0.1 units `4,068 B`) and **5 C++ units** (`1,056 B`), plus 1 pure-C companion helper (`item_page_limit.c`, 0 credit). Among the 27 modified existing callers, 26 are pure C and 1 is C++ (`src/wave8/func_00167860.cpp`).
- **Pre-staging exclusions applied cleanly:** Six additional units from the broader `unlock-excluded-40kb` bundle were deliberately excluded from this checkpoint so they can be handled in dedicated migration passes: `collection_screen_clear_all.c` (`func_001e958c`) and `w24_collection_screen_dtor.cpp` (`func_001e9f70`, plus `collection_state_reset.cpp` `func_001e9ea4` and `collection_screen.h`/`control_triplet.h`) pending natural C++ destructor rewriting without `offsetof`/backward pointer arithmetic; `gfx_RenderContext_SetModelMatrixForSkeletalModel.cpp` (`func_001308a0`) pending reconciliation of legacy `src/checkpoint10/func_001306c8.c` `struct RenderContext`; `snd_buffered_stream_seek.cpp` (`func_001d3e90`) pending unified retirement of `FileStreamView` alongside `ForwardedFileStream`; and `snd_StreamSoundLoader_ReadTrackInfo.cpp` (`func_001d6954`) pending canonical `StreamSoundLoader` header reconciliation.
- **ELF & static hygiene across all 26 new/companion + 27 modified units:** `0` `_ZTV`/`_ZTI`/`_ZTS` definitions, `0` `__asm`, `0` `offsetof`, `0` `reinterpret_cast`, `0` backward pointer arithmetic, `0` overlapping global aliases (and eliminates the pre-existing `bss_004e2e8a`/`bss_004e3004` overlap in `include/game/hwr_candidates.h`), `0` new `inline_nop` sites, `0` new `branchnop` sites, `0` new `L1` anonymous string pools.

## 1. Structural Contract Improvements

1. **Unified PUX HWR 2.0.1 state (`include/game/hwr_runtime.h`, `hwr_image.h`, `hwr_candidates.h`):** Replaced fragmented `union HwrWorkspace` views with one contiguous `struct HwrWorkspace`, unified `struct RecognitionState` (`HwrPackedPoint`) and `struct RecognitionCandidate`, and unified the contiguous `bss_004e1e04..0x004e3196` scratch block (`struct HwrScratchBuffer`) — eliminating all HWR shadow-struct casts and pre-existing overlapping global declarations in `hwr_candidates.h`.
2. **Unified `ItemPageSet` (`include/game/item_entries.h`):** Migrated `src/game/common/question_session_dispatch_builder.c` (shadow `SelectionAction`) and `src/wave8/func_00167860.cpp` (shadow `W8EntryList`) onto canonical `struct ItemPageSet *` without touching `include/game/item_pages.h`.
3. **Typed `NotificationGradeSummary` (`include/game/notification.h`):** Named the 12 16-byte per-grade summary slots (`grade_summaries[12]`) replacing opaque `reserved61d8[0xc0]` so `func_00190e44` (`user_save_reset_payload.c`) initializes them cast-free.
4. **Canonical `nw::snd::FxReverb` (`include/nw/snd/snd_FxReverb.h`, `src/nw4c/snd/snd_FxReverb_ctor.cpp`):** Reconciled `FxReverb::Param` (`m_Coloration`, `m_IsEnableSurround`) and matched `FxReverb::FxReverb()` (`0x001d2790`), agreeing cleanly with the sole accepted `FxReverb` vtable provider `src/checkpoint10/collect-r2/func_001d273c.cpp` (`FxReverb::Finalize()`).

## 2. Documented ARMCC Extensions (Direct & Inline-Wrapper Sites)

Per `docs/rulings/2026-10-17-armcc-extensions.md`, all **3 new units** (plus updated existing `archive_queue_wait_idle.c` and `apt_ipc_00050040_get_applet_man_info.c`) using documented ARMCC extensions are listed below:

| Function | Source | Profile | Extensions (Direct / Wrapper) | Purpose |
|---|---|---|---|---|
| `func_00110f1c` | `src/engine/archive/archive_queue_thread_main.c` | `game` | `svcSleepThread` (`__svc(0x0a)`) + two `__nop()` hint words | Archive worker thread wait loop; identical `__nop()` qualification to accepted `src/engine/archive/archive_queue_wait_idle.c`. |
| `func_00115354` | `src/sdk/apt/apt_get_applet_man_info.c` | `sdk` | `__current_pc()` | Passes caller PC to CTR-SDK fatal handler `func_00192afc` on failed `GetAppletManInfo`. |
| `func_001d57e4` | `src/nw4c/snd/snd_voice_state_init.c` | `middleware` | `__schedule_barrier()` | Preserves ARMCC initialization schedule for NW4C voice state fields. |

## 3. Linker-Model Rewrites & Helper Reuse (`2` New `inline_insn` Units: `1` New Removed-Callee R1 Caller + `1` Catalogued-Callee `inline_insn` Unit)

- **New-unit rewrites (`25` new functions):** `0` new `inline_nop` sites, `0` new `branchnop` sites, `0` new `L1` string-record pools. (Full checkpoint receipts retain inherited seq 18 `branchnop`, `inline_nop`, and `L1` pool counts; because `revised_headers` is non-empty, `accept.py` also conservatively includes `32` unchanged inherited removed-callee R1 callers alongside new `func_001e6df8` for `33` total `removed_review_callers`.)
- **New `inline_insn` sites (`2` new units, `5` sites total):**
  - **`func_001e6df8` (`src/game/common/item_page_set_populate.c`, 328 B, `game`):** `1` removed-callee R1 `inline_insn` site via candidate-only companion helper `src/models/func_001e6df8/item_page_limit.c` (`set_item_page_limit`, 0 separate credit, marked `[INFERENCE]`).
  - **`func_0014dae0` (`src/hwr/hwr_terminate_engine.c`, 56 B, `middleware`):** `4` catalogued-callee `inline_insn` sites targeting catalogued return-zero function `0x001c7a1c` (no removed-callee companion helper).

## 4. C++ Units (5 New + 1 Revised Accepted = 6 Touched C++ Units, Unchecked by C-Only `interfaces.py` & `argcheck.py`)

All **5 new C++ units** (`1,056 B`) and **1 revised accepted C++ unit** (`src/wave8/func_00167860.cpp`) define zero `_ZTV`/`_ZTI`/`_ZTS` symbols:

| Function | Size | Source | Profile | Exported Symbol | Notes |
|---|---:|---|---|---|---|
| `func_0015e5d4` | 28 B | `src/engine/layout/display_surface_set_rotation.cpp` | `game` | `func_0015e5d4` | Discharges held-contract residue; matches `include/game/screen.h:461` (`DisplaySurface *`). |
| `func_00151b90` | 360 B | `src/nw4c/snd/aux_delay_set_param.cpp` | `middleware` | `func_00151b90` | NW4C/NDSP aux delay parameter configuration on canonical `AuxEffectState` + local `DelayParams`. |
| `func_001d2790` | 356 B | `src/nw4c/snd/snd_FxReverb_ctor.cpp` | `middleware` | `_ZN2nw3snd8FxReverbC1Ev` (alias `C2Ev`) | Authentic `nw::snd::FxReverb::FxReverb()`; GPL-3.0-only notice retained. |
| `func_0012d7cc` | 140 B | `src/sdk/fs/fs_verify_mount_entries.cpp` | `game` | `func_0012d7cc` | CTR-SDK mount entry verifier using canonical `ServiceResetState` & `MountEntryRecord`. |
| `func_001216b8` | 172 B | `src/sdk/misc/cfg_acquire_i_session.cpp` | `middleware` | `func_001216b8` | CTR-SDK `cfg:i` session acquisition with RAII `CfgInitIScope`; matches `include/game/service_clients.h`. |

## 5. Non-`game` Profiled Third-Party New Units (16 Total: `sdk`: 1, `middleware`: 15; `5,392 B`)

All **16 non-`game`-profiled new units** (`5,392 B`) live exclusively under genuine third-party directories (`src/hwr/`, `src/nw4c/`, `src/sdk/`); **0** non-`game` units exist under `src/game/` or `src/engine/`:

| Function | Size | Source | Profile | Third-Party Subsystem |
|---|---:|---|---|---|
| `func_0014a9dc` | 184 B | `src/hwr/hwr_apply_charset_flags.c` | `middleware` | PUX HWR 2.0.1 |
| `func_00158b64` | 964 B | `src/hwr/hwr_build_grid_lookup_tables.c` | `middleware` | PUX HWR 2.0.1 |
| `func_0015c5b4` | 384 B | `src/hwr/hwr_check_stroke_intersection.c` | `middleware` | PUX HWR 2.0.1 |
| `func_00157fe8` | 268 B | `src/hwr/hwr_compact_segment_nodes.c` | `middleware` | PUX HWR 2.0.1 |
| `func_0015d1b8` | 912 B | `src/hwr/hwr_extract_template_features.c` | `middleware` | PUX HWR 2.0.1 |
| `func_0017d8a8` | 312 B | `src/hwr/hwr_pack_stroke_features.c` | `middleware` | PUX HWR 2.0.1 |
| `func_0015b07c` | 580 B | `src/hwr/hwr_prune_short_segments.c` | `middleware` | PUX HWR 2.0.1 |
| `func_0015c734` | 408 B | `src/hwr/hwr_score_bucket_candidates.c` | `middleware` | PUX HWR 2.0.1 |
| `func_0014dae0` | 56 B | `src/hwr/hwr_terminate_engine.c` | `middleware` | PUX HWR 2.0.1 |
| `func_00151b90` | 360 B | `src/nw4c/snd/aux_delay_set_param.cpp` | `middleware` | NintendoWare4Ctr (`nw::snd`) |
| `func_001d2790` | 356 B | `src/nw4c/snd/snd_FxReverb_ctor.cpp` | `middleware` | NintendoWare4Ctr (`nw::snd`) |
| `func_001f17a8` | 88 B | `src/nw4c/snd/snd_sound_archive_read_stream_ext_info.c` | `middleware` | NintendoWare4Ctr (`nw::snd`) |
| `func_001f1750` | 88 B | `src/nw4c/snd/snd_sound_archive_read_stream_info.c` | `middleware` | NintendoWare4Ctr (`nw::snd`) |
| `func_001d57e4` | 128 B | `src/nw4c/snd/snd_voice_state_init.c` | `middleware` | NintendoWare4Ctr (`nw::snd`) |
| `func_00115354` | 132 B | `src/sdk/apt/apt_get_applet_man_info.c` | `sdk` | CTR-SDK (`nn::apt`) |
| `func_001216b8` | 172 B | `src/sdk/misc/cfg_acquire_i_session.cpp` | `middleware` | CTR-SDK (`nn::cfg`) |

## 6. Preserved `ORIGINAL BUG:` Comments (1 New + 4 Retained in Modified Units)

- **New unit (`1` comment):** `src/hwr/hwr_build_grid_lookup_tables.c` (`func_00158b64`): final Y histogram smoothing element uses `hy[127] + hy[127]` instead of `hy[127] + hy[126]`.
- **Modified existing units (`4` comments across `3` units):** `src/hwr/hwr_find_char_table_index.c` (1), `src/hwr/hwr_rank_stroke_candidates.c` (2), `src/wave8/func_00167860.cpp` (1, unchecked `func_00193110` entry-array allocation).

## 7. Discharged Held-Contract Residue Entries (`4` Total)

Four held-contract residue units (`docs/rulings/2026-10-25-held-contract-residue.json`) are cleanly discharged onto canonical headers: `func_00141c74` (`scheduler_tick_suspend.c`), `func_001f1750` / `func_001f17a8` (`archive.h` stream-info addon slots), and `func_0015e5d4` (`display_surface_set_rotation.cpp`, `text_renderer.h` `SurfaceTextState` fields).

## 8. `config/names.json` Additions (`4` `[INFERENCE]` Symbols, `0` Collisions)

- `_ZN2nw3snd8FxReverbC1Ev` (`0x001d2790`, function): complete constructor `nw::snd::FxReverb::FxReverb()`.
- `_ZN2nw3snd8FxReverbC2Ev` (`0x001d2790`, function): base-subobject constructor alias at same entry.
- `_ZN2nw3snd8FxReverb19s_DefaultFilterSizeE` (`0x004b32b4`, data): static default filter-size table.
- `_ZTVN2nw3snd8FxReverbE` (`0x00224574`, data): external vtable reference stored by `FxReverb::FxReverb()`.

## 9. Third-Party License & Provenance Notes (`THIRD_PARTY.md`)

`src/nw4c/snd/snd_FxReverb_ctor.cpp` and `include/nw/snd/snd_FxReverb.h` / `snd_SoundArchive.h` retain `SPDX-License-Identifier: GPL-3.0-only` attribution citing pinned `ctrdecomp/NintendoWare4Ctr` commit `15ddb5632db5a6f0d2f46e3827fc78df468684bd`, `src/nw4c/LICENSE.txt`, and `THIRD_PARTY.md`.
