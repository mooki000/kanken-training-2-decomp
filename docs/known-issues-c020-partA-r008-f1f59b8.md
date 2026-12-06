# Known Issues — `c020-partA-r008-f1f59b8`

## Scope & Summary

`c020-partA-r008-f1f59b8` applies cleanly on top of finalized **Seq 19 (`c019-unlock-excluded-core-r6`, `088507e1e`)**.
It combines the `r008` descriptor rehoming & native constructor/allocator cleanup (`47` moves incl. `42` `r008` game descriptors `116,916 B` + `ResourceDescriptor::ResourceDescriptor()` `func_00164b7c` `+40 B`) with the newly matched **`func_001f59b8` (`9,156 B`, `src/game/dialog_descriptor_tables_init.cpp`)**, with **zero** scene-hierarchy changes, **zero** `W6ListController` churn, and **no linker-model transition**.

- **Models:** Frozen `docs/GATES.md` **v1.22**; **`armlink5-inline-branchnop-v6`** + **`anonymous-string-records-v1`** (`model_transition_required: false`).
- **Net Phase 2 credit:** **+2 newly matched functions (+9,196 B, `+0.8210%` of `.text`)** (`func_00164b7c` 40 B + `func_001f59b8` 9,156 B).
  - Base (`seq 19: c019-unlock-excluded-core-r6`): **2,881 functions / 329,508 B** (`29.42%`) across **2,804 units**.
  - Resulting (`seq 20`): **2,883 functions / 338,704 B** (`30.24%`) across **2,806 units**.
- **Review-required footprint (`accept.new_functions`):** **87 functions** (`55` directly touched + `32` unchanged Seq 19 R1 callers reopened conservatively by the `6` revised headers; `33` total `removed_review_callers` including directly revised `func_0016e270`).
- **Moves (`47` total, `47` deleted source paths):**
  - `42` `r008` game descriptor TUs (`116,916 B`) rehomed into semantic `src/game/{common,dictionary,exam,menu,question,record,title,training,user}/descriptors_*.cpp` paths.
  - `4` `.c -> .cpp` native constructor/allocator conversions (`func_00164bcc` `sdk` profile retained verbatim from Seq 9 `c009-wave18`, `func_0019ffa4`, `func_00193110`, `func_001e7108`).
  - `1` semantic rehome (`src/checkpoint10/func_001e8934.cpp` → `src/game/common/list_controller_select.cpp`).
- **Revised headers (`6`):** `include/game/item_pages.h`, `include/game/property_descriptor.h`, `include/game/resource_descriptors.h`, `include/game/runtime.h`, `include/game/screen.h`, `include/game/text_choices.h`.
- **`config/names.json` delta (`-2` removed, `+11` added = net `+9`, `1,244` total, `0` collisions):**
  - Removed stale `_ZN13CommandActionC1Ev` / `_ZN13CommandActionC2Ev` at `0x00164b7c`.
  - Added 11 `[INFERENCE]` constructor/method/vtable symbols for `ResourceDescriptor`, `NameTable`, `FloatPropertyDescriptor`, `SoundTriggerDescriptor` (`0x00164e44`), `StartupItemPageSet`, and `S2073fc::WindowMotion`.

## Verification, Hygiene & Qualifications

1. **Zero vtable / RTTI emissions:** `readelf -Ws` confirms **0 defined `_ZTV`, `_ZTI`, or `_ZTS` symbols** across all compiled objects (key virtual destructors remain uncompiled declarations).
2. **C++ units (unchecked by C-only `interfaces.py` & `argcheck.py`):** All 2 new units (`src/engine/layout/resource_descriptor_default_ctor.cpp`, `src/game/dialog_descriptor_tables_init.cpp`), all 47 moved units, and all 6 revised existing units are C++ (`--profile game`, except `src/wave18/func_00164bcc.cpp` retaining its pre-existing `sdk` profile from Seq 9). Cross-unit declarations in all 6 revised headers agree with every C and C++ user (`interfaces.py check --allow-unchecked-cpp`: `0` disagreements, `0` policy warnings).
3. **`argcheck.py` scope:** `0` flagged functions among the `87` review-required functions and `0` new/changed `(function, kind, registers, site)` tuples relative to finalized Seq 19 (`accept/c019-unlock-excluded-core-r6/matches.json`). Only pre-existing inherited Seq 1–19 candidates exist outside this checkpoint's review scope (including the 8 reopened R1 `__cxa_guard_release` `func_00215ec4` sites already adjudicated in Seq 19).
4. **R1 / L1 & Preserved `ORIGINAL BUG:` comments:**
   - Zero new R1 removed-callee helpers (`0` new `inline_nop` / `inline_insn` / `branchnop` sites; all `33` `removed_review_callers` are inherited from Seq 19, with `func_0016e270.cpp` switched from `func_0019ffa4` to `::operator new(sizeof(PromptObjects), data_002232d5)`).
   - `L1` (`anonymous-string-records-v1`): rehomed `src/game/question/descriptors_question_prompts.cpp` (`func_00203a68`, moved from `src/models/func_00203a68/func_00203a68.cpp`) retains its unchanged existing L1 anonymous wide-string literal rebindings (`49` records / `7,284 B` span).
   - Preserved `ORIGINAL BUG:` annotations:
     - `include/game/property_descriptor.h`: `FloatPropertyDescriptor::FloatPropertyDescriptor()` leaves `z` uninitialized (sentinel entries `bss_0024410c[39]` and `bss_002441ac[39]` allocated in `func_001f59b8`).
     - `src/wave8/func_00164d5c.cpp`: unchecked `func_00193110` allocation before filling `table->names`.
     - `src/wave13/func_00181100.cpp`: unchecked `::operator new` allocation before setting `material->flags`.
     - Reopened inherited R1 callers `func_00169018`, `func_001ddde4`, `func_001dfcb0`, `func_001e0afc` retain their Seq 19 `ORIGINAL BUG:` annotations.
