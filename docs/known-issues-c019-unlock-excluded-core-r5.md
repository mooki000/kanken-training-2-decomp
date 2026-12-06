# Known Issues — `c019-unlock-excluded-core-r5`

## Scope & Remediation Summary (`c019-unlock-excluded-core-r4` → `r5`)

- **Scope:** **25** newly matched Phase 2 functions totaling **14,092 B** (`+1.2581%` of `1,120,082 B` `.text`), plus **1** zero-credit companion helper unit (`src/models/func_001e6df8/item_page_limit.c`), **33** updated existing accepted callers/HWR/R1 units (`30` pure C, `3` C++: `src/models/func_001e0afc/training_initialize_grouped_reset.cpp`, `src/models2/counted_resources/func_001e5d38.cpp`, and `src/wave8/func_00167860.cpp`), and **19** orthogonal headers (**17** modified existing + **2** new: `include/game/sound_base_state.h`, `include/game/widget_slots.h`), under **`armlink5-inline-branchnop-v6` + `anonymous-string-records-v1`** (zero linker-model transition relative to seq 18).
- **Language split (25 new credited functions):** **20 pure-C units** (`13,036 B`, incl. `6,720 B` `func_0010e888` and `9` unified PUX HWR 2.0.1 units `4,068 B`) and **5 C++ units** (`1,056 B`), plus 1 pure-C companion helper (`item_page_limit.c`, 0 credit).
- **Complete remediation of `codex-c019-r4` findings (`F102` & `F103`):**
  - **`codex-c019-r4 F102` (`func_001e0afc` unchecked `data_0023ecf4` → `TU924_page_count` dereference):** Added the mandatory `ORIGINAL BUG:` comment in reopened R1 caller `src/models/func_001e0afc/training_initialize_grouped_reset.cpp` documenting that `data_0023ecf4` (initialized via the nothrow tagged allocator in `func_00210964`) is passed unconditionally to `TU924_page_count` (which dereferences `set->count` without a null check; `func_0019efd0` above checks only queue state). Verified all 33 `removed_review_callers`: every `data_0023ecf4` / `func_0017a4e8` / `func_0017a49c` caller (`func_00169018`, `func_001ddde4`, `func_001dfcb0`, `func_001e0afc`) now carries an explicit `ORIGINAL BUG:` comment; `func_00174454(11, 0)` on line 52 of `training_initialize_grouped_reset.cpp` returns `&bss_00280af0.transforms[11][0]` (non-null), and `union L041InitializeControls` aliases `list`/`animation`/`input` so `if (screen->controls.list)` null-checks all three.
  - **`codex-c019-r4 F103` (`argcheck.py` baseline vs checkpoint scope):** Whole-ledger `tools/argcheck.py` produces **0** flagged functions among the **86** review-required functions and **0** new/changed `(function, kind, registers, site)` tuples relative to finalized Seq 18 (`accept/c018-zero-header-mega-harvest-r8/matches.json`). Only two inherited flagged callees have call sites inside the 86 review-required functions: `func_00192afc` at `0x00115398` (`func_00115354`, r2 flag-setting scratch) and `func_00215ec4` (`__cxa_guard_release`) at the 8 reopened R1 guard-release sites (`func_00167284`, `func_0016e270`, `func_001819f4`, `func_00185bfc`, `func_00185d1c`, `func_001916e8`, `func_001b48c8`, `func_001eade0`). All other 55 flagged callees are unchanged pre-existing Seq 1–18 accepted functions outside this checkpoint's 86 review-required functions (recorded as conservative inherited baseline qualifications).
- **Prior remediations retained from `r1`–`r4`:**
  - `codex-c019-r3 F101`: Added `ORIGINAL BUG:` comment in `src/models2/training_visibility/func_00169018.c` for unchecked `func_0017a4e8` → `func_0017a49c`.
  - `codex-c019-r2 F01` & `F02`: Reconciled `src/hwr/hwr_clear_bounds_cache.c` (`func_00157f90`) onto unified `bss_004e1e04.scratch.bounds_cache[i].max_y = 0`, retiring overlapping `bss_004e1dfc`/`ChannelResetEntry`; added `ORIGINAL BUG:` comment in `src/engine/layout/widget_slot_set_position.c`.
  - `codex-c019 F01`–`F06` & `claude-c019 F01`–`F04`: `struct W11IndexRecord` (`include/game/hwr_candidates.h`) and `secondary_records[32]` at `+0x1080` in `struct HwrScratchBuffer` (`include/game/hwr_runtime.h`; data extent ends at `0x004e3196`, 2 B struct-tail padding gives `sizeof(HwrScratchBuffer) == 0x1394`); `func_00110f1c` typed `void(void *, void *)`; `struct W8EntryList` completely retired with `func_001730ec_removed.c` and `func_001e5d38.cpp` migrated onto `ItemPageSet`; typed `GraphicsTransferCommand.final` union; typed `CfgServiceDescriptor data_00220b5c`; `ORIGINAL BUG:` on `func_00115354`; repeated-index note on `func_0012d7cc`; call-site `[INFERENCE]` on `func_001e6df8`.
- **Pre-staging exclusions retained:** `collection_screen_clear_all.c`, `w24_collection_screen_dtor.cpp`, `collection_state_reset.cpp`, `gfx_RenderContext_SetModelMatrixForSkeletalModel.cpp`, `snd_buffered_stream_seek.cpp`, and `snd_StreamSoundLoader_ReadTrackInfo.cpp` remain deferred for dedicated destructor/NW4C migration passes.
- **ELF & static hygiene across all 26 new/companion + 33 modified units:** `0` `_ZTV`/`_ZTI`/`_ZTS` definitions, `0` `__asm`, `0` `offsetof`, `0` backward pointer arithmetic, `0` overlapping global aliases (retiring `bss_004e1dfc`, `bss_004e2e8a`, and `bss_004e3004` into one unified `bss_004e1e04` object), `0` new `inline_nop` sites, `0` new `branchnop` sites, `0` new `L1` anonymous string pools. (Pre-existing `reinterpret_cast` uses in unchanged-code reopened C++ caller `src/models/func_001e0afc/training_initialize_grouped_reset.cpp` were accepted at Seq 11 and untouched except for the `ORIGINAL BUG:` comment.)

## 1. Structural Contract Improvements

1. **Unified PUX HWR 2.0.1 state (`include/game/hwr_runtime.h`, `hwr_image.h`, `hwr_candidates.h`):** Replaced fragmented `union HwrWorkspace` views with one contiguous `struct HwrWorkspace`, unified `struct RecognitionState` (`HwrPackedPoint`) and `struct RecognitionCandidate`, and unified the entire `bss_004e1e04..0x004e3196` scratch block (`struct HwrScratchBuffer` with `bounds_cache[528]`, `grid_lut`, `secondary_records[32]` at `+0x1080`, `secondary_list` at `+0x1200`, and `align[195]` at `+0x120c`) — retiring overlapping `bss_004e1dfc` (`hwr_clear_bounds_cache.c`), `bss_004e2e8a`, and `bss_004e3004`.
2. **Unified `ItemPageSet` (`include/game/item_entries.h`):** Completely retired `SelectionAction` and `W8EntryList`, migrating `question_session_dispatch_builder.c`, `wave8/func_00167860.cpp`, `func_001730ec_removed.c`, and `func_001e5d38.cpp` onto canonical `struct ItemPageSet *`.
3. **Typed `NotificationGradeSummary` (`include/game/notification.h`):** Named the 12 16-byte per-grade summary slots (`grade_summaries[12]`) replacing opaque `reserved61d8[0xc0]` so `func_00190e44` (`user_save_reset_payload.c`) initializes them cast-free.
4. **Typed `GraphicsTransferCommand.final` union (`include/game/graphics_state.h`) & `CfgServiceDescriptor` (`include/game/service_clients.h`):** Eliminated strict-aliasing pointer punning on `command.final` and integer-to-pointer casting on `data_00220b5c`.
5. **Canonical `nw::snd::FxReverb` (`include/nw/snd/snd_FxReverb.h`, `src/nw4c/snd/snd_FxReverb_ctor.cpp`):** Reconciled `FxReverb::Param` (`m_Coloration`, `m_IsEnableSurround`) and matched `FxReverb::FxReverb()` (`0x001d2790`), agreeing cleanly with the sole accepted `FxReverb` vtable provider `src/checkpoint10/collect-r2/func_001d273c.cpp` (`FxReverb::Finalize()`).

## 2. Documented ARMCC Extensions (Direct & Inline-Wrapper Sites)

Per `docs/rulings/2026-10-17-armcc-extensions.md`, all **3 new units** (plus updated existing `archive_queue_wait_idle.c` and `apt_ipc_00050040_get_applet_man_info.c`) using documented ARMCC extensions are listed below:

| Function | Source | Profile | Extensions (Direct / Wrapper) | Purpose |
|---|---|---|---|---|
| `func_00110f1c` | `src/engine/archive/archive_queue_thread_main.c` | `game` | `svcSleepThread` (`__svc(0x0a)`) + two `__nop()` hint words | Archive worker thread wait loop; identical `__nop()` qualification to accepted `src/engine/archive/archive_queue_wait_idle.c`. |
| `func_00115354` | `src/sdk/apt/apt_get_applet_man_info.c` | `sdk` | `__current_pc()` | Passes caller PC to CTR-SDK fatal handler `func_00192afc` on failed `GetAppletManInfo`. |
| `func_001d57e4` | `src/nw4c/snd/snd_voice_state_init.c` | `middleware` | `__schedule_barrier()` | Codegen-shape qualification preserving ARMCC's initialization store schedule for NW4C voice state fields. |

## 3. Linker-Model Rewrites & Helper Reuse (`2` New `inline_insn` Units: `1` New Removed-Callee R1 Caller + `1` Catalogued-Callee `inline_insn` Unit)

- **New-unit rewrites (`25` new functions):** `0` new `inline_nop` sites, `0` new `branchnop` sites, `0` new `L1` string-record pools. (Full checkpoint receipts retain inherited seq 18 `branchnop`, `inline_nop`, and `L1` pool counts; because `revised_headers` is non-empty, `accept.py` also conservatively includes `32` inherited removed-callee R1 callers alongside new `func_001e6df8` — of which `func_001730ec`, `func_001e5d38`, `func_00169018`, and `func_001e0afc` are revised in this checkpoint, leaving `28` unchanged reopened R1 callers — for `33` total `removed_review_callers` and `86` total review-required functions.)
- **New `inline_insn` sites (`2` new units, `5` sites total):**
  - **`func_001e6df8` (`src/game/common/item_page_set_populate.c`, 328 B, `game`):** `1` removed-callee R1 `inline_insn` site via candidate-only companion helper `src/models/func_001e6df8/item_page_limit.c` (`set_item_page_limit`, 0 separate credit, marked `[INFERENCE]` at both declaration and call site).
  - **`func_0014dae0` (`src/hwr/hwr_terminate_engine.c`, 56 B, `middleware`):** `4` catalogued-callee `inline_insn` sites targeting catalogued return-zero function `0x001c7a1c` (no removed-callee companion helper; identity marked `[INFERENCE]`).

## 4. C++ Units (5 New + 3 Revised Accepted = 8 Touched C++ Units, Unchecked by C-Only `interfaces.py` & `argcheck.py`)

All **5 new C++ units** (`1,056 B`) and **3 revised accepted C++ units** (`src/wave8/func_00167860.cpp`, `src/models2/counted_resources/func_001e5d38.cpp`, `src/models/func_001e0afc/training_initialize_grouped_reset.cpp`) define zero `_ZTV`/`_ZTI`/`_ZTS` symbols:

| Function | Size | Source | Profile | Exported Symbol | Notes |
|---|---:|---|---|---|---|
| `func_0015e5d4` | 28 B | `src/engine/layout/display_surface_set_rotation.cpp` | `game` | `func_0015e5d4` | Discharges held-contract residue; matches `include/game/screen.h:461` (`DisplaySurface *`). |
| `func_00151b90` | 360 B | `src/nw4c/snd/aux_delay_set_param.cpp` | `middleware` | `func_00151b90` | NW4C/NDSP aux delay parameter configuration on canonical `AuxEffectState` + local `DelayParams`. |
| `func_001d2790` | 356 B | `src/nw4c/snd/snd_FxReverb_ctor.cpp` | `middleware` | `_ZN2nw3snd8FxReverbC1Ev` (alias `C2Ev`) | Authentic `nw::snd::FxReverb::FxReverb()`; GPL-3.0-only notice retained. |
| `func_0012d7cc` | 140 B | `src/sdk/fs/fs_verify_mount_entries.cpp` | `game` | `func_0012d7cc` | CTR-SDK mount entry verifier using canonical `ServiceResetState` & `MountEntryRecord`; repeated-index behavior explicitly noted. |
| `func_001216b8` | 172 B | `src/sdk/misc/cfg_acquire_i_session.cpp` | `middleware` | `func_001216b8` | CTR-SDK `cfg:i` session acquisition with RAII `CfgInitIScope` and typed `data_00220b5c.name`; matches `include/game/service_clients.h`. |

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

## 6. Preserved `ORIGINAL BUG:` Comments (2 New + 7 in Modified Units)

- **New units (`2` comments across `2` units):**
  - `src/hwr/hwr_build_grid_lookup_tables.c` (`func_00158b64`): final Y histogram smoothing element uses `hy[127] + hy[127]` instead of `hy[127] + hy[126]`.
  - `src/sdk/apt/apt_get_applet_man_info.c` (`func_00115354`): if `func_00123538` returns a negative transport error from which `func_00192afc` returns without halting, the four uninitialized stack locals are still copied to non-null outputs.
- **Modified existing units (`7` comments across `6` units):** `src/hwr/hwr_find_char_table_index.c` (1), `src/hwr/hwr_rank_stroke_candidates.c` (2), `src/wave8/func_00167860.cpp` (1, unchecked `func_00193110` entry-array allocation), `src/engine/layout/widget_slot_set_position.c` (1, unchecked `slot->object` dereference), `src/models2/training_visibility/func_00169018.c` (1, unchecked `func_0017a4e8` → `func_0017a49c` dereference per `codex-c019-r3 F101`), and `src/models/func_001e0afc/training_initialize_grouped_reset.cpp` (1, unchecked `data_0023ecf4` → `TU924_page_count` dereference per `codex-c019-r4 F102`).

## 7. Discharged Held-Contract Residue Entries (`4` Total)

Four held-contract residue units (`docs/rulings/2026-10-25-held-contract-residue.json`) are cleanly discharged onto canonical headers: `func_00141c74` (`scheduler_tick_suspend.c`), `func_001f1750` / `func_001f17a8` (`archive.h` stream-info addon slots), and `func_0015e5d4` (`display_surface_set_rotation.cpp`, `text_renderer.h` `SurfaceTextState` fields).

## 8. `config/names.json` Additions (`4` `[INFERENCE]` Symbols, `0` Collisions)

- `_ZN2nw3snd8FxReverbC1Ev` (`0x001d2790`, function): complete constructor `nw::snd::FxReverb::FxReverb()`.
- `_ZN2nw3snd8FxReverbC2Ev` (`0x001d2790`, function): base-subobject constructor alias at same entry.
- `_ZN2nw3snd8FxReverb19s_DefaultFilterSizeE` (`0x004b32b4`, data): static default filter-size table.
- `_ZTVN2nw3snd8FxReverbE` (`0x00224574`, data): external vtable reference stored by `FxReverb::FxReverb()`.

## 9. Third-Party License & Provenance Notes (`THIRD_PARTY.md`)

`src/nw4c/snd/snd_FxReverb_ctor.cpp` and `include/nw/snd/snd_FxReverb.h` / `snd_SoundArchive.h` retain `SPDX-License-Identifier: GPL-3.0-only` attribution citing pinned `ctrdecomp/NintendoWare4Ctr` commit `15ddb5632db5a6f0d2f46e3827fc78df468684bd`, `src/nw4c/LICENSE.txt`, and `THIRD_PARTY.md`.
