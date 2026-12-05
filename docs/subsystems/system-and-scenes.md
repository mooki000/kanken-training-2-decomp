# System, boot & scene dispatch

Covers startup (`0x100000`), the main application frame loop (`0x13DB7C`), staged initialization (`0x141CD8`), the 21-scene dispatcher (`0x176DC8` / `0x23EEC0`), global memory/heap routing (`0x19DC20`), and C++ static initializers (`[0x1F563C, 0x2175F4)`). Citations: [`docs/SUBSYSTEM_CITATIONS.md`](../SUBSYSTEM_CITATIONS.md#boot-and-scenes).

## Boot and frame lifecycle

1. **Entry (`0x100000`)** initializes the CTR-SDK runtime environment and invokes C++ static initializers. Among them, `func_00203810` (`[INFERENCE] SceneSingletons_StaticInit`) constructs all 21 global `SceneBase` objects in `.bss` (`bss_0028d9a4`–`bss_0028ff10`) and registers their destructors via `__aeabi_atexit` (`func_00164ebc`).
2. **Main frame update (`0x13DB7C`, `[INFERENCE] AppMainUpdate`)** dispatches on a top-level integer state word:
   - `100`: runs `0x141CD8` (`[INFERENCE] AppBootInit`), which mounts common font/UI resources (`arcAppCmnDat.bin`, archive ID 1), initializes `HomeNixSign` / `HomeNixSign_InOut` layouts, and configures the two screen fade curtains.
   - `101`: steady-state loop. Advances top and bottom screen fade curtains (`func_0018271c` alpha, `func_001826fc` visibility), then invokes the active scene callback pointer stored at `data_0023ee9c + 0x14`.
   - `102`: fade-out and shutdown into state `900`.
   - Every frame exits through tail-call `0x1415EC`.

## 21-scene dispatcher

- **`data_0023ee9c` (`[INFERENCE] g_scene_dispatch`):** holds the active scene callback pointer, current scene index (`0..20`), pending flag, and reference to the callback table at `0x23EEC0`.
- **`data_0023eec0` (`[INFERENCE] g_scene_callback_table`, 42 slots):**
  - Slots `0..20` (`0x23EEC0`–`0x23EF10`): per-scene Enter/Update wrappers invoking `scene[i]->vtable->slot02(scene[i])`.
  - Slots `21..41` (`0x23EF14`–`0x23EF64`): per-scene Exit/Finalize wrappers invoking `scene[i]->vtable->slot05(scene[i])`.
  - All 42 wrappers are accepted matching C++ units (first readability rehoming target: `src/engine/scene/`).
- **`func_00176dc8(int index)` (`[INFERENCE] Scene_Select`):** selects `data_0023ee9c.callbacks[index]` for `index < 21` (retaining an `ORIGINAL BUG:` upper-bound-only signed check). Called by exactly 21 sites — one in each scene's `slot05` finalizer.
- **Layer & component teardown helpers:** `func_00177084` (`[INFERENCE] Scene_ClearDisplayLayers`), `func_00176df4` (`[INFERENCE] Scene_ResetDisplayLayers`), `func_00176e24` (`src/large/func_00176e24.c`), and `func_00181b58` (`[INFERENCE] Scene_SetScreenSelection`).

## Heap & arena routing

- `func_0019dc20` (`[INFERENCE] HeapManager_Free`, accepted) inspects address bounds in `bss_004952f0` across `extra[0..1]` and `ranges[0..]` (`bss_00495930`, `bss_00495990`, `bss_004959f0`) and dispatches to `func_00193a6c` (`nn::fnd::ExpHeapBase`-style allocator free).
- `func_001852f4` forwards allocations through `func_001852f8`; `func_0019ffa4` is `operator new(size_t, const void*)` (`_ZnwjPKv`).

## Target source folder

`src/engine/system/` (boot, main loop, memory/heaps, scheduler, static initializers) and `src/engine/scene/` (scene dispatcher, 42 callbacks, transitions, notifications, deferred callbacks).
