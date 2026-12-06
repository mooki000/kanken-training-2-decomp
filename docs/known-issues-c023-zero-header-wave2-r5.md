# Known Issues — `c023-zero-header-wave2-r5`

## Scope & Remediation Summary (`c023-zero-header-wave2` → `r2` → `r3` → `r4` → `r5`)

`c023-zero-header-wave2-r5` applies cleanly on top of finalized **Seq 22 (`c022-zero-header-wave1-r3`, `53053a7b3`)**.
It adds **11** brand-new, zero-header-edit translation units (**7** pure C, **4** C++) contributing **+11** brand-new functions and **+1,172 B** (`+0.10%`) under **`armlink5-inline-branchnop-v6` + `anonymous-string-records-v1`** — with **0** `config/names.json` edits, **0** revised headers, **0** modified existing units, **0** moves, **0** `removed_review_callers`, and **0** model transitions.

### Complete Remediation of ALL `codex-c023-r4-a` (`F01`) & `codex-c023-r4-b` (`F01`–`F03`) Findings
- **`codex-c023-r4-a F01` (`src/nw4c/font/font_ResFontBase_held.cpp`) & `codex-c023-r4-b F01/F02` (5 `nw::gfx` units) + `lyt_Layout_CreateAnimTransform_res.cpp`:** Removed and deferred all **7** native NW4C units requiring `config/names.json` alias reconciliation or `__cb_current_command_buffer` / `data_00242fc8` cursor unification (`docs/known-issues-c016.md`), restoring `config/names.json` identically to finalized Seq 22 (`0` symbol changes).
- **`codex-c023-r4-b F03` (`src/sdk/fs/fs_resolve_parent_path_slice.c`, `func_001c5424`):** Expanded the `ORIGINAL BUG:` comment in source and §2 below to explicitly document that `*--cursor` can read `root[-1]` even on a single leading `'/'` (e.g. `"/a"`) and that the loop-bottom `--cursor` can form a pointer before `root` (`[INFERENCE]` gameplay reachability unproved).

## 1. Counts, Verification & Qualifications

- **Models:** Frozen `docs/GATES.md` **v1.22**; **`armlink5-inline-branchnop-v6`** + **`anonymous-string-records-v1`** (`model_transition_required: false`).
- **Net Phase 2 credit:** **+11** new functions / **+1,172 B** (`+0.10%`) across **11** new units (`7` pure C, `4` C++).
  - Base (`seq 22: c022-zero-header-wave1-r3`): **2,932 functions / 348,808 B** (`31.14%`) across **2,853 units**.
  - Resulting (`seq 23`): **2,943 functions / 349,980 B** (`31.25%`) across **2,864 units**.
- **Review-required footprint (`accept.new_functions`):** **11 functions** (the 11 brand-new credited functions in the 11 new units; `0` reopened units, `0` `removed_review_callers`).
- **Frozen compiler profiles (`config/compiler_profiles.json`) across the 11 new units:**
  - `9` `game` (`ARMCC 5.04 b82 -O3 -Otime`)
  - `2` `middleware` (`ARMCC 4.1 b791 -O3 -Otime`)
  - `0` `sdk` (`ARMCC 4.1 b791 -O2 -Otime`)
- **Zero vtable / RTTI symbols:** `readelf -sW` confirms **0 defined `_ZTV`, `_ZTI`, or `_ZTS` symbols** AND **0 weak undefined `_ZTI*` references** across all 11 compiled objects.
- **Linker rewrites (`1` unit, `0` removed callees):**
  - `src/nw4c/snd/snd_counted_list_count.c` (`func_001f4784`): `1` `branchnop` at `+0x04` on `0x001f478c`.
- **ARMCC Compiler-Extension Intrinsics (`docs/rulings/2026-10-17-armcc-extensions.md`):** **0** units use `__svc`, CP15 named registers, or ARMCC compiler intrinsics (`0` `#pragma` directives, `0` `__asm` uses).
- **Interface audits (`tools/interfaces.py`):**
  - **Checkpoint-ledger audit** (`tools/interfaces.py check --allow-unchecked-cpp --matches accept/c023-zero-header-wave2-r5/matches.json`): **exit `0`** (`2,864` units, `0` disagreements, `0` policy warnings, `0` non-C++ unchecked).
  - **Unqualified all-source audit** (`tools/interfaces.py check --allow-unchecked-cpp`): **exit `1`** solely due to `2` inherited, uncredited pre-existing C++ files (`src/checkpoint10/func_001c7760.cpp` and `src/checkpoint10/func_001c8a40.cpp`) containing `INTEGRATOR:` markers (`0` disagreements, `0` policy warnings).
- **`tools/argcheck.py`:** `0` new/changed `(function, kind, registers, site)` tuples relative to finalized Seq 22 (`193` unchanged baseline tuples).
- **`tools/readability_report.py --check`:** `exit 0`.

## 2. Preserved `ORIGINAL BUG:` Qualifications (`3` Units)

All **3** new units that faithfully reproduce original unchecked null, bounds, or wraparound behavior carry explicit `ORIGINAL BUG:` comments in source (`[INFERENCE]` gameplay reachability is unproved):

1. `src/engine/audio/audio_manager_get_channel_resource.c` (`func_00172994`): signed `channel` is not bounds-checked against `channels[4]`.
2. `src/sdk/fs/fs_resolve_parent_path_slice.c` (`func_001c5424`): zero-length slice wraps `(unsigned)slice.length - 1u`; `*--cursor` does not check `cursor > root` so even a single leading `'/'` (e.g. `"/a"`) reads `root[-1]` and rewinds before `root`, and the loop-bottom `--cursor` can likewise form a pointer before `root`.
3. `src/game/menu/menu_top_label_bar_set_slot.c` (`func_001c2f10`): `index` is not bounds-checked against `bar->slots[11]` or `bss_00290dd8[index]`, and `table = bss_00290dd8[index]` is dereferenced (`table->count`) without a null check.

## 3. Code-Generation / Typing / Licensing Qualifications

- `src/sdk/apt/apt_calc_capture_buffer_layout.c` (`func_00142e70`) zeroes pre-existing scalar `unsigned` fields `DisplayMemoryLayout::reserved14` and `reserved18` already defined in `include/game/framebuffer.h`.
- `src/nw4c/gfx_ResPixelBasedTextureMapper_Cleanup.cpp` (`func_001c8af0`) carries explicit `SPDX-License-Identifier: GPL-3.0-only`, upstream file path, pinned commit `15ddb5632db5a6f0d2f46e3827fc78df468684bd`, `Modified 2026-12-06:` notice, and references to `src/nw4c/LICENSE.txt` and `THIRD_PARTY.md`.
- `config/names.json` is unchanged relative to finalized Seq 22 (`0` additions, `0` removals).
