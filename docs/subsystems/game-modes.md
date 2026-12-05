# Kanken Training 2 game modes & 21 scenes

Covers the 21 `SceneBase`-derived game scene singletons (`bss_0028d9a4`–`bss_0028ff10`) and their correspondence to the 13 `arcApp*Dat.bin` application archives and domain headers. Citations: [`docs/SUBSYSTEM_CITATIONS.md`](../SUBSYSTEM_CITATIONS.md#game-modes).

## Uniform `SceneBase` virtual interface

All 21 global scene objects are constructed in sequence by `func_00203810` (`[INFERENCE] SceneSingletons_StaticInit`). Their vtables (`0x223518`–`0x223934`) share a common virtual table layout:

- **Slot 0:** Complete destructor (`~Scene()`), registered with `__aeabi_atexit` (`func_00164ebc`).
- **Slot 2 (`Enter` / `Update`):** Invoked via the first 21 callbacks of `data_0023eec0[0..20]`.
- **Slot 3 (`Prepare` / `InitStep`):** Per-scene resource/layout setup.
- **Slot 4 (`Step` / `Run`):** Per-frame state update.
- **Slot 5 (`Finalize` / `Exit`):** Invoked via `data_0023eec0[21..41]`; tears down scene resources and calls `func_00176dc8(next_scene_index)`.
- **Slot 6 (present on 14 scenes):** Mode-specific sub-dispatcher / interaction handler.

## The 21 scene singletons

| Scene ID | Singleton `.bss` | Vtable | `slot02` (Enter) | `slot05` (Exit) | Observed domain evidence (`[INFERENCE]` pending per-scene archive-ID audit) |
|---:|---|---|---|---|---|
| 0 | `bss_0028d9a4` | `0x2237B4` | `0x1E395C` | `0x1E381C` | Transition / startup animation (`animation.h`, `controller_transitions.h`) |
| 1 | `bss_0028da50` | `0x223890` | `0x1E81FC` | `0x1E8024` | `playback_screen.h`, `item_entries.h`, `selection.h` |
| 2 | `bss_0028db2c` | `0x2236B8` | `0x1BA5B8` | `0x1BA280` | `screen.h`, `selection.h`; exit sets screen selection `9`/`8` (`func_00181b58`) and transitions to Scene 13 |
| 3 | `bss_0028dd7c` | `0x22374C` | `0x1BE68C` | `0x1BE180` | `screen.h`, `resource_runtime.h`, motion controller (`func_0016f024`) |
| 4 | `bss_0028dfa4` | `0x22360C` | `0x1B0D34` | `0x1B08CC` | `W17CompositeScene`, `notification.h`; exit sets screen selection `1`, intercepts transitions to Scenes `7`/`9` via Scene `17` |
| 5 | `bss_0028e1e0` | `0x223908` | `0x1EBF18` | `0x1EBE20` | Transition / splash controller (`animation.h`, `controller_transitions.h`) |
| 6 | `bss_0028e27c` | `0x223638` | `0x1B6EC4` | `0x1B6DB4` | Compact scene (`0x9C` B singleton); full body currently residue |
| 7 | `bss_0028e318` | `0x223544` | `0x1A0550` | `0x1A0200` | `menu_controller.h`, `selection.h`; `slot6 = 0x1632AC` |
| 8 | `bss_0028e404` | `0x22359C` | `0x1A84E0` | `0x1A81E4` | `selection.h`, `transition_controller.h` (`0x38C` B singleton) |
| 9 | `bss_0028e790` | `0x223570` | `0x1A43B8` | `0x1A407C` | `menu_controller.h`, `selection.h` |
| 10 | `bss_0028e848` | `0x2235C8` | `0x1AC200` | `0x1ABFEC` | `selection_components.h`, `playback_screen.h`, `screen_transition.h`; exit sets selection `5` |
| 11 | `bss_0028e900` | `0x223788` | `0x1E11C8` | `0x1E0A28` | `training_screen.h`; calls `ECD` kanji image loader `0x176C6C` (`0x3F4` B singleton) |
| 12 | `bss_0028ecf4` | `0x223518` | `0x161AD0` | `0x161650` | `item_pages.h`, `text.h`, `selection.h`; calls `ECD` kanji image loader `0x176C6C` (`0x38C` B singleton) |
| 13 | `bss_0028f080` | `0x223934` | `0x1EDBB0` | `0x1ED820` | `category_progress.h`, `mode_dispatch.h`; exit sets selection `11` |
| 14 | `bss_0028f200` | `0x2237E0` | `0x1E489C` | `0x1E440C` | `text.h`, `notification.h`, `selection.h` |
| 15 | `bss_0028f3d8` | `0x22368C` | `0x1B8FA0` | `0x1B8BA0` | `training_screen.h`, `w11_control.h`; calls `ECD` kanji image loader `0x176C6C` (`0x478` B singleton) |
| 16 | `bss_0028f850` | `0x2236F4` | `0x1BC948` | `0x1BC538` | `drawing_screen.h`, `character_panel.h`, `w11_control.h`; calls `ECD` kanji image loader `0x176C6C` (`0x4D4` B singleton) |
| 17 | `bss_0028fd24` | `0x223720` | `0x1BDD78` | `0x1BDC34` | `playback_screen.h`, `screen_transition.h`; exit sets selection `5`; target of Scene 4 detour |
| 18 | `bss_0028fdd4` | `0x22380C` | `0x1E722C` | `0x1E7134` | Compact transition/sub-scene (`0x9C` B singleton; `animation.h`, `controller_transitions.h`) |
| 19 | `bss_0028fe70` | `0x223838` | `0x1E7748` | `0x1E7564` | `selection.h`, `random.h`, `input.h`, `w11_control.h` |
| 20 | `bss_0028ff10` | `0x223864` | `0x1E7DB0` | `0x1E7CB8` | Compact transition/sub-scene (`animation.h`, `controller_transitions.h`) |

## Next readability milestone for game modes

Decompile each scene's `slot02` / `slot03` archive/layout ID setup via REA/Ghidra to pin exact 1-to-1 names between Scenes `0..20` and the 13 `arcApp*Dat.bin` mode packages (`Ttl`, `Usr`, `Mnu`, `Knt`, `Krn`, `Myk`, `Rec`, `Rnk`, `Abi`, `Fnc`, `Qst`, `Jtn`, `Cmn`), then rehome each scene's matched units into `src/game/<mode>/`.
