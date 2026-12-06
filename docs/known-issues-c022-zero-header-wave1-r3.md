# Known Issues — `c022-zero-header-wave1-r3`

## Scope & Remediation Summary (`c022-zero-header-wave1` → `r2` → `r3`)

`c022-zero-header-wave1-r3` applies cleanly on top of finalized **Seq 21 (`c021-pkg2-bound-display-contracts-r5`, `a476fda02`)**.
It adds **46** brand-new, zero-header-edit translation units (**29** pure C, **17** C++) contributing **+49** brand-new functions and **+10,104 B** (`+0.90%`) under **`armlink5-inline-branchnop-v6` + `anonymous-string-records-v1`** (**0** revised headers, **0** revised existing units, **0** moves, **0** `config/names.json` edits, **0** `removed_review_callers`, **0** model transitions).

### Complete Remediation of `codex-c022-r2` Findings (`F01`–`F06`)
- **`codex-c022-r2 F01` (`func_0018d280`, `src/engine/system/vram_allocator_allocate_slot.c:37-49`):** Added explicit `ORIGINAL BUG:` documentation in both the unit source and §3 below for the preserved unsigned wraparound subtraction `(unsigned)(curr->address - addr) < size` when alignment advances `addr` past `curr->address` (producing an unsorted/overlapping insertion in isolated synthetic tests such as `(3,1),(3,8),(1,16),(10,1)` on a 16-byte-aligned bank; `[INFERENCE]` gameplay reachability unproved).
- **`codex-c022-r2 F02` (ARMCC-extension intrinsics ruling `docs/rulings/2026-10-17-armcc-extensions.md`):** Documented both credited units using ARMCC intrinsics explicitly in §2 below and in their source comments: `func_00106fbc` (`src/sdk/os/os_setup_heap_for_new.c`, `__schedule_barrier()`) and `func_001d3384` (`src/nw4c/snd/snd_fs_file_stream_read.cpp`, `__schedule_barrier()` and `__current_pc()`).
- **`codex-c022-r2 F03` (`func_001702fc`, `src/game/record/record_mountain_slot_create.c`):** Removed `src/game/record/record_mountain_slot_create.c` from `c022-zero-header-wave1-r3` and deferred `func_001702fc` (`140 B`) to the upcoming `include/game/category_progress.h` additive-header wave so `struct L044ProgressPanel` is defined once canonically alongside `func_00170298`.
- **`codex-c022-r2 F04` (`func_001d3384`, `src/nw4c/snd/snd_fs_file_stream_read.cpp:98-109`):** Added explicit `ORIGINAL BUG:` documentation in both the unit source and §3 below for the preserved 32-byte round-up read-size calculation `((base_offset + base_size - pos) + 31u) & ~31u`, which can exceed a caller's requested `size` (e.g. `base_offset=0, base_size=1, pos=0, size=2` forwards 32 bytes to `func_0019d5e4`) unless callers uphold an unproved 32-byte destination-capacity precondition (`[INFERENCE]` gameplay reachability unproved).
- **`codex-c022-r2 F05` (`tools/interfaces.py` reporting):** Explicitly distinguished the passing checkpoint-ledger audit (`exit 0`) from the unqualified all-source audit (`exit 1` solely due to two inherited uncredited files with `INTEGRATOR:` markers) in §1 below.
- **`codex-c022-r2 F06` (`sdk` profile flags):** Stated the complete frozen `sdk` profile flags from `config/compiler_profiles.json` (`ARMCC 4.1 b791 -O2 -Otime`) throughout §1 and §4 below.

### Retained `codex-c022` (`r1`) Remediations
- `F01` (`func_001470d0`): `src/nw4c/snd/snd_object_manager_set_frame_samples.c` uses canonical `struct ObjectManager *` / `struct FrameTime *` (`include/game/object_manager.h`).
- `F02` (`func_001cceb8` & `func_001cd008`) and `F06` (`func_001911f0`): Remain deferred.
- `F03` (`func_00143df4` & `func_00181eac`): Unified in `src/nw4c/snd/snd_sound_archive_open_stream.cpp` sharing one `struct SoundArchiveFull`.
- `F04` (`func_001178d4` & `func_00117bb4`): `struct ItemNode`, `struct ItemNodeRef`, and `struct ItemCodeInfo` defined identically at external scope in both `src/engine/system/item_code_lookup_{a,b}.cpp`.
- `F05` (`func_0018d280`): Alignment arithmetic in `src/engine/system/vram_allocator_allocate_slot.c` uses pure `uintptr_t` arithmetic.

## 1. Counts, Verification & Qualifications

- **Models:** Frozen `docs/GATES.md` **v1.22**; **`armlink5-inline-branchnop-v6`** + **`anonymous-string-records-v1`** (`model_transition_required: false`).
- **Net Phase 2 credit:** **+49** new functions / **+10,104 B** (`+0.90%`) across **46** new units (`29` pure C, `17` C++).
  - Base (`seq 21: c021-pkg2-bound-display-contracts-r5`): **2,883 functions / 338,704 B** (`30.24%`) across **2,807 units**.
  - Resulting (`seq 22`): **2,932 functions / 348,808 B** (`31.14%`) across **2,853 units**.
- **Review-required footprint (`accept.new_functions`):** **49 functions** (the 49 brand-new credited functions in the 46 new units; `0` reopened units, `0` `removed_review_callers`).
- **Frozen compiler profiles (`config/compiler_profiles.json`) across the 46 new units:**
  - `20` `game` (`ARMCC 5.04 b82 -O3 -Otime`)
  - `23` `middleware` (`ARMCC 4.1 b791 -O3 -Otime`)
  - `3` `sdk` (`ARMCC 4.1 b791 -O2 -Otime` — see §4 below)
- **Zero vtable / RTTI definitions:** `readelf -sW` confirms **0 defined `_ZTV`, `_ZTI`, or `_ZTS` symbols** across all 46 compiled objects (three C++ units carry only weak undefined `_ZTI*` references from existing base headers: `src/nw4c/font/font_Font_GetCharStrmReader_wchar.cpp`, `src/nw4c/lyt/lyt_text_box_set_font.cpp`, and `src/nw4c/snd/snd_stream_read_adpcm_seek.cpp`).
- **Linker rewrites (`3` units, `0` removed callees):**
  - `src/nw4c/snd/snd_command_opcode_09.c` (`func_001913fc`): `1` `branchnop` on `func_00191458`.
  - `src/game/dev/dev_stub20_scene_enter.cpp` (`func_001e7db0`) and `src/game/dev/dev_stub05_scene_enter.cpp` (`func_001ebf18`): `2` `inline_nop` sites each on real existing `func_001ef884` (`[INFERENCE]` original erased callee identity is not proved by NOP bytes).
- **Interface audits (`tools/interfaces.py`):**
  - **Checkpoint-ledger audit** (`tools/interfaces.py check --allow-unchecked-cpp --matches accept/c022-zero-header-wave1-r3/matches.json`): **exit `0`** (`2,853` units, `0` disagreements, `0` policy warnings, `0` non-C++ unchecked).
  - **Unqualified all-source audit** (`tools/interfaces.py check --allow-unchecked-cpp`): **exit `1`** solely due to `2` inherited, uncredited pre-existing C++ files (`src/checkpoint10/func_001c7760.cpp` and `src/checkpoint10/func_001c8a40.cpp`) containing `INTEGRATOR:` markers (`0` disagreements, `0` policy warnings).
- **`tools/argcheck.py`:** `0` new/changed `(function, kind, registers, site)` tuples relative to finalized Seq 21 (`193` unchanged baseline tuples).
- **`tools/readability_report.py --check`:** `exit 0`.

## 2. ARMCC Compiler-Extension Intrinsics (`2` Units — `docs/rulings/2026-10-17-armcc-extensions.md`)

Per `docs/rulings/2026-10-17-armcc-extensions.md`, every credited function in this checkpoint using an ARMCC compiler intrinsic is listed here and qualified on its review row:

| Function | Source | ARMCC Intrinsics Used | Purpose |
|---|---|---|---|
| `func_00106fbc` | `src/sdk/os/os_setup_heap_for_new.c` | `__schedule_barrier()` | Preserves the exact load schedule between reading `bss_004b2038.address` and calling `func_0010ccac(addr, size)`. |
| `func_001d3384` | `src/nw4c/snd/snd_fs_file_stream_read.cpp` | `__schedule_barrier()`, `__current_pc()` | Preserves the diagnostic PC capture before the result-failure branch in `check_result()` (matching accepted `src/wave9/func_001c44c0.cpp`). |

No other unit among the 46 new units uses `__svc`, CP15 named-register variables, or ARMCC compiler intrinsics (`0` `#pragma` directives, `0` `__asm` uses).

## 3. Preserved `ORIGINAL BUG:` Qualifications (`15` Units)

All **15** new units that faithfully reproduce original boundary/null/wraparound defects carry explicit `ORIGINAL BUG:` comments in source:

1. `src/engine/system/vram_allocator_allocate_slot.c` (`func_0018d280`): `(unsigned)(curr->address - addr) < size` wraps to a large unsigned value when alignment advances `addr` past `curr->address`, ending the scan early and inserting an unsorted/overlapping node (`[INFERENCE]` gameplay reachability unproved).
2. `src/nw4c/snd/snd_fs_file_stream_read.cpp` (`func_001d3384`): End-of-range clamping rounds remaining length up to a 32-byte multiple `((base_offset + base_size - pos) + 31u) & ~31u`, which can exceed caller `size` and overrun `buffer` unless callers guarantee 32-byte destination capacity (`[INFERENCE]` gameplay reachability unproved).
3. `src/game/title/title_bottom_logo_select.c` (`func_00167f7c`)
4. `src/game/title/title_top_logo_select.c` (`func_00168118`)
5. `src/hwr/hwr_get_char_class_mask.c` (`func_0017b178`)
6. `src/hwr/hwr_deduplicate_rough_candidates.c` (`func_00159a68`)
7. `src/nw4c/snd/snd_stream_read_adpcm_seek.cpp` (`func_001d46f8`)
8. `src/nw4c/snd/snd_stream_load_seek_info.c` (`func_00169fb0`)
9. `src/engine/system/item_code_lookup_a.cpp` (`func_001178d4`)
10. `src/engine/system/item_code_lookup_b.cpp` (`func_00117bb4`)
11. `src/game/record/record_mountain_set_marker.c` (`func_001af00c`)
12. `src/game/title/title_bottom_logo_prepare.c` (`func_001b7e9c`)
13. `src/nw4c/snd/snd_curve_eval.c` (`func_0017dff4`)
14. `src/game/dev/dev_stub20_scene_enter.cpp` (`func_001e7db0`)
15. `src/game/dev/dev_stub05_scene_enter.cpp` (`func_001ebf18`)

## 4. `sdk`-Profiled Units (`3` Units — Reproducing `ARMCC 4.1 b791 -O2 -Otime` Profile)

`[INFERENCE]` Three new units reproduce byte-exact under the frozen `sdk` profile (`ARMCC 4.1 b791 -O2 -Otime`) and mismatch the tested `game` and `middleware` profiles. Reproducing under `sdk` is compiler-match evidence for this profile, not standalone proof of original SDK build tooling or prebuilt archive provenance:

| Function | Source | Reproducing Profile | Subsystem |
|---|---|---|---|
| `func_0014b17c` | `src/sdk/snd/ndsp_worker_start.cpp` | `sdk` (`ARMCC 4.1 b791 -O2 -Otime`) | `nn::ndsp` worker startup |
| `func_001c5c7c` | `src/sdk/math/math_atan2_fidx.c` | `sdk` (`ARMCC 4.1 b791 -O2 -Otime`) | `nn::math::Atan2FIdx` |
| `func_0017dff4` | `src/nw4c/snd/snd_curve_eval.c` | `sdk` (`ARMCC 4.1 b791 -O2 -Otime`) | Attenuation curve table lookup (`18` existing `sdk`-profiled units in `src/nw4c/snd/`) |

## 5. Code-Generation / Typing Qualifications

- `[INFERENCE]` Local C++ struct views in `src/nw4c/lyt/lyt_text_box_set_font.cpp` (`TextBoxView`), `src/nw4c/snd/snd_seq_player_set_track_param.cpp` (`SeqPlayer`/`SeqTrack`), `src/nw4c/snd/snd_SequenceTrack_InitParam.cpp` (`SequenceTrackParamState`), `src/nw4c/snd/snd_sound_archive_open_stream.cpp` (`SoundArchiveFull`), `src/nw4c/snd/snd_fs_file_stream_read.cpp` (`FsFileStreamLayout`), `src/nw4c/snd/snd_stream_read_adpcm_seek.cpp` (`StrmSeekFile`), `src/engine/archive/save_fs_transfer_chunk.cpp` (`SaveStream`), and `src/engine/system/item_code_lookup_{a,b}.cpp` (`ItemNode`/`ItemNodeRef`/`ItemCodeInfo`) are qualified local views whose complete native class identities remain unrecovered.
- `[INFERENCE]` `src/nw4c/snd/snd_stream_queue_push_locked.cpp` (`func_0014a7e0`) uses volatile access views that reproduce exact code generation without proving original historical volatile qualifiers.
- `src/sdk/snd/dsp_load_component.c` (`func_00185050`) forwards the `const void *buffer` parameter declared by `include/game/service_runtime.h:275` into `func_0013e770`'s `void *` IPC buffer slot (`include/game/service_state.h:331`) and passes `(unsigned char *)&data_00242afc.published` (`signed char` in `service_runtime.h`) as the byte output pointer.
