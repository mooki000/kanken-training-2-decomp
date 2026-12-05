# PUX HWR 2.0.1 (Handwriting Recognition)

Covers the embedded **PUX HWR 2.0.1** kanji handwriting recognition middleware (`[SDK+PUX:HWR_2_0_1]`) and Imagineer's stroke-capture / candidate-presentation bridge. Citations: [`docs/SUBSYSTEM_CITATIONS.md`](../SUBSYSTEM_CITATIONS.md#pux-hwr).

## Role in the game

Handwriting kanji input is the core gameplay loop of *Kanken Training 2* (training drills, mock exams, ability diagnostics, and kanji dictionary lookup). Stylus strokes captured from the 3DS touchscreen are converted into directional feature sequences, scored against stored stroke-pattern dictionaries, and ranked into top character candidates.

## Recovered structures and globals

| Symbol / header | Meaning (`[INFERENCE]` on names where unprinted) |
|---|---|
| `include/game/hwr_runtime.h` | `RecognitionCandidate` (character code, alternate count, pattern pointer, direction count + direction bytes), `RecognitionEntry` (candidate, score, first, second, flags), `RecognitionList` (entries, capacity, count, worst_score, worst_index), `HwrCandidateStorage` (32×16 entry matrix) |
| `include/game/hwr_candidates.h` | `W11StrokeCandidate`, `W11CandidateList`, `W11IndexRecord` |
| `include/game/hwr_image.h`, `hwr_resource.h` | Stroke rasterization/image buffers and pattern dictionary resource bindings |
| `bss_004de5cc` | Root `HwrCandidateStorage` workspace published by accepted `func_0014db18` (`src/wave10/func_0014db18.c`), called from `0x14C360` |
| `bss_004dffd0`, `bss_004e3004`, `bss_004e2e8a` | Secondary stroke candidate lists and index records |

## Accepted unit footprint

20 accepted units currently reference HWR headers or `.bss` workspaces across `src/wave4`, `wave10`, `wave11`, `wave17`, `wave20`, `large`, `sdk2`, `checkpoint11`, `checkpoint12`, and `checkpoint14` (`candidate_ranking.c`, `image_activation.cpp`), split between the `middleware` and `game` compiler profiles.

## Target source folder

`src/hwr/` — separating core PUX HWR 2.0.1 engine routines (`middleware` profile) from the game's drawing-pad integration (`src/game/` / `drawing_screen.h`). Recovering clean PUX types here also directly unlocks later matching of HWR residue functions and informs the future Rust Windows/Surface touch port.
