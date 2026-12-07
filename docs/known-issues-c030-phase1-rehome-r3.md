# Known Issues — `c030-phase1-rehome-r3`

## Scope & Summary

`c030-phase1-rehome-r3` is a pure **Phase 1 semantic rehoming + naming** revision of `c030-phase1-rehome` / `c030-phase1-rehome-r2` on top of finalized **Seq 27 (`c029-deliv-b-v20-r15`, `62dfa127c`)** under the already-live **`armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`** models (**ZERO code byte edits**, **ZERO header edits**, **ZERO model transition**).

- **Verbatim `git mv` R100 moves (`src/game/`, `src/engine/`, `src/sdk/` only):** **`73`** units (**`74`** review-required functions; **`0`** C + **`73`** C++), all preserved byte-for-byte with identical compiler profiles (`game`: `60`, `middleware`: `6`, `sdk`: `7`) and preserved `author` metadata.
- **`config/names.json` (`+47` `[INFERENCE]` descriptive function names):** Every newly added name maps uniquely to a function moved in this checkpoint, cites its destination path, carries an explicit `[INFERENCE]` label, and introduces zero symbol collisions.
- **Phase 2 credit:** `+0` functions / `+0 B` (unchanged `3,093 / 4,545` `68.05%`, `400,080 / 1,120,082 B` `35.72%`).

## Revisions From `c030-phase1-rehome-r2` (Addressing `codex-c030-r2-a` & `codex-c030-r2-b`)

1. **Reverted all `82` `src/nw4c/` moves (`88` functions) and removed their `44` added `config/names.json` entries** back to their Seq 27 paths so every reopened legacy C-vs-NW4C-C++ shadow-type/union/naming conflict (`codex-c030-r2-a F01-F05/F08-F09`, `codex-c030-r2-b F01-F03/F05`) is held out for dedicated native NW4C type reconciliation rather than mixed into a pure verbatim-rehome checkpoint.
2. **Renamed `func_0015e3f4` move destination and alias** to `src/engine/layout/display_pane_link_set_color.cpp` and `DisplayPaneLink_SetColor` citing `DisplayPaneLink::pane` (`nw::lyt::TextBox *`) instead of retired `DisplaySurface::text` (`codex-c030-r2-a F07`, `codex-c030-r2-b F06`).
3. **Completed and corrected the ARMCC extension inventory** below (`codex-c030-r2-a F06`, `codex-c030-r2-b F04/F07`): added `func_00101714` (`ctrIpcTransportFailure`, `static __forceinline` in `include/ctr/ipc.h`), noted `GraphicsDescription` / `ThreadHandle` / `ScopedKernelHandle` header `__forceinline` helpers accurately, corrected `func_00148304` to `ThreadHandle::~ThreadHandle()` (`include/game/service_workers.h`), and fixed the `ORIGINAL BUG:` count heading.

## Documented ARMCC Compiler Extensions (`docs/rulings/2026-10-17-armcc-extensions.md`, `12` distinct moved functions)

All `12` functions below carry verbatim code from prior finalized checkpoints; each permitted ARMCC extension use is disclosed here and requires a `QUALIFIED` review row per `docs/rulings/2026-10-17-armcc-extensions.md`:

### 1. Direct `__forceinline` (`7` moved functions)
- `func_00108f94` (`src/engine/graphics/graphics_resource_pool_create_targets.cpp`): direct `__forceinline`
- `func_0010b628` (`src/sdk/misc/ac_initialize.cpp`): direct `__forceinline`
- `func_0010c33c` (`src/sdk/misc/ndm_suspend_default_daemons.cpp`): direct `__forceinline`
- `func_00148304` (`src/sdk/snd/ndsp_worker_thread_dtor.cpp`): direct `__forceinline`
- `func_00164b34` (`src/engine/layout/pane_index_list_ctor.cpp`): direct `__forceinline`
- `func_00179724` (`src/game/common/character_panel_enable_controls.cpp`): direct `__forceinline`
- `func_001b54ec` (`src/game/common/widget_controller_set_enabled.cpp`): direct `__forceinline`

### 2. Header `__forceinline` helpers invoked by moved functions (`4` moved functions)
- `func_00101714` (`src/sdk/apt/apt_init_screen_capture_permission.cpp`): calls `ctrIpcTransportFailure` (`static __forceinline` in `include/ctr/ipc.h`)
- `func_00108f94` (`src/engine/graphics/graphics_resource_pool_create_targets.cpp`): invokes `__forceinline` `GraphicsDescription` constructor (`include/game/graphics_resources.h`; also listed under direct `__forceinline` above)
- `func_00148304` (`src/sdk/snd/ndsp_worker_thread_dtor.cpp`): invokes `__forceinline` `ThreadHandle::~ThreadHandle()` (`include/game/service_workers.h`; also listed under direct `__forceinline` and emitted `__svc(0x23)` below)
- `func_001c58d0` (`src/sdk/snd/ndsp_dual_handle_dtor.cpp`): invokes `__forceinline` `ScopedKernelHandle::~ScopedKernelHandle()` (`include/game/kernel_owners.h`; also listed under emitted `__svc(0x23)` below)

### 3. Direct `__current_pc` (`2` moved functions)
- `func_0010c06c` (`src/sdk/misc/cfg_get_config_checked.cpp`): direct `__current_pc()`
- `func_00192a7c` (`src/sdk/fs/fs_get_user_session.cpp`): direct `__current_pc()`

### 4. Emitted `__svc(0x23)` via `svcCloseHandle` (`include/ctr/svc.h`) (`3` moved functions)
- `func_0010b804` (`src/sdk/misc/ac_finalize.cpp`): emits `1` `SVC 0x23` (`svcCloseHandle`)
- `func_00148304` (`src/sdk/snd/ndsp_worker_thread_dtor.cpp`): emits `2` `SVC 0x23` sites via `ThreadHandle::~ThreadHandle()` (`include/game/service_workers.h`)
- `func_001c58d0` (`src/sdk/snd/ndsp_dual_handle_dtor.cpp`): emits `2` `SVC 0x23` sites via `ScopedKernelHandle::~ScopedKernelHandle()` (`include/game/kernel_owners.h`)

*(Zero moved functions emit CP15 TLS instructions.)*

## Linker & Literal Model Scope (`armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`)

- **Within the `73` moved units (`74` required functions):** `0` `branchnop`, `0` `inline_nop`, `0` `inline_insn`, `0` `R1`, `0` `L1`, `0` `U1`.
- **Unchanged inherited full-ledger model uses outside the moved units:** The complete builds retain the unchanged Seq 27 `v20` + `L1` model actions (`21` U1 actions + `21` own-unwind companions, `45` removed-helper records, and `1` literal rebinding), none belonging to any moved unit.

## Caller-Contract Audit Note (`tools/argcheck.py`)

- Whole-ledger `tools/argcheck.py` exits `2` due solely to inherited outside-scope C warnings (`57` flagged functions / `99` issue entries, none in the `74` required functions), `2` unchanged unparsed C units (`src/checkpoint10/func_00190c1c.c`, `src/checkpoint15/recon-small/category_variadic.c`), and unparsed C++ units (`923`).
- One inherited flagged callee (`func_0019d6c4`) has a call-site warning at `0x0010c08c` inside moved `func_0010c06c` (`src/sdk/misc/cfg_get_config_checked.cpp`): `r2` is written locally for the result-status test and overwritten by `func_0019d6c4` before any read; both C declarations agree on the 2-argument signature.

## Preserved `ORIGINAL BUG:` Comments (`5` moved files, verbatim from prior finalized checkpoints)

- `src/engine/audio/audio_manager_is_channel_active.cpp`: `/* ORIGINAL BUG: non-sentinel channel values are not range-checked before`
- `src/engine/graphics/renderer_pool_shutdown.cpp`: `/* ORIGINAL BUG: shutdown is unconditional even if the second client is null. */`
- `src/engine/layout/text_resources_release.cpp`: `/* ORIGINAL BUG: a nonpositive count discards any remaining allocations without releasing them. */`
- `src/game/common/top_bg_apply_state.cpp`: `/* ORIGINAL BUG: the table pointer is used without a null check. */`
- `src/sdk/fs/fs_path_iterator_next.cpp`: `/* ORIGINAL BUG: only slash-terminated components receive the length check. */`
