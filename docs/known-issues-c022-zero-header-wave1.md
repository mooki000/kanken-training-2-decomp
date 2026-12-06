# Known Issues — `c022-zero-header-wave1`

## Scope Summary

`c022-zero-header-wave1` applies cleanly on top of finalized **Seq 21 (`c021-pkg2-bound-display-contracts-r5`, `a476fda02`)**.
It adds **50** brand-new, zero-header-edit translation units (**31** pure C, **19** C++) contributing **+53** brand-new functions and **+10,544 B** (`+0.94%`) under **`armlink5-inline-branchnop-v6` + `anonymous-string-records-v1`**:

- **Zero header edits (`0` revised headers)** — all 50 new units compile cleanly against the existing finalized Seq 21 headers.
- **Zero modified existing units (`0` revised units)** and **zero moves (`0` moves)** and **zero `config/names.json` edits**.
- **Zero R1 removed-callee callers (`0` `removed_review_callers`)** and **no linker-model transition (`model_transition_required: false`)**.
- **Pre-prepare hygiene curation:** Five candidate units from the upstream zero-header staging packs were intentionally held out for future header-unified checkpoints (`snd_worker_thread_instance.c` function-pointer cast, `exam_asset_holder_instance.cpp` destructor return contract, `visual_owner_draw_single_digit.c` `DisplayObject`→`BoundDisplayObject` downcast, `widget_controller_set_slot_text.c` `TrainingWidget` cast, and `font_TextWriterBase_ctor.c` `TextWriterState` layout expansion). `record_mountain_set_marker.c` and `display_configure_textured_quad.c` were updated to access `&event->bound` / `&object->bound` directly without casts, and `snd_stream_read_adpcm_seek.cpp` consumes the canonical C++ `PacketStream` class in `include/game/memory.h`.

## 1. Counts, Verification & Qualifications

- **Models:** Frozen `docs/GATES.md` **v1.22**; **`armlink5-inline-branchnop-v6`** + **`anonymous-string-records-v1`** (`model_transition_required: false`).
- **Net Phase 2 credit:** **+53** new functions / **+10,544 B** (`+0.94%`) across **50** new units (`31` pure C, `19` C++).
  - Base (`seq 21: c021-pkg2-bound-display-contracts-r5`): **2,883 functions / 338,704 B** (`30.24%`) across **2,807 units**.
  - Resulting (`seq 22`): **2,936 functions / 349,248 B** (`31.18%`) across **2,857 units**.
- **Review-required footprint (`accept.new_functions`):** **53 functions** (the 53 brand-new credited functions in the 50 new units; `0` reopened units, `0` `removed_review_callers`).
- **Compiler profiles across the 50 new units:** `22` `game` (ARMCC 5.04 `-O3 -Otime`), `25` `middleware` (ARMCC 5.04 `-O2`), `3` `sdk` (ARMCC 4.1 b791 — see §2 below).
- **Zero vtable / RTTI definitions:** `readelf -sW` confirms **0 defined `_ZTV`, `_ZTI`, or `_ZTS` symbols** across all 50 compiled objects (three C++ units carry only weak undefined `_ZTI*` references from existing base headers: `src/nw4c/font/font_Font_GetCharStrmReader_wchar.cpp`, `src/nw4c/lyt/lyt_text_box_set_font.cpp`, and `src/nw4c/snd/snd_stream_read_adpcm_seek.cpp`).
- **Linker rewrites (`4` units, `0` removed callees):**
  - `src/nw4c/snd/snd_command_opcode_39_sync.c` (`func_001911f0`): `1` `branchnop` on `func_001912b0`.
  - `src/nw4c/snd/snd_command_opcode_09.c` (`func_001913fc`): `1` `branchnop` on `func_00191458`.
  - `src/game/dev/dev_stub20_scene_enter.cpp` (`func_001e7db0`) and `src/game/dev/dev_stub05_scene_enter.cpp` (`func_001ebf18`): `2` `inline_nop` sites each on real existing `func_001ef884` (both sites marked `[INFERENCE]` in source).
- **`tools/interfaces.py check --allow-unchecked-cpp`:** `0` disagreements, `0` policy warnings, `0` non-C++ unchecked.
- **`tools/argcheck.py`:** `0` new/changed `(function, kind, registers, site)` tuples relative to finalized Seq 21 (`193` unchanged baseline tuples).
- **Preserved `ORIGINAL BUG:` comments (`13` new units):** `src/game/title/title_bottom_logo_select.c`, `src/game/title/title_top_logo_select.c`, `src/hwr/hwr_get_char_class_mask.c`, `src/hwr/hwr_deduplicate_rough_candidates.c`, `src/nw4c/snd/snd_stream_read_adpcm_seek.cpp`, `src/nw4c/snd/snd_stream_load_seek_info.c`, `src/engine/system/item_code_lookup_a.cpp`, `src/engine/system/item_code_lookup_b.cpp`, `src/game/record/record_mountain_set_marker.c`, `src/game/title/title_bottom_logo_prepare.c`, `src/nw4c/snd/snd_curve_eval.c`, `src/game/dev/dev_stub20_scene_enter.cpp`, and `src/game/dev/dev_stub05_scene_enter.cpp`.

## 2. `sdk`-Profiled Units (`3` Units — ARMCC 4.1 CTR-SDK / Prebuilt Archive Provenance)

Three new units use the `sdk` (ARMCC 4.1 b791) profile because their original codegen (`vcmpe.f32` float comparison rather than ARMCC 5.04's `vmov r1, s0; cmp r1, #0x40000000`, and CTR-SDK `nn::snd`/`nn::math` archive idioms) authentically comes from ARMCC 4.1 prebuilt Nintendo SDK / NintendoWare archives:

| Function | Source | Profile | Subsystem |
|---|---|---|---|
| `func_0014b17c` | `src/sdk/snd/ndsp_worker_start.cpp` | `sdk` | CTR-SDK `nn::ndsp` worker startup |
| `func_001c5c7c` | `src/sdk/math/math_atan2_fidx.c` | `sdk` | CTR-SDK `nn::math::Atan2FIdx` |
| `func_0017dff4` | `src/nw4c/snd/snd_curve_eval.c` | `sdk` | Prebuilt ARMCC 4.1 `libnw_snd.a` attenuation curve lookup (`18` existing `sdk`-profiled units in `src/nw4c/snd/`) |

## 3. Code-Generation / Typing Qualifications

- `src/nw4c/snd/snd_command_opcode_39_sync.c` (`func_001911f0`) uses a union sharing the exact `StreamEvent` queue-link prefix (`next`, `opcode`, `serial`, `start`) before opcode-`0x39`'s payload fields (`mode`, `param`), matching the polymorphic ring-buffer event queue in `include/game/stream_manager.h`.
- `src/sdk/snd/dsp_load_component.c` (`func_00185050`) forwards the `const void *buffer` parameter declared by `include/game/service_runtime.h:275` into `func_0013e770`'s `void *` IPC buffer slot (`include/game/service_state.h:331`) and passes `(unsigned char *)&data_00242afc.published` (`signed char` in `service_runtime.h`) as the byte output pointer.
