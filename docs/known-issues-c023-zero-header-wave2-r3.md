# Known Issues — `c023-zero-header-wave2-r3`

## Scope & Remediation Summary (`c023-zero-header-wave2` → `r2` → `r3`)

`c023-zero-header-wave2-r3` applies cleanly on top of finalized **Seq 22 (`c022-zero-header-wave1-r3`, `53053a7b3`)**.
It adds **20** brand-new, zero-header-edit translation units (**8** pure C, **12** C++) contributing **+21** brand-new functions and **+2,808 B** (`+0.25%`) under **`armlink5-inline-branchnop-v6` + `anonymous-string-records-v1`**, plus **+18** additive `[INFERENCE]` NW4C symbol entries in `config/names.json` (`0` removals, `0` collisions) — with **0** revised headers, **0** modified existing units, **0** moves, **0** `removed_review_callers`, and **0** model transitions.

### Complete Remediation of ALL `codex-c023-r2-a` (`F01`–`F04`) & `codex-c023-r2-b` (`F01`–`F11`) Findings
- **`codex-c023-r2-a F01/F02/F03` & `codex-c023-r2-b F01`–`F10`:** Removed and deferred all **10** units with mixed opaque/typed explicit dispatch tables (`docs/rulings/2026-10-25-explicit-dispatch-tables.md`) or unreconciled native-C++-vs-legacy-C callee/vtable types (`snd_stream_loader_read_block.c`, `snd_BasicSound_Update.cpp`, `lyt_Material_GetBlendModePtr_nonconst.cpp`, `lyt_Pane_AnimateSelf.cpp`, `lyt_Material_SetAnimationEnable.cpp`, `lyt_AnimResource_Set.cpp`, `lyt_Layout_Build.cpp`, `font_CharWriter_Print.cpp`, `font_CharWriter_GetFontAscent.cpp`, `lyt_GroupContainer_AppendGroup.cpp`), along with pruning their `12` unused symbol entries from `config/names.json`. Every single one of the **20** remaining units passed both `codex-c023-r2-a` and `codex-c023-r2-b` with `0` blockers and `0` majors.
- **`codex-c023-r2-a F04` (`src/engine/audio/audio_manager_get_channel_resource.c`, `func_00172994`):** Added an explicit `ORIGINAL BUG:` comment in source and recorded it in §2 below for the unchecked signed `channel` index into `channels[4]` (`[INFERENCE]` gameplay reachability unproved).

## 1. Counts, Verification & Qualifications

- **Models:** Frozen `docs/GATES.md` **v1.22**; **`armlink5-inline-branchnop-v6`** + **`anonymous-string-records-v1`** (`model_transition_required: false`).
- **Net Phase 2 credit:** **+21** new functions / **+2,808 B** (`+0.25%`) across **20** new units (`8` pure C, `12` C++).
  - Base (`seq 22: c022-zero-header-wave1-r3`): **2,932 functions / 348,808 B** (`31.14%`) across **2,853 units**.
  - Resulting (`seq 23`): **2,953 functions / 351,616 B** (`31.39%`) across **2,873 units**.
- **Review-required footprint (`accept.new_functions`):** **21 functions** (the 21 brand-new credited functions in the 20 new units; `0` reopened units, `0` `removed_review_callers`).
- **Frozen compiler profiles (`config/compiler_profiles.json`) across the 20 new units:**
  - `17` `game` (`ARMCC 5.04 b82 -O3 -Otime`)
  - `3` `middleware` (`ARMCC 4.1 b791 -O3 -Otime`)
  - `0` `sdk` (`ARMCC 4.1 b791 -O2 -Otime`)
  - Note: NW4C `gfx`/`lyt` units reproducing under `game` (`ARMCC 5.04 b82 -O3 -Otime`) match the 271 already-accepted `game`-profiled `src/nw4c/` units in `config/matches.json`; `[INFERENCE]` profile selection records reproducing compiler flags rather than proving original build archive provenance.
- **Zero vtable / RTTI definitions:** `readelf -sW` confirms **0 defined `_ZTV`, `_ZTI`, or `_ZTS` symbols** across all 20 compiled objects (`4` native NW4C C++ units emit only non-allocated `.arm_vfe_vcallinfo*` weak undefined `_ZTI*` references: `font_ResFontBase_held.cpp`, `gfx_MeshRenderer_SetMatrixPalette.cpp`, `lyt_Layout_CreateAnimTransform_res.cpp`, `lyt_Material_Animate.cpp`).
- **Linker rewrites (`4` units, `0` removed callees):**
  - `src/nw4c/gfx/gfx_RenderContext_SetModelMatrixForModel.cpp` (`func_001307b8`): `1` `inline_nop` at `+0x6c` on `0x00215ec4` (`__cxa_guard_release`, `[INFERENCE]`).
  - `src/nw4c/gfx/gfx_RenderContext_SetModelMatrixForSkeletalModel.cpp` (`func_001308a0`): `1` `inline_nop` at `+0xc0` on `0x00215ec4` (`__cxa_guard_release`, `[INFERENCE]`).
  - `src/nw4c/font/font_ResFontBase_held.cpp` (`func_001f4b58`): `1` `branchnop` at `+0x34` on `0x001f4b90` (`nw::font::ResFontBase::GetGlyphFromIndex`).
  - `src/nw4c/snd/snd_counted_list_count.c` (`func_001f4784`): `1` `branchnop` at `+0x04` on `0x001f478c`.
- **ARMCC Compiler-Extension Intrinsics (`docs/rulings/2026-10-17-armcc-extensions.md`):** **0** units use `__svc`, CP15 named registers, or ARMCC compiler intrinsics (`0` `#pragma` directives, `0` `__asm` uses).
- **Interface audits (`tools/interfaces.py`):**
  - **Checkpoint-ledger audit** (`tools/interfaces.py check --allow-unchecked-cpp --matches accept/c023-zero-header-wave2-r3/matches.json`): **exit `0`** (`2,873` units, `0` disagreements, `0` policy warnings, `0` non-C++ unchecked).
  - **Unqualified all-source audit** (`tools/interfaces.py check --allow-unchecked-cpp`): **exit `1`** solely due to `2` inherited, uncredited pre-existing C++ files (`src/checkpoint10/func_001c7760.cpp` and `src/checkpoint10/func_001c8a40.cpp`) containing `INTEGRATOR:` markers (`0` disagreements, `0` policy warnings).
- **`tools/argcheck.py`:** `0` new/changed `(function, kind, registers, site)` tuples relative to finalized Seq 22 (`193` unchanged baseline tuples).
- **`tools/readability_report.py --check`:** `exit 0`.

## 2. Preserved `ORIGINAL BUG:` Qualifications (`3` Units)

All **3** new units that faithfully reproduce original unchecked bounds or wraparound behavior carry explicit `ORIGINAL BUG:` comments in source (`[INFERENCE]` gameplay reachability is unproved):

1. `src/engine/audio/audio_manager_get_channel_resource.c` (`func_00172994`): signed `channel` is not bounds-checked against `channels[4]`.
2. `src/sdk/fs/fs_resolve_parent_path_slice.c` (`func_001c5424`): zero-length slice wraps `(unsigned)slice.length - 1u`; rewind across consecutive `'/'` does not guard `cursor > root`.
3. `src/game/menu/menu_top_label_bar_set_slot.c` (`func_001c2f10`): `index` is not bounds-checked against `bar->slots[11]` or `bss_00290dd8[index]`.

## 3. Code-Generation / Typing / Licensing Qualifications

- `src/nw4c/font/font_ResFontBase_held.cpp` defines `inline ResFontBase::GlyphIndex ResFontBase::GetGlyphIndex(CharCode c) const` as its sole definition in the repository (matching upstream `sources/libraries/font/font_ResFontBase.cpp`).
- `src/sdk/apt/apt_calc_capture_buffer_layout.c` (`func_00142e70`) zeroes pre-existing scalar `unsigned` fields `DisplayMemoryLayout::reserved14` and `reserved18` already defined in `include/game/framebuffer.h`.
- `src/nw4c/snd/snd_result_callback.c` (`func_001d4078`) replaces the uncredited legacy orphan file `src/checkpoint10/func_001d4078.c` (confirmed absent from `config/matches.json`).
- All **9** NintendoWare4Ctr-derived units carry explicit `SPDX-License-Identifier: GPL-3.0-only`, upstream file path, pinned commit `15ddb5632db5a6f0d2f46e3827fc78df468684bd`, `Modified 2026-12-06:` notice, and references to `src/nw4c/LICENSE.txt` and `THIRD_PARTY.md`.
- `config/names.json` receives **+18** additive `[INFERENCE]` NW4C symbol bindings relative to finalized Seq 22 (`0` removals, `0` renamings).
