# Subsystem guide — 漢検トレーニング2 (Kanken Training 2)

This guide documents the recovered software architecture of **漢検トレーニング2** (`CTR-P-B2KJ`, Imagineer, 2017, Nintendo 3DS) for the readability phase directed in [`docs/rulings/2026-10-26-readability-then-100-and-port-direction.md`](rulings/2026-10-26-readability-then-100-and-port-direction.md). It describes architecture and evidence, not a new acceptance result; matching credit remains governed exclusively by `config/matches.json` and `accept/*/finalize.json`.

## Reading names, addresses and evidence

- Stable function identity is always its virtual address in `orig/code.bin` (`func_XXXXXXXX` in `config/matches.json` and `config/catalogue.json`).
- Human-readable and SDK/NW4C symbol names live in the address-keyed overlay [`config/names.json`](../config/names.json). Every entry carries its evidence string. Any name or role not directly witnessed by an SDK/NW4C symbol, embedded string, or public header is marked **`[INFERENCE]`**.
- Ranges use half-open notation `[start, end)`. Because ARMCC compiled with `--split_sections` and `armlink` interleaved sections across `.text`, **address spans below are anchor windows, not exclusive contiguous partitions** of `.text`. Subsystem membership is established by headers, vtables/RTTI, call graphs, string/archive witnesses, and compiler profiles rather than raw address slicing.
- Evidence links point to [`docs/SUBSYSTEM_CITATIONS.md`](SUBSYSTEM_CITATIONS.md).

## Loaded executable layout (`orig/code.bin`)

All code resides in a single flat executable (`orig/code.bin`, 1,327,104 B, no CRO modules):

| Segment | Virtual range (populated) | Mapped range (page-aligned) | Role |
|---|---|---|---|
| `.text` | `[0x00100000, 0x002175F4)` | `[0x00100000, 0x00218000)` | ARM + ~71 Thumb functions (`4,545` creditable + `199` non-C catalogued entries); static C++ initializers (`__sti__*`) cluster at the tail `[0x001F563C, 0x002175F4)`. |
| `.rodata` | `[0x00218000, 0x002360B8)` | `[0x00218000, 0x00237000)` | Read-only strings (ASCII & UTF-16LE `rom:/` paths), C++ vtables (`0x223518`–`0x224E70`), lookup tables, shader/font descriptors. |
| `.data` | `[0x00237000, 0x00243908)` | `[0x00237000, 0x00244000)` | Initialized globals: scene dispatch state (`0x23EE9C`), 42-slot scene callback table (`0x23EEC0`), 17-archive pointer table (`0x23FD84`), embedded `darc` (`0x23FDE8`), `RuntimeTypeInfo` nodes. |
| `.bss` | `[0x00243908, 0x004E32EC)` | `0x29F9E4` B uninitialized | Zero-initialized runtime state: 21 scene singletons (`0x28D9A4`–`0x28FF10`), heap arenas (`0x4952F0`–`0x4959F0`), PUX HWR candidate workspaces (`0x4DE5CC`–`0x4E3004`), NW4C root lists. |

See [Executable layout](SUBSYSTEM_CITATIONS.md#executable-layout).

## Target semantic source tree (`src/`)

Accepted units originally landed in 37 intake-wave folders (`src/wave1`–`wave20`, `src/checkpoint10`–`16`, `src/pilot`, `src/retries`, `src/models*`, `src/large`, `src/solo`, `src/contracts`, `src/sdk2`). During the readability phase, units rehome via `tools/accept.py` `moves` into five top-level architecture trees:

| Folder | Layer | Contents |
|---|---|---|
| `src/sdk/` | CTR-SDK 11.5.2 | `os/`, `svc/`, `ipc/`, `fs/`, `gx/`, `hid/`, `snd/`, `apt/`, `fnd/`, `srv/`, `math/`, `nstd/`, `crt/` |
| `src/nw4c/` | NintendoWare for CTR 3.7.5 | `ut/`, `os/`, `io/`, `math/`, `gfx/`, `lyt/`, `font/`, `snd/`, `anim/` |
| `src/hwr/` | PUX HWR 2.0.1 | Handwriting recognition (stroke capture, feature/candidate ranking, pattern dictionaries) |
| `src/engine/` | Imagineer runtime & framework | `system/`, `archive/`, `graphics/`, `layout/`, `audio/`, `input/`, `scene/` |
| `src/game/` | Kanken Training 2 screens & logic | Mode modules grounded in the 21 scenes & 13 `arcApp*Dat.bin` packages (`title/`, `menu/`, `user/`, `training/`, `exam/`, `dictionary/`, `question/`, `ability/`, `record/`, `rank/`, `mykanken/`, `extra/`, `common/`, `unsorted/`) |

Progress is tracked mechanically by `tools/readability_report.py` (CI-safe, no ROM required).

## Subsystems and starting points

| Subsystem | Key anchors & entry points | Core structures / data | Detail page |
|---|---|---|---|
| System, boot & scene dispatch | Entry `0x100000`, `AppMainUpdate` (`0x13DB7C`), `AppBootInit` (`0x141CD8`), `Scene_Select` (`0x176DC8`), `SceneStaticInit` (`0x203810`), 42-slot table `0x23EEC0`, `HeapManager_Free` (`0x19DC20`) | `data_0023ee9c` (scene selector), `data_0023eec0` (42 callbacks), `bss_0028d9a4`–`bss_0028ff10` (21 scenes), `bss_004952f0` (heap arenas) | [System and scenes](subsystems/system-and-scenes.md) |
| Archive manager & RomFS | 17-archive pointer table `0x23FD84`, `Archive_ProcessQueue` (`0x1900AC`), `Archive_RequestLoadRange` (`0x181A4C`), `Archive_GetEntryData` (`0x1971A0`), `ECD` font-image loader (`0x176C6C`) | 17 `rom:/arc*Dat.bin` archives, embedded `darc` (`0x23FDE8`), `data_0024225c`/`data_00242264` offset & cache tables | [Archive and RomFS](subsystems/archive-and-romfs.md) |
| CTR-SDK 11.5.2 | `nn::os`, `nn::svc`, `nn::ipc`, `nn::fs`, `nn::gx`, `nn::hid`, `nn::ndsp`, `nn::apt`, `nn::fnd`, `nn::math`, `nn::nstd`; e.g., `nn::os::Mutex::Lock` (`0x192BD8`), `nn::nstd::ARMv6::MemCpy` (`0x18E764`), `nn::math::MTX34Copy` (`0x195334`) | `include/ctr/{svc,ipc,cp15}.h`, `include/nn/*`, `include/GLES2/*` | [CTR-SDK](subsystems/ctr-sdk.md) |
| NintendoWare for CTR 3.7.5 | `nw::ut`, `nw::gfx`, `nw::lyt`, `nw::font`, `nw::snd`, `nw::anim`; vtables `0x223D34`–`0x224E70`; `RuntimeTypeInfo` chain (`0x2052F0`–`0x215AC4`) | `include/nw/{ut,os,io,math,gfx,lyt,font,snd,anim}/*`, `src/nw4c/` | [NW4C middleware](subsystems/nw4c-middleware.md) |
| PUX HWR 2.0.1 | `Hwr_InitCandidateWorkspace` (`0x14DB18`), `0x14C360`, candidate ranking (`src/checkpoint14/candidate_ranking.c`), 20 matched units under `game`/`middleware` profiles | `bss_004de5cc` (`HwrCandidateStorage`), `bss_004dffd0`/`bss_004e3004` (`W11CandidateList`), `include/game/hwr_*.h` | [PUX HWR](subsystems/pux-hwr.md) |
| Audio | `Audio_InitSoundArchive` (`0x13DEC8` -> `rom:/audio/KanKenSound.bcsar`), `nw::snd` engine (`0x125460`–`0x1F48A0`), DSP lock/unlock (`0x182210`/`0x182204`), 20 `.bcstm` streams (`BGM01`–`07`, `CV*`) | `data_00242afc` / `data_00242b0c`, `include/game/{audio,sound}_*.h`, `include/nw/snd/*` | [Audio](subsystems/audio.md) |
| Graphics, shaders & layout UI | `rom:/shader.shbin` (`0x1044A0`), 6 `nwlyt`/`nwfont`/`nnfont` shaders (`0x22991C`–`0x229A54`), `DisplayObject` / `nw::lyt::Pane` helpers (`0x1826FC`, `0x18271C`, `0x195A08`, `0x17A9A0`, `0x181520`), `HomeNixSign` | `include/game/{screen,layout,render,font,text,glyph}*.h`, `1,944` prefixed layout descriptor strings | [Graphics and layout](subsystems/graphics-and-layout.md) |
| Kanken Training 2 game modes | 21 `SceneBase` singletons (`bss_0028d9a4`–`bss_0028ff10`), vtables `0x223518`–`0x223934`, 13 `arcApp*Dat.bin` mode packages + `arcSikenPrmDat` / `arcJitenPrmDat` / `arcFontImgDat` | `include/game/{training_screen,drawing_screen,choice_screen,playback_screen,menu_controller,category_progress,dictionary_variants,radar,date_time}.h` | [Game modes](subsystems/game-modes.md) |

## Overall execution model

1. **Startup (`0x100000` -> C++ static initializers):** `entry` initializes CTR-SDK runtime state, runs static initializers including `func_00203810` (which constructs all 21 global `SceneBase`-derived scene objects in `.bss` and registers their destructors) and the descriptor initializers in `[0x001F563C, 0x002175F4)` (populating layout/pane descriptors and `nw::ut::internal::RuntimeTypeInfo` nodes).
2. **Main frame loop (`0x13DB7C`, `[INFERENCE] AppMainUpdate`):** Driven by a top-level integer state machine (`state == 100` runs staged boot initializer `0x141CD8`; `state == 101` drives the active frame: top/bottom fade curtains via `func_0018271c`/`func_001826fc`, then invokes the active scene callback pointer at `data_0023ee9c + 0x14`; `state == 102` performs fade-out and shutdown into `state == 900`; every frame finishes via tail-call `0x1415EC`).
3. **21-scene dispatch (`0x23EE9C` / `0x23EEC0`):** `func_00176dc8(index)` selects scene `0..20`, installing its entry/update callback from `data_0023eec0[0..20]` (each invoking `scene[i]->vtable->slot02`). On transition/exit, the scene invokes its paired finalizer from `data_0023eec0[21..41]` (`scene[i]->vtable->slot05`), which clears display layers (`func_00177084` / `func_00176df4`), releases scene components (`func_00176e24`), and calls `func_00176dc8(next_index)`.
4. **Async RomFS archive pipeline (`0x23FD84` / `0x1900AC`):** Scenes request slices from the 17 registered `rom:/arc*Dat.bin` archives via `func_00181a4c` (`[INFERENCE] Archive_RequestLoadRange`), serviced by the async queue worker `0x1900AC`, indexed through `func_0018269c` / `func_001851f0` / `func_001971a0`.

## Evidence limits

- **Matching coverage:** As of finalized checkpoint `c016-r2` (seq 15), 2,832 of 4,545 creditable functions (27.74% of creditable bytes) are accepted C/C++; 1,713 remain documented residue ([`docs/RESIDUE-TABLE.md`](RESIDUE-TABLE.md)). Unmatched functions cited in subsystem docs are analyzed via Ghidra/REA static evidence and labeled `[INFERENCE]` where behavior or naming is inferred.
- **No original debug symbols:** `orig/code.bin` is stripped of DWARF/symbol tables. Real SDK/NW4C symbol spellings come from public GPL/zlib-compatible sources documented in `THIRD_PARTY.md` and `src/nw4c/FACTS-*.json`, verified against compiled bytes and vtable/RTTI geometry. Game-side names reflect observed strings, archive identifiers, and behavior.
- **Static analysis scope:** Architecture notes derive from accepted source, `config/catalogue.json`, `config/names.json`, and static Ghidra/REA analysis of `orig/code.bin` and RomFS paths. No emulator execution trace or runtime timing measurement is claimed.
