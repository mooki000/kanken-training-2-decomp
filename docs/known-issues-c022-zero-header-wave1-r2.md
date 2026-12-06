# Known Issues — `c022-zero-header-wave1-r2`

## Scope & Remediation Summary (`c022-zero-header-wave1` → `r2`)

`c022-zero-header-wave1-r2` applies cleanly on top of finalized **Seq 21 (`c021-pkg2-bound-display-contracts-r5`, `a476fda02`)**.
It adds **47** brand-new, zero-header-edit translation units (**30** pure C, **17** C++) contributing **+50** brand-new functions and **+10,244 B** (`+0.91%`) under **`armlink5-inline-branchnop-v6` + `anonymous-string-records-v1`** (**0** revised headers, **0** revised existing units, **0** moves, **0** `config/names.json` edits, **0** `removed_review_callers`, **0** model transitions):

- **Complete remediation of ALL `codex-c022` findings (`F01`–`F07`) and qualifications (`F08`–`F09`):**
  - **`codex-c022 F01` (`func_001470d0`):** Retired the misnamed `src/sdk/snd/ndsp_stream_set_callback.c` (`AudioStreamCallbackOwner`) and replaced it with `src/nw4c/snd/snd_object_manager_set_frame_samples.c` consuming the canonical `struct ObjectManager *`, `struct FrameTime *samples`, and `int capacity` from `include/game/object_manager.h` (`0x54/0x54` byte-exact match, matching caller `func_00143430` and consumers `func_0014b85c`/`func_001312a4`).
  - **`codex-c022 F02` (`func_001cceb8` & `func_001cd008`):** Removed `src/nw4c/lyt/lyt_resource_accessor_get_texture.cpp` (deferred to a future native `nw::lyt::ArcResourceAccessor::GetTexture` checkpoint returning real `nw::lyt::TextureInfo`).
  - **`codex-c022 F03` (`func_00143df4` & `func_00181eac`):** Unified both functions into one single translation unit `src/nw4c/snd/snd_sound_archive_open_stream.cpp` sharing one `struct SoundArchiveFull : SoundArchive` definition so `func_00181eac` calls `func_00143df4` with exact matching `const SoundArchiveFull *` (`0` ARMCC `#338` conflicts; both functions byte-match `0x110/0x110` and `0x148/0x148`).
  - **`codex-c022 F04` (`func_001178d4` & `func_00117bb4`):** Moved `struct ItemNode` out of the anonymous namespace to external global scope alongside `struct ItemNodeRef` and `struct ItemCodeInfo` with identical token-level definitions in both `src/engine/system/item_code_lookup_a.cpp` and `src/engine/system/item_code_lookup_b.cpp`, satisfying C++ ODR name-lookup rules (both functions byte-match `0xe0/0xe0`).
  - **`codex-c022 F05` (`func_0018d280`):** Replaced pointer subtraction `(uintptr_t)(addr + alignment - 1)` in `src/engine/system/vram_allocator_allocate_slot.c:42` with integer arithmetic `((uintptr_t)addr + (uintptr_t)(alignment - 1)) & ~(uintptr_t)(alignment - 1)` (`0x158/0x158` byte-exact match; zero backward pointer arithmetic).
  - **`codex-c022 F06` (`func_001911f0`):** Removed `src/nw4c/snd/snd_command_opcode_39_sync.c` (union punning across `StreamEvent` deferred to a header-split checkpoint).
  - **`codex-c022 F07` & `F09`:** Corrected the frozen compiler-profile summary below (`middleware` = ARMCC 4.1 b791 `-O3 -Otime`; `sdk` = ARMCC 4.1 b791 `-O2`; `game` = ARMCC 5.04 b82 `-O3 -Otime`) and stated `[INFERENCE]` reproducing-profile provenance accurately without overclaiming original build/archive identity.
  - **`codex-c022 F08`:** Explicitly recorded local C++ view qualifications in §3 below.

## 1. Counts, Verification & Qualifications

- **Models:** Frozen `docs/GATES.md` **v1.22**; **`armlink5-inline-branchnop-v6`** + **`anonymous-string-records-v1`** (`model_transition_required: false`).
- **Net Phase 2 credit:** **+50** new functions / **+10,244 B** (`+0.91%`) across **47** new units (`30` pure C, `17` C++).
  - Base (`seq 21: c021-pkg2-bound-display-contracts-r5`): **2,883 functions / 338,704 B** (`30.24%`) across **2,807 units**.
  - Resulting (`seq 22`): **2,933 functions / 348,948 B** (`31.15%`) across **2,854 units**.
- **Review-required footprint (`accept.new_functions`):** **50 functions** (the 50 brand-new credited functions in the 47 new units; `0` reopened units, `0` `removed_review_callers`).
- **Frozen compiler profiles (`config/compiler_profiles.json`) across the 47 new units:**
  - `21` `game` (ARMCC 5.04 b82 `-O3 -Otime`)
  - `23` `middleware` (ARMCC 4.1 b791 `-O3 -Otime`)
  - `3` `sdk` (ARMCC 4.1 b791 `-O2` — see §2 below)
- **Zero vtable / RTTI definitions:** `readelf -sW` confirms **0 defined `_ZTV`, `_ZTI`, or `_ZTS` symbols** across all 47 compiled objects (three C++ units carry only weak undefined `_ZTI*` references from existing base headers: `src/nw4c/font/font_Font_GetCharStrmReader_wchar.cpp`, `src/nw4c/lyt/lyt_text_box_set_font.cpp`, and `src/nw4c/snd/snd_stream_read_adpcm_seek.cpp`).
- **Linker rewrites (`3` units, `0` removed callees):**
  - `src/nw4c/snd/snd_command_opcode_09.c` (`func_001913fc`): `1` `branchnop` on `func_00191458`.
  - `src/game/dev/dev_stub20_scene_enter.cpp` (`func_001e7db0`) and `src/game/dev/dev_stub05_scene_enter.cpp` (`func_001ebf18`): `2` `inline_nop` sites each on real existing `func_001ef884` (both sites marked `[INFERENCE]` in source).
- **`tools/interfaces.py check --allow-unchecked-cpp`:** `0` disagreements, `0` policy warnings, `0` non-C++ unchecked.
- **`tools/argcheck.py`:** `0` new/changed `(function, kind, registers, site)` tuples relative to finalized Seq 21 (`193` unchanged baseline tuples).
- **Preserved `ORIGINAL BUG:` comments (`13` new units):** `src/game/title/title_bottom_logo_select.c`, `src/game/title/title_top_logo_select.c`, `src/hwr/hwr_get_char_class_mask.c`, `src/hwr/hwr_deduplicate_rough_candidates.c`, `src/nw4c/snd/snd_stream_read_adpcm_seek.cpp`, `src/nw4c/snd/snd_stream_load_seek_info.c`, `src/engine/system/item_code_lookup_a.cpp`, `src/engine/system/item_code_lookup_b.cpp`, `src/game/record/record_mountain_set_marker.c`, `src/game/title/title_bottom_logo_prepare.c`, `src/nw4c/snd/snd_curve_eval.c`, `src/game/dev/dev_stub20_scene_enter.cpp`, and `src/game/dev/dev_stub05_scene_enter.cpp`.

## 2. `sdk`-Profiled Units (`3` Units — Reproducing ARMCC 4.1 b791 `-O2` Profile)

`[INFERENCE]` Three new units reproduce byte-exact under the frozen `sdk` profile (ARMCC 4.1 b791 `-O2`) and mismatch the tested `game` and `middleware` profiles. Reproducing under `sdk` is compiler-match evidence for this profile, not standalone proof of original SDK build tooling or prebuilt archive provenance:

| Function | Source | Reproducing Profile | Subsystem |
|---|---|---|---|
| `func_0014b17c` | `src/sdk/snd/ndsp_worker_start.cpp` | `sdk` | `nn::ndsp` worker startup |
| `func_001c5c7c` | `src/sdk/math/math_atan2_fidx.c` | `sdk` | `nn::math::Atan2FIdx` |
| `func_0017dff4` | `src/nw4c/snd/snd_curve_eval.c` | `sdk` | Attenuation curve table lookup (`18` existing `sdk`-profiled units in `src/nw4c/snd/`) |

## 3. Code-Generation / Typing Qualifications

- `[INFERENCE]` Local C++ struct views in `src/nw4c/lyt/lyt_text_box_set_font.cpp` (`TextBoxView`), `src/nw4c/snd/snd_seq_player_set_track_param.cpp` (`SeqPlayer`/`SeqTrack`), `src/nw4c/snd/snd_SequenceTrack_InitParam.cpp` (`SequenceTrackParamState`), `src/nw4c/snd/snd_sound_archive_open_stream.cpp` (`SoundArchiveFull`), `src/engine/archive/save_fs_transfer_chunk.cpp` (`SaveStream`), and `src/engine/system/item_code_lookup_{a,b}.cpp` (`ItemNode`/`ItemNodeRef`/`ItemCodeInfo`) are qualified local views whose complete native class identities remain unrecovered.
- `src/sdk/snd/dsp_load_component.c` (`func_00185050`) forwards the `const void *buffer` parameter declared by `include/game/service_runtime.h:275` into `func_0013e770`'s `void *` IPC buffer slot (`include/game/service_state.h:331`) and passes `(unsigned char *)&data_00242afc.published` (`signed char` in `service_runtime.h`) as the byte output pointer.
