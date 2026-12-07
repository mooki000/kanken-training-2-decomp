# Known Issues — `c030-phase1-rehome`

## Scope & Summary

`c030-phase1-rehome` is a pure **Phase 1 semantic rehoming + naming** checkpoint on top of finalized **Seq 27 (`c029-deliv-b-v20-r15`, `62dfa127c`)** under the already-live **`armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`** models (**ZERO code byte edits**, **ZERO header edits**, **ZERO model transition**, **ZERO R1/L1/U1**, **ZERO `inline_nop`**, **ZERO empty loops**, **ZERO manual vtables**, **ZERO `reinterpret_cast`**, **ZERO `union`s**).

- **Verbatim `git mv` R100 moves:** **`162`** units (**`171`** review-required functions; **`41`** C + **`121`** C++), all preserved byte-for-byte with identical compiler profiles (`game`: `119`, `middleware`: `27`, `sdk`: `16`) and preserved `author` metadata.
- **Phase 1 readability advance:** semantic folders **`2,110 -> 2,272 / 3,026` (`69.73% -> 75.08%`)**, descriptive filenames **`2,186 -> 2,340+ / 3,026`**, named creditable functions **`972 -> 1070 / 4,545` (`21.39% -> 23.54%`)**.
- **`config/names.json` (`+98` `[INFERENCE]` descriptive function names):** Every newly added name maps to a function moved in this checkpoint, cites its destination path, carries an explicit `[INFERENCE]` label, and introduces zero symbol collisions.
- **Phase 2 credit:** `+0` functions / `+0 B` (unchanged `3,093 / 4,545` `68.05%`, `400,080 / 1,120,082 B` `35.72%`).

## Documented ARMCC Compiler Extensions (`docs/rulings/2026-10-17-armcc-extensions.md`, `10` files)

Zero files in this checkpoint emit `__svc` or CP15 TLS instructions. The following moved files use `__forceinline` verbatim from prior finalized checkpoints:

- `src/engine/graphics/graphics_resource_pool_create_targets.cpp`: `__forceinline`
- `src/engine/layout/pane_index_list_ctor.cpp`: `__forceinline`
- `src/game/common/character_panel_enable_controls.cpp`: `__forceinline`
- `src/game/common/widget_controller_set_enabled.cpp`: `__forceinline`
- `src/nw4c/gfx/gfx_RenderContext_ResetMaterialHash.cpp`: `__forceinline`
- `src/nw4c/snd/snd_aux_effect_bus_append.c`: `__forceinline`
- `src/nw4c/snd/snd_timed_counters_step_channels.c`: `__forceinline`
- `src/sdk/misc/ac_initialize.cpp`: `__forceinline`
- `src/sdk/misc/ndm_suspend_default_daemons.cpp`: `__forceinline`
- `src/sdk/snd/ndsp_worker_thread_dtor.cpp`: `__forceinline`

## Linker Rewrites (`armlink5-inline-branchnop-v20`)

- **`inline_nop` / `inline_insn` / `R1` / `L1` / `U1`:** `0`
- **`branchnop` (`5` moved units):** `src/nw4c/gfx/gfx_ResLookupTableSet_Cleanup.cpp` (func_001c6a34), `src/nw4c/lyt/lyt_draw_command_state_prepare.c` (func_001dacf8), `src/nw4c/snd/snd_SoundArchiveFileReader_GetItemFileId.c` (func_00140a08), `src/nw4c/snd/snd_sound_instance_unlink_selection.c` (func_001d2cf0), `src/nw4c/ut/ut_object_pool_push_back.c` (func_00191144)

## Preserved `ORIGINAL BUG:` Comments (`12` files, verbatim from prior finalized checkpoints)

- `src/engine/audio/audio_manager_is_channel_active.cpp`: /* ORIGINAL BUG: non-sentinel channel values are not range-checked before
- `src/engine/graphics/renderer_pool_shutdown.cpp`: /* ORIGINAL BUG: shutdown is unconditional even if the second client is null. */
- `src/engine/layout/text_resources_release.cpp`: /* ORIGINAL BUG: a nonpositive count discards any remaining allocations without releasing them. */
- `src/game/common/top_bg_apply_state.cpp`: /* ORIGINAL BUG: the table pointer is used without a null check. */
- `src/nw4c/font/font_CharStrmReader_ReadNextCharSJIS_UTF8.cpp`: /* ORIGINAL BUG: continuation bytes, truncation and four-byte UTF-8 are not validated. */
- `src/nw4c/font/font_CharStrmReader_ReadNextCharUTF8_nn.cpp`: /* ORIGINAL BUG: continuation bytes, truncation and four-byte UTF-8 are not validated. */
- `src/nw4c/gfx/gfx_ResLookupTableSet_Cleanup.cpp`: /* ORIGINAL BUG: a missing sampler dictionary with a nonzero count still
- `src/nw4c/io/io_FilePosition_Skip.cpp`: /* ORIGINAL BUG: unsigned addition wraps before the 64-bit clamp. */
- `src/nw4c/snd/snd_SequenceSoundFileReader_Init.c`: /* ORIGINAL BUG: valid file headers are assumed to contain both mandatory
- `src/nw4c/snd/snd_SequenceSoundFile_GetOffsetByLabel.c`: /* ORIGINAL BUG: a matching prefix is accepted without checking the record-name length. */
- `src/nw4c/snd/snd_WaveSoundFileReader_ReadSoundInfo.c`: /* ORIGINAL BUG: a failed sound-data lookup is not checked before its subsequent use. */
- `src/sdk/fs/fs_path_iterator_next.cpp`: /* ORIGINAL BUG: only slash-terminated components receive the length check. */

