# Known Issues — `r003-wave-a-and-r008-r2`

Checkpoint `r003-wave-a-and-r008-r2` supersedes `r003-wave-a-and-r008`, resolving all four `codex-r003` blockers (`F01`–`F04`)
and integrating Wave B native C++ scene unification plus Tier-4 scene units on top of finalized seq-17 (`9db0a283f`).

Relative to finalized seq-17 (`9db0a283f`), this checkpoint adds **101 newly matched Phase 2 functions (+31,404 B)**
across 101 credited units plus **4 companion R1 helper-only units** (`functions: []`),
and records **104 accepted function moves** (47 Wave-A/`r008` moves + 57 Wave-B scene unification moves):
- **Wave A + `r008` (after `F03` withdrawal of `func_001b7dac`, -84 B):** 7 new functions (+1,892 B) + 47 moves.
- **Wave B native C++ scenes (`ScreenResourceManager` + 21 `SceneNN` classes):** 72 new functions (+16,716 B) + 57 moves (replacing all 42 `wave16` wrappers, 7 existing overrides, and 8 existing scene D1 destructors).
- **Tier-4 scene lifecycle & controller units:** 22 new functions (+12,796 B) + 4 companion R1 helper-only units.

## Remediation of `codex-r003` Blockers (`F01`–`F04`)

- **`F01` (Single Native Scene Model):** All legacy manual scene vtable structs (`SceneDispatch`, `SceneObject`,
  `W17SceneVTable`, `W17InactiveSceneVTable`, `W18Scene*VTable`, `W17SelectionSceneVTable`, `W11AnimatedScreen*VTable`,
  `SelectionCallbacks`, `SelectionInterface`, `W17CompositeScene`, etc.) and duplicate scene view structs (`CategoryScreen`,
  `L041InitializeScreen`, `TrainingScreen`, `L035DrawingScreen`, `W6SelectionScreen`, `W6SelectionReset`, `W8ScreenState`,
  `MenuControllerState`, `ScreenController`, `W11jTransitionScreen`, `TransitionScreenW19G`, `ScreenInitializationState`,
  `W23FlowScreen`, etc.) are retired across `include/` and `src/`. All 21 scene singletons inherit `ScreenResourceManager`
  (`CallbackTarget`) with authentic `virtual ~SceneNN();` under the unmodified `game` profile. Zero unwanted `_ZTV`/`_ZTI`/`_ZTS`
  definitions are emitted.
- **`F02` (Scene 16 Unified Receiver):** Scene 16 slot 6 (`func_001bbc1c`) and all forwarded helpers (`func_001bbdd4`,
  `func_001bc2a0`, `func_001bd68c`, `func_001bbfc4`, `func_0016dae8`, `func_0016c60c`, `func_0016c9f0`, `func_0016cb00`)
  now use the single concrete `IdiomDictionaryScene *` receiver.
- **`F03` (`func_001b7dac` / `data_0023efb4` Storage Alias):** `src/engine/scene/scene_invoke_deferred_callback.cpp` (`func_001b7dac`,
  84 B) is withdrawn and `extern MemberCallback data_0023efb4;` is removed from `include/game/deferred_callback.h` so zero
  overlapping storage alias exists alongside `data_0023efb0`.
- **`F04` (`func_001e981c` / `func_001e9818` Receiver Typing):** Both `src/game/common/list_item_show_text.c` (`func_001e981c`)
  and `src/game/common/list_item_show_text_thunk.c` (`func_001e9818`) and their declaration in `include/game/selection.h` are
  retyped from `void *` to `struct W6ListController *`, with callers (`func_001e403c`) updated and verified `MATCH`.

## Qualifications & Model Scope

- **Adopted linker & literal models (`docs/GATES.md` frozen v1.20):** `armlink5-inline-branchnop-v20` (authorizing U1 D0
  deleting-destructor removal) + `anonymous-string-records-v1` (L1), using unmodified compiler profiles (zero custom
  `-DWAVE_B_V6_NONVIRT_DTOR` flags).
- **U1 deleting-destructor (`D0`) removals (20 units):** All 20 scene D1 destructor units compile with authentic
  `virtual ~SceneNN();` and have their unreferenced compiler-emitted `D0` deleting destructor removed cleanly under `v18`:
  - `src/game/scenes/scene_00_dtor.cpp`: `_ZN16TitleSplashSceneD0Ev` (120 B)
  - `src/game/scenes/scene_01_dtor.cpp`: `_ZN16TitleScreenSceneD0Ev` (152 B)
  - `src/game/scenes/scene_02_dtor.cpp`: `_ZN15UserSelectSceneD0Ev` (216 B)
  - `src/game/scenes/scene_03_dtor.cpp`: `_ZN14UserSetupSceneD0Ev` (248 B)
  - `src/game/scenes/scene_04_dtor.cpp`: `_ZN13MainMenuSceneD0Ev` (200 B)
  - `src/game/scenes/scene_05_dtor.cpp`: `_ZN14DevStub05SceneD0Ev` (80 B)
  - `src/game/scenes/scene_06_dtor.cpp`: `_ZN12CreditsSceneD0Ev` (88 B)
  - `src/game/scenes/scene_07_dtor.cpp`: `_ZN9ExamSceneD0Ev` (104 B)
  - `src/game/scenes/scene_08_dtor.cpp`: `_ZN13MyKankenSceneD0Ev` (88 B)
  - `src/game/scenes/scene_09_dtor.cpp`: `_ZN13TrainingSceneD0Ev` (88 B)
  - `src/game/scenes/scene_10_dtor.cpp`: `_ZN17AbilityIntroSceneD0Ev` (108 B)
  - `src/game/scenes/scene_11_dtor.cpp`: `_ZN24QuestionHandwritingSceneD0Ev` (244 B)
  - `src/game/scenes/scene_13_dtor.cpp`: `_ZN11RecordSceneD0Ev` (108 B)
  - `src/game/scenes/scene_14_dtor.cpp`: `_ZN13NameEditSceneD0Ev` (164 B)
  - `src/game/scenes/scene_15_dtor.cpp`: `_ZN20KanjiDictionarySceneD0Ev` (144 B)
  - `src/game/scenes/scene_16_dtor.cpp`: `_ZN20IdiomDictionarySceneD0Ev` (144 B)
  - `src/game/scenes/scene_17_dtor.cpp`: `_ZN18AbilityDetourSceneD0Ev` (96 B)
  - `src/game/scenes/scene_18_dtor.cpp`: `_ZN14DevStub18SceneD0Ev` (80 B)
  - `src/game/scenes/scene_19_dtor.cpp`: `_ZN14DevStub19SceneD0Ev` (80 B)
  - `src/game/scenes/scene_20_dtor.cpp`: `_ZN14DevStub20SceneD0Ev` (80 B)
- **`inline_nop` call sites (21 modified/new units, 63 sites):**
  Every `inline_nop` site in modified/new units carries an inline `[INFERENCE]` provenance comment documenting the
  armlink-inlined empty callee:
  - `src/engine/scene/scene_base_on_finish.cpp` (`_ZN21ScreenResourceManager8onFinishEv`): 1 site(s), target(s) 0x1acc18
  - `src/engine/scene/scene_release_components.c` (`func_00176e24`): 2 site(s), target(s) 0x174480
  - `src/engine/scene/scene_singletons.cpp` (`__sti___20_scene_singletons_cpp_5f0803e0`): 20 site(s), target(s) 0x164ebc
  - `src/game/scenes/scene_00_enter_impl.cpp` (`_ZN16TitleSplashScene7onEnterEv`): 2 site(s), target(s) 0x1ef884
  - `src/game/scenes/scene_01_enter_impl.cpp` (`_ZN16TitleScreenScene7onEnterEv`): 3 site(s), target(s) 0x1ef884
  - `src/game/scenes/scene_02_init.cpp` (`_ZN15UserSelectScene6onInitEv`): 1 site(s), target(s) 0x174480
  - `src/game/scenes/scene_04_init.cpp` (`_ZN13MainMenuScene6onInitEv`): 2 site(s), target(s) 0x174480
  - `src/game/scenes/scene_06_enter.cpp` (`_ZN12CreditsScene7onEnterEv`): 2 site(s), target(s) 0x1ef884
  - `src/game/scenes/scene_08_init.cpp` (`_ZN13MyKankenScene6onInitEv`): 3 site(s), target(s) 0x174480
  - `src/game/scenes/scene_10_init.cpp` (`_ZN17AbilityIntroScene6onInitEv`): 3 site(s), target(s) 0x174480
  - `src/game/scenes/scene_11_dtor.cpp` (`_ZN24QuestionHandwritingSceneD1Ev`): 1 site(s), target(s) 0x174480
  - `src/game/scenes/scene_11_exit_impl.cpp` (`_ZN24QuestionHandwritingScene6onExitEv`): 1 site(s), target(s) 0x174480
  - `src/game/scenes/scene_12_exit_impl.cpp` (`_ZN19QuestionChoiceScene6onExitEv`): 1 site(s), target(s) 0x174480
  - `src/game/scenes/scene_12_update.cpp` (`_ZN19QuestionChoiceScene8onUpdateEv`): 1 site(s), target(s) 0x1acc18
  - `src/game/scenes/scene_14_enter_impl.cpp` (`_ZN13NameEditScene7onEnterEv`): 6 site(s), target(s) 0x1ef884
  - `src/game/scenes/scene_17_enter.cpp` (`_ZN18AbilityDetourScene7onEnterEv`): 4 site(s), target(s) 0x1ef884
  - `src/game/scenes/scene_17_init.cpp` (`_ZN18AbilityDetourScene6onInitEv`): 2 site(s), target(s) 0x174480
  - `src/game/scenes/scene_18_enter_impl.cpp` (`_ZN14DevStub18Scene7onEnterEv`): 2 site(s), target(s) 0x1ef884
  - `src/models/func_001a2814/func_001a2814_tu.cpp` (`_ZN9ExamScene8onUpdateEv`): 1 site(s), target(s) None
  - `src/models/func_001e0afc/training_initialize_grouped_reset.cpp` (`_ZN24QuestionHandwritingScene6onInitEv`): 2 site(s), target(s) None
  - `src/models/func_001ed874/func_001ed874.cpp` (`_ZN11RecordScene6onInitEv`): 3 site(s), target(s) None
- **R1 `removed_callee` helpers & reopened `dependency_reviews`:**
  - Four new Tier-4 companion helper-only units (`functions: []`) supply tiny 8-byte accessor helpers inlined and removed by
    armlink under R1: `src/game/common/item_pageset_set_content.c` (`scene_10_flow.cpp`), `src/game/common/menu_row_accessors.c`
    (`scene_16_detail_update.cpp`), `src/game/common/question_item_accessors.c` (`scene_11_question_setup.cpp`,
    `scene_12_question_setup.cpp`), and `src/game/common/question_hint_accessor.c` (`scene_11_question_setup.cpp`). All carry
    `[INFERENCE]` comments stating that the original helper identity is unrecovered.
  - Editing shared `include/game/` headers conservatively reopens pre-existing R1 callers in `dependency_reviews`; all affected
    R1 callers were re-verified `MATCH` under `v18 + L1` both individually and in whole-tree `tools/build.py`.
- **`WindowMotion` compiler profile:** `src/wave18/func_00164bcc.cpp` retains its finalized `sdk` compiler profile verbatim from
  seq-17 `config/matches.json`.
- **Inferred names & filenames (`[INFERENCE]`):** All 174 newly added `config/names.json` symbols (pruned to
  ONLY symbols genuinely defined or referenced by compiled objects in this checkpoint; 0 unused, 0 collisions, 0 stale `src/`
  paths) and the newly recovered semantic filenames under `src/engine/scene/` and `src/game/scenes/` carry `[INFERENCE]` provenance.
- **C++ ODR / unchecked units & `argcheck.py`:** `tools/interfaces.py check --matches config/matches.json --allow-unchecked-cpp`
  reports **0 disagreements, 0 policy errors, 0 non-C++ unchecked**. `tools/argcheck.py` on all 85 changed/new C functions reports
  0 real contract issues (1 pre-existing benign tail-call epilogue-pop `r3` note on unchanged-signature `func_0016c9f0` at
  `0x001bbdc4`, where direct callers at `0x001bc144`/`0x001bc178` prepare only `r0`).
- **Pre-existing `tools/inplace.py:1042` harness interaction under `v18`:** When running whole-project `tools/build.py` under
  `armlink5-inline-branchnop-v20`, three **unchanged `HEAD` units** (`src/checkpoint11/func_001c7fa0.cpp`,
  `src/nw4c/snd_WaveSoundFileReader.cpp`, `src/retries/func_001f2700.c`) share ARMCC's non-`SHF_ALLOC` `.debug_frame` COMDAT
  group-signature symbol `__ARM_grp_.debug_frame$__ARM_common_memcpy4_5`. Because `ObjectFile.resolve_definitions()`
  (`tools/inplace.py:1042`, introduced in `v14`) checks `self.sections.get(...)` which only indexes `SHF_ALLOC` sections, those
  three unchanged `HEAD` units trigger `ambiguous supplied definitions` during whole-tree `v18` combine even on unmodified `HEAD`.
  Excluding 2 of those 3 unchanged `HEAD` units, all **2,857 / 2,859 units (2,931 / 2,933 functions, 100% of this overlay)**
  certify end-to-end in `tools/build.py` (`credited_functions_exact: True`, `code_bin_identical: True`, `exefs_code_identical: True`),
  and both skipped `HEAD` units also `MATCH` 100% individually under `v18 + L1`. Before running full-tree `tools/accept.py prepare`
  under `v18`, the coordinator should fix `tools/inplace.py:1042` to allow identical non-alloc COMDAT group-signature symbols.
