# Known Issues — `r003-wave-a-and-r008`

Checkpoint `r003-wave-a-and-r008` lands the combined Wave A (`F02`–`F05`) and `r008` descriptor contract remediation,
adding **8 newly matched Phase 2 functions (+1,976 B)** (`func_00164b7c`, `func_001b7dac`, `func_001b8238`, `func_00171a98`,
`func_001a78a4`, `func_001e42fc`, `func_001debb4`, `func_001689c8`) and rehoming **42 `r008` game descriptor units (116,916 B)**
plus `src/game/common/list_controller_select.cpp` into `src/game/`.

## Qualifications & Model Scope

- **Linker & literal models:** Unchanged from finalized seq-16 (`armlink5-inline-branchnop-v6` + `anonymous-string-records-v1`).
- **Reopened R1 callers (`dependency_reviews`):** Editing shared `include/` headers conservatively reopens the pre-existing R1
  `removed_callee` callers in `dependency_reviews`. All four previously flagged R1 contract defects (`F02` `func_001eade0.cpp`
  `[INFERENCE]` note, `F03` `TrainingScreen` / `W6ListController`, `F04` `func_001bd68c.cpp`, `F05` `CallbackTarget`) are
  remediated in this checkpoint.
- **`WindowMotion` compiler profile:** `src/wave18/func_00164bcc.cpp` retains its finalized `sdk` compiler profile (verbatim from
  seq-16 `config/matches.json`).
- **Inferred names & hierarchy (`[INFERENCE]`):** The 10 newly added `config/names.json` entries (`ResourceDescriptor`,
  `NameTable`, `FloatPropertyDescriptor`, `WindowMotion`, `StartupItemPageSet` constructors/vtables) and the 8 newly recovered
  semantic source filenames carry `[INFERENCE]` provenance.
- **C++ ODR / unchecked units:** Newly converted or moved C++ units remain outside `tools/interfaces.py`'s C AST parser and
  are checked via `interfaces.py`'s C++ ODR scan (`0` disagreements) plus manual independent reviewer inspection.
