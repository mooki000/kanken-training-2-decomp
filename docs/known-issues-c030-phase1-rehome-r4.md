# Known Issues — `c030-phase1-rehome-r4`

## Scope & Summary

`c030-phase1-rehome-r4` is a pure **Phase 1 semantic rehoming + naming** revision of `c030-phase1-rehome-r3` on top of finalized **Seq 27 (`c029-deliv-b-v20-r15`, `62dfa127c`)** under the already-live **`armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`** models (**ZERO code byte edits**, **ZERO header edits**, **ZERO model transition**).

- **Verbatim `git mv` R100 moves (`src/game/`, `src/engine/`, `src/sdk/` only):** **`72`** C++ units (**`73`** review-required functions), all preserved byte-for-byte with identical compiler profiles (`game`: `59`, `sdk`: `7`, `middleware`: `6`) and preserved `author` metadata.
- **`config/names.json` (`+46` `[INFERENCE]` descriptive function names):** Every newly added name maps uniquely to a function moved in this checkpoint, cites its destination path, carries an explicit `[INFERENCE]` label, and introduces zero symbol collisions.
- **Phase 2 credit:** `+0` functions / `+0 B` (unchanged `3,093 / 4,545` `68.05%`, `400,080 / 1,120,082 B` `35.72%`).

## Revisions From `c030-phase1-rehome-r3` (Addressing `codex-c030-r3-a` & `codex-c030-r3-b`)

1. **Reverted `func_00108f94` (`src/wave16/func_00108f94.cpp`)** and removed `GraphicsResourcePool_CreateTargets` from `config/names.json` because its header (`include/game/graphics_resources.h`) uses explicit dispatch tables (`codex-c030-r3-b F01`) and nested forced-inline helpers (`codex-c030-r3-a F01`, `codex-c030-r3-b F02`).
2. **Renamed `func_001b54ec` move destination and alias** to `src/game/common/character_panel_set_controls_enabled.cpp` and `CharacterPanel_SetControlsEnabled` matching its `CharacterPanel` 27-slot receiver contract (`codex-c030-r3-b F03`).

## Documented ARMCC Compiler Extensions (`docs/rulings/2026-10-17-armcc-extensions.md`, `11` distinct moved functions)

All `11` functions below carry verbatim code from prior finalized checkpoints; each permitted ARMCC extension use is disclosed here and requires a `QUALIFIED` review row per `docs/rulings/2026-10-17-armcc-extensions.md`:

### 1. Direct `__forceinline` (`6` moved functions)
- `func_0010b628` (`src/sdk/misc/ac_initialize.cpp`): direct `__forceinline`
- `func_0010c33c` (`src/sdk/misc/ndm_suspend_default_daemons.cpp`): direct `__forceinline`
- `func_00148304` (`src/sdk/snd/ndsp_worker_thread_dtor.cpp`): direct `__forceinline`
- `func_00164b34` (`src/engine/layout/pane_index_list_ctor.cpp`): direct `__forceinline`
- `func_00179724` (`src/game/common/character_panel_enable_controls.cpp`): direct `__forceinline`
- `func_001b54ec` (`src/game/common/character_panel_set_controls_enabled.cpp`): direct `__forceinline`

### 2. Header `__forceinline` helpers invoked by moved functions (`3` moved functions)
- `func_00101714` (`src/sdk/apt/apt_init_screen_capture_permission.cpp`): calls `ctrIpcTransportFailure` (`static __forceinline` in `include/ctr/ipc.h`)
- `func_00148304` (`src/sdk/snd/ndsp_worker_thread_dtor.cpp`): invokes `__forceinline` `ThreadHandle::~ThreadHandle()` (`include/game/service_workers.h`; also listed under direct `__forceinline` above and emitted `__svc(0x23)` below)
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

- **Within the `72` moved units (`73` required functions):** `0` `branchnop`, `0` `inline_nop`, `0` `inline_insn`, `0` `R1`, `0` `L1`, `0` `U1`.
- **Unchanged inherited full-ledger model uses outside the moved units:** The complete builds retain the unchanged Seq 27 `v20` + `L1` model actions (`21` U1 actions + `21` own-unwind companions, `45` removed-helper records, and `1` literal rebinding), none belonging to any moved unit.

## Caller-Contract Audit Note (`tools/argcheck.py`)

- Whole-ledger `tools/argcheck.py` exits `2` due solely to inherited outside-scope C warnings (`57` flagged functions / `99` issue entries, none in the `73` required functions), `2` unchanged unparsed C units (`src/checkpoint10/func_00190c1c.c`, `src/checkpoint15/recon-small/category_variadic.c`), and unparsed C++ units (`923`).
- One inherited flagged callee (`func_0019d6c4`) has a call-site warning at `0x0010c08c` inside moved `func_0010c06c` (`src/sdk/misc/cfg_get_config_checked.cpp`): `r2` is written locally for the result-status test and overwritten by `func_0019d6c4` before any read; both C declarations agree on the 2-argument signature.

## Preserved `ORIGINAL BUG:` Comments (`5` moved files, verbatim from prior finalized checkpoints)

- `src/engine/audio/audio_manager_is_channel_active.cpp`: `/* ORIGINAL BUG: non-sentinel channel values are not range-checked before`
- `src/engine/graphics/renderer_pool_shutdown.cpp`: `/* ORIGINAL BUG: shutdown is unconditional even if the second client is null. */`
- `src/engine/layout/text_resources_release.cpp`: `/* ORIGINAL BUG: a nonpositive count discards any remaining allocations without releasing them. */`
- `src/game/common/top_bg_apply_state.cpp`: `/* ORIGINAL BUG: the table pointer is used without a null check. */`
- `src/sdk/fs/fs_path_iterator_next.cpp`: `/* ORIGINAL BUG: only slash-terminated components receive the length check. */`
