# Subsystem evidence citations

Stable citation anchors referenced by [`docs/SUBSYSTEMS.md`](SUBSYSTEMS.md) and [`docs/subsystems/`](subsystems/). All observations come from accepted repository files (`config/`, `src/`, `include/`, `accept/`) and static analysis of the verified `orig/code.bin` (SHA-256 `a367b5dcd65e3924c93cf3fbaee5d4d40f9c5205d1287912784a974d5e405361`) and RomFS directory listing. No raw ROM bytes or original disassembly are reproduced.

## Executable layout {#executable-layout}

- Segment layout and SHA-256 hashes: [`config/title.json`](../config/title.json), [`config/catalogue.json`](../config/catalogue.json) (`segments`), and [`tools/image.py`](../tools/image.py) (`bss` starts at `data.address + data.size = 0x243908`, size `0x29F9E4` -> `0x4E32EC`).
- SDK tags pinned in `config/title.json`:
  - `[SDK+NINTENDO:CTR_SDK-11_5_2_200_none]`
  - `[SDK+NINTENDO:Firmware-02_52_00]`
  - `[SDK+NINTENDO:NW4C_3_7_5_lyt1]`
  - `[SDK+NINTENDO:NW4C_3_7_5_snd]`
  - `[SDK+NINTENDO:NW4C_3_7_5_fnt1]`
  - `[SDK+PUX:HWR_2_0_1]`
- Catalogue counts (`config/catalogue.json`, denominator v16 / history v13): 4,744 total entries (`4,545` creditable `function`, `97` `library`, `37` `assembly`, `25` `multi_entry`, `22` `runtime`, `18` `veneer`).

## Boot, frame loop & scene dispatch {#boot-and-scenes}

- **Entry point (`0x100000`):** `config/catalogue.json` entry `0x100000` (32 B, `noreturn`); REA Ghidra 12.2 static call graph resolves startup calls into `[0x100024, 0x101714)` and `0x19EDBC`.
- **Main frame loop (`0x13DB7C`, `[INFERENCE] AppMainUpdate`):** REA Ghidra 12.2 analysis shows state machine dispatching `state == 100` -> `0x141CD8` (`[INFERENCE] AppBootInit`), `state == 101` -> 2-screen fade curtain update calling accepted `func_0018271c` and `func_001826fc` (`src/engine/layout/display_set_pane_visible.c`) followed by indirect call through `*(data_0023ee9c + 0x14)`, `state == 102` -> fade-out & shutdown into `state == 900`, tail-calling `0x1415EC`.
- **Staged boot initializer (`0x141CD8`, `[INFERENCE] AppBootInit`):** REA analysis confirms font/common archive requests (`func_00145928(1, 4)`, `func_001458b8(1, 5)`, `func_00181a4c(1, 0, 0, 3, 0x80)`), `HomeNixSign` / `HomeNixSign_InOut` layout strings (`0x1457A8`, `0x1457B4`), and top/bottom curtain setup.
- **21-scene static initializer (`0x203810`, `[INFERENCE] SceneSingletons_StaticInit`):** Cached Ghidra decompilation (`tools/decompile.py func_00203810`) constructs 21 global objects in `.bss` (`bss_0028d9a4` through `bss_0028ff10`) and registers their destructors with `__aeabi_atexit` (`func_00164ebc`).
- **42-slot scene callback table (`0x23EEC0`, `data_0023eec0`):** All 42 entries are accepted matched C++ wrappers in `src/wave16/func_001db*.cpp` (rehomed in checkpoint `r001-scene-dispatch` to `src/engine/scene/`): slots `0..20` call `scene[i]->vtable->slot02(scene[i])`, slots `21..41` call `scene[i]->vtable->slot05(scene[i])`.
- **Scene selector (`0x176DC8`):** Accepted `func_00176dc8` selects `index < 21` from `data_0023ee9c.callbacks` (table at `0x23EEC0`), sets `data_0023ee9c.index` and clears `pending`. REA `xrefs(0x176dc8)` witnesses exactly 21 call sites — one inside each scene's `slot05` finalizer (`0x1616F0` through `0x1ED86C`).
- **Scene cleanup helpers:** Accepted `func_00177084` (clears 8 layers on displays 3 and 4 via `func_00196230`), `func_00176df4` (resets 8 layers via `func_00196144`), `func_00176e24` (`src/large/func_00176e24.c`, releases scene component pools), and `func_00181b58` (writes `bss_0028c1f0.selection4c`).

## Heap & memory management {#memory}

- **`func_0019dc20` (`[INFERENCE] HeapManager_Free`):** Accepted in `src/checkpoint12/intake-r29/final_func_0019dc20/func_0019dc20.c` (`include/game/heap_manager.h`); routes frees across `bss_004952f0` extra/range bounds (`bss_00495930`, `bss_00495990`, `bss_004959f0`) into `func_00193a6c` (`nn::fnd::ExpHeapBase`-style free).
- **`nw::ut::HeapBase` / `nw::ut::FrameHeap`:** Named in `config/names.json` (`0x13F06C`, `0x13F110`, `0x1467E8`, etc.), headers in `include/nw/ut/`.

## Archive manager & RomFS {#archive-and-romfs}

- **17-archive pointer table (`0x23FD84`, `data_0023fd84`):** REA `search_strings` + `read_bytes(0x23fd50, 192)` witnesses 17 contiguous pointers to UTF-16LE `rom:/arc*Dat.bin` strings in `.rodata` (`0x229624`–`0x2298F0`), preceded at `0x23FD80` by a pointer to an embedded `darc` archive at `0x23FDE8`.
- **Async archive load queue (`0x1900AC`, `[INFERENCE] Archive_ProcessQueue`):** REA analysis witnesses direct indexing of `data_0023fd84[archive_id]` for request types 2 (TOC load) and 3 (entry-range slice load via `func_0018269c` offset lookup and `func_001851f0` cache slot lookup).
- **Accepted archive accessors:** `func_0018269c`, `func_001851f0`, `func_001971a0` (`src/engine/archive/archive_get_entry_data.c`, `include/game/resource_tables.h`); font-sheet loaders `func_00145928` and `func_001458b8` (`src/checkpoint10/`, requesting archive `1` = `arcAppCmnDat.bin`); `func_00181aac` (`src/wave9/func_00181aac.c`); dictionary parameter loaders `func_001772dc`/`func_001774e0` (archive `15` = `arcJitenPrmDat.bin`); kanji font-image loaders `func_0017771c`/`func_001757dc` (archive `14` = `arcFontImgDat.bin`).
- **Kanji `ECD` image decompression (`0x176C6C`):** REA decompilation witnesses `'E','C','D'` magic check on archive `0x0E` (`arcFontImgDat.bin`) entries, calling `func_00192c20` when compressed and uploading textures for Scenes 11, 12, 15, and 16 (`xrefs(0x176c6c)` = `0x16177C`, `0x1B8C78`, `0x1BC610`, `0x1E0C7C`).

## CTR-SDK 11.5.2 {#ctr-sdk}

- `config/matches.json` holds `192` units under the `sdk` compiler profile (`142` in `src/sdk/` + `src/sdk2/`, plus scattered units in intake waves) and `165` units including `include/nn/*`, `include/ctr/*`, or `include/GLES2/*`.
- Confirmed SDK witnesses include `func_00192bd8` (recursive TLS-checked mutex lock using `ctrGetThreadLocalStorage()` + critical section `func_00136630`, `src/sdk/func_00192bd8.c`), `nn::nstd::ARMv6::MemCpy` (`0x18E764`), `nn::math::MTX34Copy` (`0x195334`), IPC/SVC wrappers (`include/ctr/ipc.h`, `include/ctr/svc.h`, `include/ctr/cp15.h`).

## NintendoWare for CTR 3.7.5 {#nw4c}

- `config/names.json` records 207+ verified `nw::` symbols across `nw::snd` (80), `nw::lyt` (56), `nw::gfx` (31), `nw::font` (25), `nw::ut`/`nw::os`/`nw::io` (14), `nw::anim` (1).
- Proven upstream GPL/zlib provenance is tracked in `THIRD_PARTY.md`, `src/nw4c/FACTS-HEADER-GAPS.json`, and `src/nw4c/FACTS-KHRONOS.json`.
- Observed vtable runs in `.rodata` (`0x223D34`–`0x224E70`): `ResFontBase` (`0x223D34`, `0x223DF4`), `ResourceAccessor`/`ArcResourceAccessor` (`0x2240E4`, `0x22412C`, `0x224150`), `AnimTransformBasic` (`0x224108`), `Pane`/`Window`/`Picture`/`TextBox`/`Bounding` (`0x224190`, `0x224288`, `0x224310`, `0x224390`, `0x224418`), `Layout` (`0x22421C`, `0x224248`, `0x224E48`, `0x224E70`), `MemorySoundArchive::MemoryFileStream` (`0x2247B4`), `RectDrawer` (`0x224C00`).
- `nw::ut::internal::RuntimeTypeInfo` static initializers cluster in `[0x2052F0, 0x215AC4)` (e.g., root `data_00243814` in `src/checkpoint10/func_0020e344.cpp`).

## PUX HWR 2.0.1 {#pux-hwr}

- SDK tag `[SDK+PUX:HWR_2_0_1]` (`config/title.json`).
- Shared domain headers: `include/game/hwr_runtime.h`, `include/game/hwr_candidates.h`, `include/game/hwr_image.h`, `include/game/hwr_resource.h`.
- Candidate workspaces in `.bss`: `bss_004de5cc` (`HwrCandidateStorage`, 32×16 `RecognitionEntry` rows, published by accepted `func_0014db18`), `bss_004dffd0` / `bss_004e3004` (`W11CandidateList`), `bss_004e2e8a` (`W11IndexRecord[]`).
- 20 accepted units currently reference HWR headers/globals across `src/wave4`, `wave10`, `wave11`, `wave17`, `wave20`, `large`, `sdk2`, `checkpoint11`, `checkpoint12`, `checkpoint14` (`candidate_ranking.c`, `image_activation.cpp`).

## Audio {#audio}

- RomFS audio assets: `orig/romfs/audio/KanKenSound.bcsar`, `KanKenSound.csid`, and 20 `.bcstm` streams (`BGM01`–`BGM07`, 13 `CV*` voice clips).
- `0x13DEC8` (`[INFERENCE] Audio_InitSoundArchive`): REA analysis witnesses literal string `0x218F6C` (`"rom:/audio/KanKenSound.bcsar"`) and 21 initialization callees.
- DSP/resource lock wrappers: accepted `func_00182210` / `func_00182204` (`src/wave13/`) acquire/release `data_00242b0c` (`ResourceServiceState.lock_storage`).
- 80 named `nw::snd` functions in `config/names.json`, plus 223+ accepted game/middleware audio units referencing `include/game/{audio,sound}_*.h` and `include/nw/snd/*`.

## Graphics, shaders & layout UI {#graphics-and-layout}

- Shader paths witnessed by REA `search_strings`: `rom:/shader.shbin` (`0x10471C`, referenced at `0x1044A0`) and five/six `rom:/shader/{nnfont,nwfont,nwlyt}_*.shbin` paths (`0x22991C`–`0x229A54`).
- `HomeNixSign_NW4C.bclim` (`0x240038`) and `HomeNixSign` / `HomeNixSign_InOut` layout bindings in `0x141CD8`.
- Accepted display/pane helpers: `func_001826fc` (pane visibility flag bit 0), `func_00195a08` (slot flag bit 1 set/clear/toggle), `func_0017a9a0` (display object type query), `func_0017a968` (named animation/state lookup), `func_0015e948` (linked display activation), `func_00181520` (archive layout binding via `func_001971a0`).
- 1,944 ASCII layout/pane descriptor strings in `code.bin` prefixed by mode (`Cmn_`, `Krn_`, `Qst_`, `Knt_`, `Mnu_`, `Rec_`, `Abi_`, `Usr_`, `Myk_`, `Jtn_`, `Rnk_`, `Ttl_`, `Fnc_`), populated into global descriptor tables by accepted static initializers in `[0x202CA8, 0x215AC4)` (`src/large/func_00205380.cpp`, `src/large/func_00206afc.cpp`, `src/large/func_002095c0.cpp`, `src/wave10/func_00207274.cpp`, `src/solo/func_002073fc.cpp`, etc.).

## Game modes & 21 scenes {#game-modes}

- 21 scene singletons `bss_0028d9a4`–`bss_0028ff10` (`func_00203810`), vtables `0x223518`–`0x223934`, all sharing the `SceneBase` virtual layout (`slot0` destructor, `slot2` Enter/Update, `slot3` Prepare/Step, `slot4` Run/Draw, `slot5` Finalize/Exit calling `func_00176dc8`, optional `slot6` mode handler).
- Domain header links witnessed on accepted scene units: `training_screen.h` (Scenes 11, 15), `drawing_screen.h` & `character_panel.h` (Scene 16), `menu_controller.h` (Scenes 7, 9), `category_progress.h` & `mode_dispatch.h` (Scene 13), `playback_screen.h` (Scenes 1, 10, 17), `item_pages.h` (Scene 12), `random.h` (Scene 19).
- Kanji `ECD` font-image loader `0x176C6C` is called exclusively by Scenes 11, 12, 15, and 16.
