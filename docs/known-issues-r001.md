# Known issues — `r001-scene-dispatch` / `r001-scene-dispatch-r2` (seq 16)

## Remediation of `r001-scene-dispatch` (`F01`–`F05`)

The first attempt (`r001-scene-dispatch`) received `PASS_WITH_QUALIFICATIONS` from `claude-r001` (`anthropic`) and `FAIL` from `codex-r001` (`openai`) with five blocking findings:

- **`F01` (`include/game/scene_dispatch.h:13`):** The 42 scene enter/exit wrappers call `void (*slot02)(SceneObject *)` / `void (*slot05)(SceneObject *)`, which disagree in receiver type with the 7 concrete accepted scene implementations (`ReviewScreenState *`, `ScreenInitializationState *`, etc.).
- **`F02` (`src/wave18/func_001eade0.cpp:16`), `F03` (`include/game/training_screen.h:24`), `F04` (`src/models/func_001bd68c/func_001bd68c.cpp:12`), `F05` (`include/game/deferred_callback.h:4`):** Pre-existing unchanged R1 dependency callers reopened solely because adding `include/engine/scene.h` created a non-empty `revised_headers` set.

`r001-scene-dispatch-r2` remediated by withdrawing `include/engine/scene.h` and restoring the 42 `SceneObject` wrappers to `src/wave16/` pending a dedicated `SceneBase` / R1 contract-remediation checkpoint, while landing the 4 clean C scene-dispatch helpers (`src/engine/scene/scene_select.c`, `scene_clear_display_layers.c`, `scene_reset_display_layers.c`, `scene_set_screen_selection.c`) and the 114 evidence-backed `config/names.json` entries.

## Qualifications carried by `r001-scene-dispatch-r2`

Both independent cross-family reviews passed with zero blocking findings (`claude-r001-r2`: `PASS`; `codex-r001-r2`: `PASS_WITH_QUALIFICATIONS`):

1. **In-place alias binding vs standalone link:** The four moved definitions export `Scene_Select`, `Scene_ClearDisplayLayers`, `Scene_ResetDisplayLayers`, and `Scene_SetScreenSelection`, while unchanged callers in the tree still reference `func_00176dc8`, `func_00177084`, `func_00176df4`, and `func_00181b58`. The project's in-place resolver binds both via `config/names.json`; a future standalone link will require equivalent symbol aliases or updated call-site references.
2. **Signedness note on `Scene_SetScreenSelection` (`func_00181b58`):** Pre-existing unchanged `unsigned short` parameter written to signed `short SelectionState.selection4c` (identical `strh` codegen).
3. **`ORIGINAL BUG` in `Scene_Select` (`func_00176dc8`):** Preserved as documented — negative indices pass the signed `index < 21` upper-bound-only check.
4. **Inferred names and L1/v6 model bounds:** Semantic names in `config/names.json` are `[INFERENCE]` readability overlays; selected linker/literal models (`armlink5-inline-branchnop-v6` / `anonymous-string-records-v1`) are unchanged from `c016-r2`, and none of the four moved units has a linker rewrite.
