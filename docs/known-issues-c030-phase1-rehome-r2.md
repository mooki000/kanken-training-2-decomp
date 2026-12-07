# Known Issues — `c030-phase1-rehome-r2`

## Scope & Summary

`c030-phase1-rehome-r2` is a pure **Phase 1 semantic rehoming + naming** revision of `c030-phase1-rehome` on top of finalized **Seq 27 (`c029-deliv-b-v20-r15`, `62dfa127c`)** under the already-live **`armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`** models (**ZERO code byte edits**, **ZERO header edits**, **ZERO model transition**).

- **Verbatim `git mv` R100 moves:** **`155`** units (**`162`** review-required functions; **`38`** C + **`117`** C++), all preserved byte-for-byte with identical compiler profiles (`game`: `115`, `middleware`: `25`, `sdk`: `15`) and preserved `author` metadata.
- **`config/names.json` (`+91` `[INFERENCE]` descriptive function names):** Every newly added name maps uniquely to a function moved in this checkpoint, cites its destination path, carries an explicit `[INFERENCE]` label, and introduces zero symbol collisions.
- **Phase 2 credit:** `+0` functions / `+0 B` (unchanged `3,093 / 4,545` `68.05%`, `400,080 / 1,120,082 B` `35.72%`).

## Revisions From `c030-phase1-rehome` (Addressing `codex-c030-a` & `codex-c030-b`)

1. **Reverted `7` units (`9` functions) to their Seq 27 paths** so pre-existing inherited type/header/dead-case conflicts and overclaimed identities stay out of this pure verbatim-rehome checkpoint (tracked for later reconciliation):
   - `func_001d4174` (`src/wave8/func_001d4174.c`, pre-existing `archive_runtime.h` vs `sound_loader.h` C-linkage conflict — `codex-c030-a F01`).
   - `func_0014a380`, `func_0014a394`, `func_0014a3c4` (`src/checkpoint12/intake-r32/archive_player_counts/func_0014a380.cpp`, pre-existing `archive.h` player/file layout conflict & conflicting reader names — `codex-c030-b F03`; removed their 3 added `names.json` entries).
   - `func_001f2e3c` (`src/wave12/func_001f2e3c.c`, overclaimed full `StreamSoundInfo` reader identity — `codex-c030-b F04`; removed its added `names.json` entry).
   - `func_0016a158` (`src/wave7/func_0016a158.c`, pre-existing `AudioEnvelope.decay` vs `CurveAdshr::m_Hold` field naming conflict — `codex-c030-b F05` / `codex-c030-a F05`).
   - `func_0014f114` (`src/checkpoint11/intake-r7/nf176/func_0014f114.cpp`, unreachable `STOP` switch case — `codex-c030-a F04`; removed its added `names.json` entry).
   - `func_00190450` (`src/wave20/func_00190450.cpp`, overclaimed `PrepareToStartLibraryApplet` identity & inaccurate evidence — `codex-c030-a F02` / `codex-c030-b F07`; removed its added `names.json` entry).
   - `func_0010c4f4` (`src/wave12/func_0010c4f4.cpp`, unsupported `DispStringBuffer` identity — `codex-c030-a F02`; removed its added `names.json` entry).
2. **Renamed `func_001f15e0` move destination** to `src/engine/layout/formatted_text_get_capacity.cpp` (matching the body and `FormattedText_GetCapacity` alias — `codex-c030-b F06`).
3. **Corrected `config/names.json` entries on kept units (`codex-c030-a F02`, `codex-c030-b F02/F06`):**
   - `func_0014fe14`: replaced `nw_snd_Util_CalcDecibelRatio` with `nw_snd_Util_CalcLpfFreq` and factual 80..16000 Hz cutoff lookup evidence.
   - `func_00214138`, `func_001c5354`, `func_0015e830`, `func_0015f5e4`, `func_001f15e0`: corrected evidence text to match the exact array-construction call, slash-terminated length-check behavior, current `DisplayPaneLink`/`ItemPage` types, and updated `formatted_text_get_capacity.cpp` path.
4. **Completed the ARMCC extension inventory and scoped the model-action counts** below (`codex-c030-a F03/F07`, `codex-c030-b F01`).

## Documented ARMCC Compiler Extensions (`docs/rulings/2026-10-17-armcc-extensions.md`, `14` distinct moved functions)

All `14` functions below carry verbatim code from prior finalized checkpoints; each permitted ARMCC extension use is disclosed here and requires a `QUALIFIED` review row per `docs/rulings/2026-10-17-armcc-extensions.md`:

### 1. Direct `__forceinline` (`10` moved functions)
- `func_00108f94` (`src/engine/graphics/graphics_resource_pool_create_targets.cpp`): direct `__forceinline`
- `func_0010b628` (`src/sdk/misc/ac_initialize.cpp`): direct `__forceinline`
- `func_0010c33c` (`src/sdk/misc/ndm_suspend_default_daemons.cpp`): direct `__forceinline`
- `func_00148304` (`src/sdk/snd/ndsp_worker_thread_dtor.cpp`): direct `__forceinline`
- `func_00150570` (`src/nw4c/snd/snd_aux_effect_bus_append.c`): direct `__forceinline`
- `func_00164b34` (`src/engine/layout/pane_index_list_ctor.cpp`): direct `__forceinline`
- `func_00179724` (`src/game/common/character_panel_enable_controls.cpp`): direct `__forceinline`
- `func_00191c94` (`src/nw4c/gfx/gfx_RenderContext_ResetMaterialHash.cpp`): direct `__forceinline`
- `func_001b54ec` (`src/game/common/widget_controller_set_enabled.cpp`): direct `__forceinline`
- `func_001d2fe8` (`src/nw4c/snd/snd_timed_counters_step_channels.c`): direct `__forceinline`

### 2. Direct `__current_pc` (`2` moved functions)
- `func_0010c06c` (`src/sdk/misc/cfg_get_config_checked.cpp`): direct `__current_pc()`
- `func_00192a7c` (`src/sdk/fs/fs_get_user_session.cpp`): direct `__current_pc()`

### 3. Emitted `__svc(0x23)` via `svcCloseHandle` (`include/ctr/svc.h`) / inline `ScopedKernelHandle::~ScopedKernelHandle()` (`include/game/kernel_owners.h`) (`3` moved functions)
- `func_0010b804` (`src/sdk/misc/ac_finalize.cpp`): emits `1` `SVC 0x23` (`svcCloseHandle`)
- `func_00148304` (`src/sdk/snd/ndsp_worker_thread_dtor.cpp`): emits `2` `SVC 0x23` sites via inline `ScopedKernelHandle::~ScopedKernelHandle()` (also listed under direct `__forceinline` above)
- `func_001c58d0` (`src/sdk/snd/ndsp_dual_handle_dtor.cpp`): emits `2` `SVC 0x23` sites via inline `ScopedKernelHandle::~ScopedKernelHandle()`

*(Zero moved functions emit CP15 TLS instructions.)*

## Linker & Literal Model Scope (`armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`)

- **Within the `155` moved units (`162` required functions):** `0` `inline_nop`, `0` `inline_insn`, `0` `R1`, `0` `L1`, `0` `U1`.
- **`branchnop` within the `155` moved units (`5` moved units):**
  - `src/nw4c/gfx/gfx_ResLookupTableSet_Cleanup.cpp` (`func_001c6a34`)
  - `src/nw4c/lyt/lyt_draw_command_state_prepare.c` (`func_001dacf8`)
  - `src/nw4c/snd/snd_SoundArchiveFileReader_GetItemFileId.c` (`func_00140a08`)
  - `src/nw4c/snd/snd_sound_instance_unlink_selection.c` (`func_001d2cf0`)
  - `src/nw4c/ut/ut_object_pool_push_back.c` (`func_00191144`)
- **Unchanged inherited full-ledger model uses outside the moved units:** The complete builds retain the unchanged Seq 27 `v20` + `L1` model actions (`21` U1 actions + `21` own-unwind companions, `45` removed-helper records, and `1` literal rebinding), none belonging to any moved unit.

## Caller-Contract Audit Note (`tools/argcheck.py`)

- Whole-ledger `tools/argcheck.py` exits `2` due solely to inherited outside-scope C warnings (`57` flagged functions / `99` issue entries, none in the `162` required functions), `2` unchanged unparsed C units (`src/checkpoint10/func_00190c1c.c`, `src/checkpoint15/recon-small/category_variadic.c`), and unparsed C++ units (`923`).
- One inherited flagged callee (`func_0019d6c4`) has a call-site warning at `0x0010c08c` inside moved `func_0010c06c` (`src/sdk/misc/cfg_get_config_checked.cpp`): `r2` is written locally for the result-status test and overwritten by `func_0019d6c4` before any read; both C declarations agree on the 2-argument signature.

## Preserved `ORIGINAL BUG:` Comments (`{len(orig_bugs)}` moved files, verbatim from prior finalized checkpoints)

- `src/engine/audio/audio_manager_is_channel_active.cpp`: `/* ORIGINAL BUG: non-sentinel channel values are not range-checked before`
- `src/engine/graphics/renderer_pool_shutdown.cpp`: `/* ORIGINAL BUG: shutdown is unconditional even if the second client is null. */`
- `src/engine/layout/text_resources_release.cpp`: `/* ORIGINAL BUG: a nonpositive count discards any remaining allocations without releasing them. */`
- `src/game/common/top_bg_apply_state.cpp`: `/* ORIGINAL BUG: the table pointer is used without a null check. */`
- `src/nw4c/font/font_CharStrmReader_ReadNextCharSJIS_UTF8.cpp`: `/* ORIGINAL BUG: continuation bytes, truncation and four-byte UTF-8 are not validated. */`
- `src/nw4c/font/font_CharStrmReader_ReadNextCharUTF8_nn.cpp`: `/* ORIGINAL BUG: continuation bytes, truncation and four-byte UTF-8 are not validated. */`
- `src/nw4c/gfx/gfx_ResLookupTableSet_Cleanup.cpp`: `/* ORIGINAL BUG: a missing sampler dictionary with a nonzero count still`
- `src/nw4c/io/io_FilePosition_Skip.cpp`: `/* ORIGINAL BUG: unsigned addition wraps before the 64-bit clamp. */`
- `src/nw4c/snd/snd_SequenceSoundFileReader_Init.c`: `/* ORIGINAL BUG: valid file headers are assumed to contain both mandatory`
- `src/nw4c/snd/snd_SequenceSoundFile_GetOffsetByLabel.c`: `/* ORIGINAL BUG: a matching prefix is accepted without checking the record-name length. */`
- `src/nw4c/snd/snd_WaveSoundFileReader_ReadSoundInfo.c`: `/* ORIGINAL BUG: a failed sound-data lookup is not checked before its subsequent use. */`
- `src/sdk/fs/fs_path_iterator_next.cpp`: `/* ORIGINAL BUG: only slash-terminated components receive the length check. */`
