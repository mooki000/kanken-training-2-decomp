# Known Issues — `c025-w4-zero-hdr-r4`

## Scope Summary

`c025-w4-zero-hdr-r4` supersedes `c025-w4-zero-hdr-r2` on top of finalized **Seq 23 (`c023-zero-header-wave2-r5`, `44a7c479c`)** after resolving every finding raised by independent blind reviews `codex-c025-r2-a` and `codex-c025-r2-b`:

- **Resolved `codex-c025-r2-a F01` (blocker):** `src/sdk/fs/fs_service_object_dispatch_attr.cpp` (`func_00193234`) now indexes the mounted object as canonical `ServiceList` (`static_cast<ServiceList *>(memory)->remainder + 18`), matching the accepted resolver `src/retries/func_0018fa44.cpp` (`&bss_004b47d0`, declared `extern struct ServiceList bss_004b47d0` in `include/game/service_list.h`).
- **Resolved `codex-c025-r2-b F01` (blocker):** `func_00193234` and its `func_0012da18` declaration now type the two character-buffer pointer parameters as `char *` and `const char *`, matching downstream `func_0018f7f4` (`include/game/property_text.h:33`) and original caller stack-buffer addresses (`0x001122cc`).
- **Resolved `codex-c025-r2-a F02` (minor):** Expanded the `ORIGINAL BUG` note in `src/nw4c/snd/snd_stream_buffer_pool_setup_0014919c.cpp` and §3 below to state that if `end_ptr` marks the end of the backing array and the block descriptors request more space than available, `ptr += stride` can advance beyond one-past-the-end before the final bounds check.
- **Resolved `codex-c025-r2-b F02` (minor):** Documented the `volatile short *` pointer access qualification in `src/nw4c/snd/snd_SequenceSoundPlayer_InitGlobalVariables.c` and §4 below.

It adds **13** brand-new, zero-header-edit translation units (**10** pure C, **3** C++) contributing **+13** brand-new functions and **+2,128 B** (`+0.19%`) under **`armlink5-inline-branchnop-v6` + `anonymous-string-records-v1`** — with **0** `config/names.json` edits, **0** revised headers, **0** modified existing units, **0** moves, **0** `removed_review_callers`, and **0** model transitions.

## 1. Counts, Verification & Qualifications

- **Models:** Frozen `docs/GATES.md` **v1.22**; **`armlink5-inline-branchnop-v6`** + **`anonymous-string-records-v1`** (`model_transition_required: false`).
- **Net Phase 2 credit:** **+13** new functions / **+2,128 B** (`+0.19%`) across **13** new units (`10` pure C, `3` C++).
  - Base (`seq 23: c023-zero-header-wave2-r5`): **2,943 functions / 349,980 B** (`31.25%`) across **2,864 units**.
  - Resulting (`seq 24`): **2,956 functions / 352,108 B** (`31.44%`) across **2,877 units**.
- **Review-required footprint (`accept.new_functions`):** **13 functions** (`0` reopened units, `0` `removed_review_callers`).
- **Frozen compiler profiles (`config/compiler_profiles.json`) across the 13 new units:**
  - `7` `game` (`ARMCC 5.04 b82 -O3 -Otime`): `func_001c2020`, `func_00170dc0`, `func_00179e5c`, `func_00193234`, `func_00177bf4`, `func_00137154`, `func_001af304`.
  - `5` `middleware` (`ARMCC 4.1 b791 -O3 -Otime`): `func_0018c9d4`, `func_00185d74`, `func_0013420c`, `func_0014744c`, `func_0014919c`.
  - `1` `sdk` (`ARMCC 4.1 b791 -O2 -Otime` `[INFERENCE]`): `func_00138e78` (`src/sdk/fs/fs_mount_read_entries.c`). `[INFERENCE]` Reproducing under `sdk` is compiler-match evidence for this frozen profile, not standalone proof of original SDK archive provenance.
- **Zero vtable / RTTI symbols:** `readelf -sW` confirms **0 defined `_ZTV`, `_ZTI`, or `_ZTS` symbols** AND **0 weak undefined `_ZTI*` references** across all 13 compiled objects.
- **Linker rewrites:** **0** (`0` `inline_nop`, `0` `inline_insn`, `0` `branchnop`, `0` removed callees).
- **Interface audits (`tools/interfaces.py`):**
  - **Checkpoint-ledger audit** (`tools/interfaces.py check --allow-unchecked-cpp --matches accept/c025-w4-zero-hdr-r4/matches.json`): **exit `0`** (`2,877` units, `0` disagreements, `0` policy warnings, `0` non-C++ unchecked).
  - **Unqualified all-source audit** (`tools/interfaces.py check --allow-unchecked-cpp`): **exit `1`** solely due to `2` inherited, uncredited pre-existing C++ files (`src/checkpoint10/func_001c7760.cpp` and `src/checkpoint10/func_001c8a40.cpp`) containing `INTEGRATOR:` markers (`0` disagreements, `0` policy warnings).
- **`tools/argcheck.py`:** `0` new/changed `(function, kind, registers, site)` tuples relative to finalized Seq 23 (`193` unchanged baseline tuples).
- **`tools/readability_report.py --check`:** `exit 0`.

## 2. ARMCC Compiler-Extension Intrinsics (`1` Unit — `docs/rulings/2026-10-17-armcc-extensions.md`)

| Function | Source | ARMCC Extensions Used | Purpose |
|---|---|---|---|
| `func_00185d74` | `src/nw4c/snd/snd_worker_thread_stop.c` | `__svc` (`svcWaitSynchronization1`, `svcCloseHandle` via shared `include/ctr/svc.h`), `__schedule_barrier()` | Waits on and closes the CTR thread handle through shared `include/ctr/svc.h`, and preserves the original store ordering between `worker->lock.depth` and `worker->running`. |

No other unit in `c025-w4-zero-hdr-r4` uses `__svc`, CP15 named-register variables, or ARMCC compiler intrinsics (`0` `#pragma`, `0` `__asm`). Standard C89/C++ `register` storage-class hints appear in `func_00185d74`, `func_00138e78`, and `func_0014919c` to match original register coloring.

## 3. Preserved `ORIGINAL BUG:` Qualifications (`11` Units)

All **11** new units that faithfully reproduce original unchecked null, bounds, wraparound, or underflow behavior carry explicit `ORIGINAL BUG:` comments in source (`[INFERENCE]` gameplay reachability is unproved):

1. `src/sdk/gx/gx_gl_release_texture_binding.c` (`func_0018c9d4`): `binding` is not null-checked before dereferencing fields.
2. `src/game/ability/ability_icons_prepare.c` (`func_001c2020`): `handles`, `bss_00290e98[index]`, and `func_0017a818` result are not null-checked before dereferencing `table->count` and calling `func_0017a968((struct DisplayObject *)object, ...)`.
3. `src/engine/layout/message_layout_set_slot_enabled.c` (`func_00170dc0`): `layout` is not null-checked and `index` is not bounds-checked against `layout->entries`.
4. `src/game/question/choice_panel_select_mode_slot.c` (`func_00179e5c`): `self` is not null-checked before accessing `flag78` and `slots[slot]`.
5. `src/sdk/fs/fs_service_object_dispatch_attr.cpp` (`func_00193234`): `target` and `memory` returned by `func_0018fa44` are not null-checked before accessing `handle` and `ServiceList::remainder + 18`.
6. `src/nw4c/snd/snd_worker_thread_stop.c` (`func_00185d74`): `worker` is not null-checked and `svcCloseHandle` `CtrResult` is discarded.
7. `src/engine/layout/utf16_append_bounded.c` (`func_00177bf4`): `destination` and `source` are not null-checked; `capacity - length` wraps unsigned when existing length exceeds `destination_bytes / 2`; trailing NUL write can land one unit past buffer end when `length` reaches 0.
8. `src/nw4c/font/text_writer_calc_string_rect.cpp` (`func_0013420c`): `writer`, `bounds`, and `text` are not null-checked; `do-while` invokes `func_00186afc` at least once even when `length <= 0`.
9. `src/engine/layout/quad_slot_owner_destroy.c` (`func_001af304`): `owner` is not null-checked before indexing `owner->slots[i]`.
10. `src/sdk/fs/fs_mount_read_entries.c` (`func_00138e78`): `object`, `out_count`, and `memory` are not null-checked; `list->count - offset` wraps unsigned when `offset > list->count`.
11. `src/nw4c/snd/snd_stream_buffer_pool_setup_0014919c.cpp` (`func_0014919c`): `pool` and `start_ptr` are not null-checked; `(block_size + 3u)` wraps if `block_size > 0xfffffffcu`; end-of-range check runs after already mutating all three block lists; `[INFERENCE]` if `end_ptr` marks the end of the backing array and the block descriptors request more space than available, `ptr += stride` can advance beyond one-past-the-end before the final bounds test, limiting standard-C++ failure-path pointer-arithmetic semantics.

## 4. Code-Generation / Typing / Licensing Qualifications

- `src/nw4c/snd/snd_SequenceSoundPlayer_InitGlobalVariables.c` (`func_0014744c`): shared header `include/game/sequence.h` declares `extern short bss_004b8984[]` (non-volatile), while this unit accesses it via a `volatile short *` pointer (consistent with public NW4C `nw/snd/snd_SequenceSoundPlayer.h`'s `volatile s16` global variables; removing `volatile` changes ARMCC code generation and mismatches). `[INFERENCE]` Byte equality alone does not prove whether the original global declaration was volatile.
- `src/nw4c/snd/snd_stream_buffer_pool_setup_0014919c.cpp` (`func_0014919c`) includes NintendoWare4Ctr public header `nw/ut/ut_LinkList.h` (pinned commit `15ddb5632db5a6f0d2f46e3827fc78df468684bd`, carries `SPDX-License-Identifier: GPL-3.0-only` citing `src/nw4c/LICENSE.txt` and `THIRD_PARTY.md`), uses only inline `nw::ut::LinkList` iteration (`0` external `LinkListImpl` calls), and performs pointer alignment/bounds checks via `<stdint.h>` `uintptr_t`/`intptr_t` arithmetic.
- `[INFERENCE]` Local struct/class views in `func_0014919c`, `func_0013420c`, `func_00193234`, and `func_001af304` reproduce exact code generation without establishing complete native class identities.
- `config/names.json` is unchanged relative to finalized Seq 23 (`0` additions, `0` removals).
