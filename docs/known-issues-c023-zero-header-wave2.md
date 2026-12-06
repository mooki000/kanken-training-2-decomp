# Known Issues — `c023-zero-header-wave2`

## Scope Summary

`c023-zero-header-wave2` applies cleanly on top of finalized **Seq 22 (`c022-zero-header-wave1-r3`, `53053a7b3`)**.
It adds **36** brand-new, zero-header-edit translation units (**9** pure C, **27** C++) contributing **+37** brand-new functions and **+8,092 B** (`+0.72%`) under **`armlink5-inline-branchnop-v6` + `anonymous-string-records-v1`**, plus **+34** additive `[INFERENCE]` NW4C symbol entries in `config/names.json` (`0` removals, `0` collisions) — with **0** revised headers, **0** modified existing units, **0** moves, **0** `removed_review_callers`, and **0** model transitions.

## 1. Counts, Verification & Qualifications

- **Models:** Frozen `docs/GATES.md` **v1.22**; **`armlink5-inline-branchnop-v6`** + **`anonymous-string-records-v1`** (`model_transition_required: false`).
- **Net Phase 2 credit:** **+37** new functions / **+8,092 B** (`+0.72%`) across **36** new units (`9` pure C, `27` C++).
  - Base (`seq 22: c022-zero-header-wave1-r3`): **2,932 functions / 348,808 B** (`31.14%`) across **2,853 units**.
  - Resulting (`seq 23`): **2,969 functions / 356,900 B** (`31.86%`) across **2,889 units**.
- **Review-required footprint (`accept.new_functions`):** **37 functions** (the 37 brand-new credited functions in the 36 new units; `0` reopened units, `0` `removed_review_callers`).
- **Frozen compiler profiles (`config/compiler_profiles.json`) across the 36 new units:**
  - `21` `game` (`ARMCC 5.04 b82 -O3 -Otime`)
  - `15` `middleware` (`ARMCC 4.1 b791 -O3 -Otime`)
  - `0` `sdk` (`ARMCC 4.1 b791 -O2 -Otime`)
  - Note: NW4C `gfx`/`lyt` units that reproduce under `game` (`ARMCC 5.04 b82 -O3 -Otime`) match the 271 already-accepted `game`-profiled `src/nw4c/` units in `config/matches.json`; `[INFERENCE]` profile selection records reproducing compiler flags rather than proving original build archive provenance.
- **Zero vtable / RTTI definitions:** `readelf -sW` confirms **0 defined `_ZTV`, `_ZTI`, or `_ZTS` symbols** across all 36 compiled objects.
  - `11` native NW4C C++ units emit only non-allocated `.arm_vfe_vcallinfo*` weak undefined `_ZTI*` references (`font_CharWriter_GetFontAscent.cpp`, `font_CharWriter_Print.cpp`, `font_ResFontBase_held.cpp`, `gfx_MeshRenderer_SetMatrixPalette.cpp`, `lyt_Layout_Build.cpp`, `lyt_Layout_CreateAnimTransform.cpp`, `lyt_Layout_CreateAnimTransform_res.cpp`, `lyt_Layout_DeleteAnimTransform.cpp`, `lyt_Material_Animate.cpp`, `lyt_Material_SetAnimationEnable.cpp`, `lyt_Pane_AnimateSelf.cpp`).
  - `1` constructor unit (`src/nw4c/snd/snd_BufferedFileStream_ctor.cpp`) holds an external undefined reference to `_ZTVN2nw3snd8internal18BufferedFileStreamE` (bound to `0x00224714` in `config/names.json`).
- **Linker rewrites (`5` units, `0` removed callees):**
  - `src/nw4c/gfx/gfx_RenderContext_SetModelMatrixForModel.cpp` (`func_001307b8`): `1` `inline_nop` at `+0x6c` on `0x00215ec4` (`__cxa_guard_release`, `[INFERENCE]`).
  - `src/nw4c/gfx/gfx_RenderContext_SetModelMatrixForSkeletalModel.cpp` (`func_001308a0`): `1` `inline_nop` at `+0xc0` on `0x00215ec4` (`__cxa_guard_release`, `[INFERENCE]`).
  - `src/nw4c/font/font_ResFontBase_held.cpp` (`func_001f4b58`): `1` `branchnop` at `+0x34` on `0x001f4b90` (`nw::font::ResFontBase::GetGlyphFromIndex`).
  - `src/nw4c/snd/snd_counted_list_count.c` (`func_001f4784`): `1` `branchnop` at `+0x04` on `0x001f478c`.
  - `src/nw4c/snd/snd_SoundDataManager_Initialize.cpp` (`func_00143710`): `1` `inline_insn` at `+0xc8` on `0x001d4174` (`str r1, [r0, #4]`, `[INFERENCE]`).
- **ARMCC Compiler-Extension Intrinsics (`docs/rulings/2026-10-17-armcc-extensions.md`):** **0** units use `__svc`, CP15 named registers, or ARMCC compiler intrinsics (`0` `#pragma` directives, `0` `__asm` uses).
- **Interface audits (`tools/interfaces.py`):**
  - **Checkpoint-ledger audit** (`tools/interfaces.py check --allow-unchecked-cpp --matches accept/c023-zero-header-wave2/matches.json`): **exit `0`** (`2,889` units, `0` disagreements, `0` policy warnings, `0` non-C++ unchecked).
  - **Unqualified all-source audit** (`tools/interfaces.py check --allow-unchecked-cpp`): **exit `1`** solely due to `2` inherited, uncredited pre-existing C++ files (`src/checkpoint10/func_001c7760.cpp` and `src/checkpoint10/func_001c8a40.cpp`) containing `INTEGRATOR:` markers (`0` disagreements, `0` policy warnings).
- **`tools/argcheck.py`:** `0` new/changed `(function, kind, registers, site)` tuples relative to finalized Seq 22 (`193` unchanged baseline tuples).
- **`tools/readability_report.py --check`:** `exit 0`.

## 2. Preserved `ORIGINAL BUG:` Qualifications (`7` Units)

All **7** new units that faithfully reproduce original unchecked-null, bounds, wraparound, or uninitialized-padding behavior carry explicit `ORIGINAL BUG:` comments in source (`[INFERENCE]` gameplay reachability is unproved):

1. `src/nw4c/lyt/lyt_Layout_Build.cpp` (`func_001ce9e8`): ignores resource-validation result; malformed block ordering or unmatched pane-end may dereference null.
2. `src/sdk/fs/fs_resolve_parent_path_slice.c` (`func_001c5424`): zero-length slice wraps `(unsigned)slice.length - 1u`; rewind across consecutive `'/'` does not guard `cursor > root`.
3. `src/game/menu/menu_top_label_bar_set_slot.c` (`func_001c2f10`): `index` is not bounds-checked against `bar->slots[11]` or `bss_00290dd8[index]`.
4. `src/nw4c/snd/snd_stream_loader_read_block.c` (`func_001d7318`): `self->channel_count` is not bounds-checked against `local_bufs[8]`, and global decoder pointer `data_00243804` is dereferenced without a null check.
5. `src/nw4c/snd/snd_BasicSound_Update.cpp` (`func_00124dc8`): `GetBasicSoundPlayer()` and `func_0019147c` allocator results are dereferenced without null checks.
6. `src/nw4c/snd/snd_sound_archive_loader_load_individual_wave.cpp` (`func_00183d3c`): `IndividualWaveHeader32::padding[20]` is uninitialized when copied.
7. `src/nw4c/snd/snd_SoundDataManager_Initialize.cpp` (`func_00143710`): `func_0019147c` allocator return value is dereferenced without a null check.

## 3. Code-Generation / Typing / Licensing Qualifications

- `[INFERENCE]` Local C++ layout views in `src/nw4c/snd/snd_SoundArchivePlayer_Finalize.cpp` (`SoundArchivePlayerFinalizeState`), `src/nw4c/snd/snd_BasicSound_Update.cpp` (`BasicSoundUpdateState`), `src/nw4c/snd/snd_sound_archive_loader_load_individual_wave.cpp` (`SoundArchiveLoaderView` / `SoundMemoryAllocatableView`), and `src/nw4c/snd/snd_SoundDataManager_Initialize.cpp` (`SoundDataManager` / `FileTable`) reproduce exact code generation without establishing complete native class identities.
- `src/sdk/apt/apt_calc_capture_buffer_layout.c` (`func_00142e70`) zeroes pre-existing scalar `unsigned` fields `DisplayMemoryLayout::reserved14` and `reserved18` already defined in `include/game/framebuffer.h`.
- `src/nw4c/snd/snd_result_callback.c` (`func_001d4078`) replaces the uncredited legacy orphan file `src/checkpoint10/func_001d4078.c` (confirmed absent from `config/matches.json`).
- All NintendoWare4Ctr-derived units carry `SPDX-License-Identifier: GPL-3.0-only` citing pinned commit `15ddb5632db5a6f0d2f46e3827fc78df468684bd` per `THIRD_PARTY.md`.
- `config/names.json` receives **+34** additive `[INFERENCE]` NW4C symbol bindings (`0` removals, `0` renamings).
