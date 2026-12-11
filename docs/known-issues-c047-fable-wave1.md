# Known issues — `c047-fable-wave1`

## Scope

Functions checkpoint for the staged matches of three author lanes of 2026-12-10: fable-lane1 (CTR-SDK lock and
event words), fable-lane2 (`nw::gfx::RenderContext::ActivateFog`) and opus-lane2 (the
`MeshRenderer::RenderSeparateDataShape` package). **Base:** `dbcebbb52` (packaged `c046-wave6`, landing) on
finalized seq 38 (`c045-astra-wave-r2`, finalize `98b917059`). Every gate and the candidate build compose
`config/matches.json` (seq 38) **plus** the candidate files of c046 and this checkpoint, in that order: 3,166
units, 3,251 functions. This checkpoint shares no function, unit, move or name key with c046 and lands after it;
it is rebased if c046 changes. `config/names.json` is c046's file plus this checkpoint's bindings (below).

**Seq 36–38 check.** No new, revised or deleted unit of this checkpoint is a source or destination of
c040-r4's, c042-r3's or c045-r2's moves; every revised unit is edited at its seq 38 path, and none of them is
among c046's revised units. The 65 R1 rows (below) keep their caller paths in this composition.

Proposes **10 new functions / 1,320 bytes** and **1 move** (`func_001306c8`, no new credit). This is a candidate,
not finalized credit. Frozen profiles only: 6 middleware, 2 sdk, 2 game; these are successful selections, not
uniqueness or historical compiler claims. Linker `armlink5-inline-branchnop-v20`, literals
`anonymous-string-records-v1`. Over the composed base (3,241 / 443,804 B) the candidate is **3,251 / 4,545
functions (71.53%), 445,124 / 1,120,082 B (39.74%)**. By lane: fable-lane1 8 / 456 B, fable-lane2 1 / 424 B,
opus-lane2 1 / 440 B. Sizes are catalogue extents (`config/catalogue.json`). No v22-only item.

## New functions

| Function | Bytes | Profile | Source | Notes and qualifications |
|---|---:|---|---|---|
| `func_0012e560` | 24 | middleware | `src/sdk/os/os_critical_section_initialize.cpp` | Lock word reset to 1 (free, no waiters) with `atomic_assign`. Prototype `sound_controller.h`. |
| `func_0012e620` | 24 | middleware | `src/sdk/os/os_func_0012e620.cpp` | [INFERENCE] Lock word atomically cleared to 0. Prototype `service_runtime.h`. |
| `func_00136714` | 24 | middleware | `src/sdk/os/os_func_00136714.cpp` | Byte-identical code to `func_0012e560` (two functions in the image). No `include/` prototype and no credited caller; parameter type [INFERENCE] from the twin. |
| `func_00186424` | 48 | middleware | `src/sdk/os/os_func_00186424.cpp` | [INFERENCE] Try-enter: 1 becomes -1 and reports 1, else 0. Output-shaping: the refusing `TakeUpdater` compares with the literal 1 and takes the new value as a member (a literal new value is not hoisted, 10 rows). Prototype `service_lock.h`. |
| `func_0019ec14` | 80 | middleware | `src/sdk/os/os_light_event_try_wait.cpp` | [INFERENCE] LightEvent try-wait (1 stays set; 0 consumed to -1). Output-shaping: `CompareAndSwapUpdater` records the value before its test and tests `x == comparand` with the store inside (early-return form 5-6 rows); caller written `if (... != 0) return 0; return 1;` (6 rows otherwise). Reproduces the original's unused r4 push. Prototype `command_group.h`. |
| `func_00145da8` | 96 | middleware | `src/sdk/os/os_func_00145da8.cpp` | [INFERENCE] Steps the count toward zero; wakes every waiter when the word then reads -1. Output-shaping: the `ExclusiveWord` is built in the `atomic_update` argument (a named local: 2 rows); the two-level `arbitrate` with a by-value `ArbitrationTimeout` (header, below). Prototype `audio_voice.h`. |
| `func_00182280` | 84 | sdk | `src/sdk/os/os_critical_section_leave.cpp` | [INFERENCE] Lock leave: negates the held count and wakes one waiter when the result is above 1 (tail-called by `func_0019ea6c` and `func_00195cfc`). Output-shaping: the free `load_exclusive`/`store_exclusive` wrappers in a `for (;;)` loop with a named local (under -O2 an `ExclusiveWord` object stays in memory, 22 rows; a do/while over the raw status, 2 rows). No `include/` prototype. |
| `func_001863b0` | 76 | sdk | `src/sdk/os/os_critical_section_release_all.cpp` | [INFERENCE] Same release, waking every waiter unconditionally. Output-shaping: the negated value passed straight to the store (a named local puts it in r2, 3 rows). Prototype `service_lock.h`. |
| `func_0013f19c` | 424 | game | `src/nw4c/gfx/gfx_RenderContext_ActivateFog.cpp` | `nw::gfx::RenderContext::ActivateFog()`, pinned upstream `gfx_RenderContext.cpp:409` body unchanged (two debug-only assertions omitted; SPDX and dated modification notice). Matches only against the shared `nn::math::Clamp` definition (below). Tail-called from `0x001384a0`. |
| `func_00123e70` | 440 | game | `src/nw4c/gfx/gfx_MeshRenderer_RenderSeparateDataShape.cpp` | `nw::gfx::MeshRenderer::RenderSeparateDataShape(Model*, ResSeparateDataShape, s32)`, pinned upstream `gfx_MeshRenderer.cpp:105` (assertions omitted). Output-shaping: the shape test is `shape.ptr() == NULL` (upstream `!shape.IsValid()` tests before the register saves; commented). The caller sets r0-r3 (argcheck), as the four-register retail signature reads. |

**Moved (no new credit):** `func_001306c8`, 240 B, game, from the C view `src/checkpoint10/func_001306c8.c`
(file-local `struct RenderContext`/`RenderShader` views; deleted) to `src/nw4c/gfx/gfx_RenderContext_RenderPrimitive.cpp`,
native `nw::gfx::RenderContext::RenderPrimitive(ResPrimitive)` (pinned upstream `gfx_RenderContext.cpp:690`,
assertions omitted). Output-shaping: the per-stream `internal::NWUseCmdlist(m_CommandCache, m_CommandCacheSize)`
is written out with a direct `nn::nstd::ARMv6::MemCpy` call and the cursor advance (through the two-level
`nw::os::MemCpy` chain the size goes to r2 first; retail loads it straight into r8); commented, listed in the
modification notice. Its only caller is the new `func_00123e70`; leaving the C view in place would have given
an accepted C provider a native alias.

No new function or revised unit carries an `ORIGINAL BUG:` comment.

## Shared exclusive-access header (new) and the lock family

`include/game/exclusive_access.h` holds the one definition of the helpers fable-lane1 had repeated in each of
its eight units, and the accepted `ExclusiveWord` class (until now defined only in
`src/checkpoint10/collect-r2/func_0011359c.cpp`):

- one `extern "C"` declaration each of `data_00243128` (the address-arbiter handle; the same `CtrHandle` type as
  the existing declaration in `src/models/func_0010be58/func_0010be58.c`) and of `CTR_SVC_ArbitrateAddress` (the
  existing names.json label of the 24-byte svc 0x22 assembly wrapper at `0x00185108`, classified, not C).
  `include/ctr/svc.h` is left alone: it documents raw `__svc` calls only and deliberately has no 0x22 entry;
- `ExclusiveWord` (signed load/store over an `unsigned *` word; value conversions at the intrinsic boundary, no
  pointer casts), `atomic_update(ExclusiveWord, Updater &)` (refuse path `__clrex`), `AssignUpdater` +
  `atomic_assign` (three users), the free `load_exclusive`/`store_exclusive` for the two `sdk`-profile users;
- `arbiter()` (const-reference getter), `arbitrate(word, type, value, long long)` (one level, `sdk` users),
  `ArbitrationTimeout`, `arbitrate_on` and `arbitrate(word, type, value, ArbitrationTimeout)` (two levels,
  `func_00145da8`).

Why two of each pair: measured in this checkout, both `sdk` users mismatch with the free wrappers defined on
`ExclusiveWord` and with the two-level arbitration (code and pool words shift), and 5 of the 6 `middleware`
users mismatch with `ExclusiveWord` defined on the free wrappers (store status r3 instead of ip; an extra saved
register in `func_0019ec14`), while `func_00145da8` mismatches with the one-level arbitration, a reference
timeout, or the handle read in the inner level. Each
pair is commented as output-shaping in the header. Unique updaters (`TakeUpdater`, `CompareAndSwapUpdater`,
`StepUpdater`) and the two different `negate_counter` loops stay in their units.

**Names (rule 13).** Every lock-family function keeps its address name. Lane 1 had defined `0x00182280` under
the names.json label `CTR_OS_CriticalSectionLeave`; that label (and `CTR_OS_CriticalSectionInitialize`
`0x0012e560`, `CTR_OS_LightEventTryWait` `0x0019ec14`) is a project name on a CTR-SDK internal, so the
definition uses `func_00182280`; the labels themselves are unchanged existing entries. The helper and class
names are the project's, neutral and descriptive; none is emitted, and the header says no CTR-SDK identity is
claimed. The lane's by-value timeout class was named `TimeSpan` with `GetNanoSeconds()`, the spelling of the
CTR-SDK class `nn::fnd::TimeSpan` without its identity; it is renamed `ArbitrationTimeout`/`get()` (no codegen
change). `ExclusiveWord` keeps its accepted name.

**Profiles.** These are CTR-SDK `os` routines, but six match only under `middleware` (ARMCC 4.1 -O3 -Otime;
under `sdk` the updater object stays in memory, under `game` the store status is r2) and two only under `sdk`
(under `middleware` and `game` `func_00182280` compiles to 0x50 bytes and `func_001863b0` to 0x48, against
0x54 and 0x4c). Frozen profiles, successful selections only.

**Lock word.** The words are `unsigned state` in `game/stream_manager.h` (`StreamCriticalSection`,
`SignalState`); the counter arithmetic is signed, so the helpers convert values, never pointers.
`func_0019ec14` and `func_00145da8` compare `(int)` of the word directly.

## Shared layouts and revised interfaces

- `include/game/exclusive_access.h`: **new** (above). Includers: the eight new units and `func_0011359c.cpp`.
- `include/nn/math.h`: the declaration `template <typename T> T Clamp(T, T, T);` becomes the one shared
  definition, a plain function template **without the `inline` keyword** and with the nested-ternary body the
  accepted `func_0019576c` unit already used. Commented as written for this project (CTR-SDK `nn::math` is not in
  the pinned upstream) and as output-shaping: with `inline`, ARMCC 5.04 expands it at parse time and both users
  mismatch (`func_0019576c` 56 rows, ActivateFog 99); without it the automatic inliner expands it and both
  MATCH. fable-lane2's table (`scratch/workers/fable-lane2/NOTES.md`): every `inline` form and every
  if/else-if, two-if or if/else+ternary body mismatches `func_0019576c` (25-56 rows) and, as a plain template,
  ActivateFog (72-73 rows), so the shared body is the nested ternary, not an if/else form. Its users are
  `nw/ut/ut_Color.h` (the FloatColor conversions and `Clamp` members) and `func_0019576c`.
- `include/game/runtime_type_initializers.h`: drops `extern const RuntimeTypeInfo data_00242e28;` (its only
  user was `func_002143bc.cpp`, which now defines that object as `nw::gfx::SkeletalModel::s_TypeInfo`).

## Revised existing units (in place, re-MATCH)

| Source | Functions | Profile | Change |
|---|---|---|---|
| `src/checkpoint10/collect-r2/func_0011359c.cpp` | `func_0011359c` | game | Local `ExclusiveWord` removed; uses the header class. Its load/store are now signed, so `(int)word.load()` / `word.store(0u - (unsigned)value)` become `word.load()` / `word.store(-value)` (`value > 0`, no overflow). The accepted `(unsigned *)state` view of the `int *` parameter (`synchronization.h` prototype) is unchanged. |
| `src/nw4c/ut/ut_float_color_to_pica_u32.cpp` | `func_0019576c` | game | Its private `nn::math::Clamp` body (defined after the uses, `inline`) removed in favour of the header definition; dated modification line added. Unchanged it no longer compiles (redefinition). |
| `src/checkpoint10/collect-r2/func_002143bc.cpp` | `func_002143bc` | game | Defines `nw::gfx::SkeletalModel::s_TypeInfo(&data_00242e20)` instead of `data_00242e28` (same object, `0x00242e28`); includes `nw/gfx/gfx_SkeletalModel.h`. The static initializer symbol changes with the unit (`__sti___17_func_002143bc_cpp_4e0d8d74` → `..._2e5c4683`, same address, all 0x18 bytes MATCH). The path is kept: the initializer symbol embeds the file name, and moving it would bind a project-chosen file name. The parent `data_00242e20` stays address-named ([INFERENCE] `Model::s_TypeInfo`). |
| `src/sdk/gx/gx_frame_buffer_flush_invalidate.c` | `func_00193a8c` | game | Comment only (c046 unit): it cited the deleted `src/checkpoint10/func_001306c8.c` as another `(unsigned *)data_00242fc8` user; it now names the native word view instead. Same object bytes. |

Removed: `src/checkpoint10/func_001306c8.c` (move above).

## Name bindings

**+11 / −1** keys (2,516 → 2,526). Every added name is an exact upstream mangled name of the pinned NintendoWare4Ctr
`15ddb5632`, bound by a matched body or a call relocation in one; line citations checked against the pinned tree.

| Name | Address | Evidence |
|---|---|---|
| `_ZN2nw3gfx13RenderContext11ActivateFogEv` | `0013f19c` | `gfx_RenderContext.cpp:409`; matched body (0x1a8). |
| `_ZN2nw3gfx12MeshRenderer23RenderSeparateDataShapeEPNS0_5ModelENS0_3res20ResSeparateDataShapeEi` | `00123e70` | `gfx_MeshRenderer.cpp:105`; matched body (0x1b8). |
| `_ZN2nw3gfx13RenderContext15RenderPrimitiveENS0_3res12ResPrimitiveE` | `001306c8` | `gfx_RenderContext.cpp:690`; matched body (0xf0); call target of `gfx_MeshRenderer.cpp:153`. |
| `_ZN2nw3gfx13RenderContext30SetModelMatrixForSkeletalModelEPNS0_13SkeletalModelE` | `001308a0` | call at `gfx_MeshRenderer.cpp:121` in `00123e70`; declared `gfx_RenderContext.h:201`. |
| `_ZN2nw3gfx13RenderContext22SetModelMatrixForModelEPNS0_5ModelE` | `001307b8` | call at `gfx_MeshRenderer.cpp:124`; declared `gfx_RenderContext.h:199`. |
| `_ZN2nw3gfx12MeshRenderer16SetMatrixPaletteEPNS0_13SkeletalModelENS0_3res15ResPrimitiveSetEi` | `001303a8` | call at `gfx_MeshRenderer.cpp:150`; defined `gfx_MeshRenderer.cpp:359`. |
| `_ZN2nw3gfx8internal17NWCopyVec3ReverseEPfPKf` | `0018e254` | declared `include/nw/gfx/gfx_CommandUtil.h:241`; called at `:354` (`NWSetVertexUniform3fv`, inlined into `00123e70`). |
| `_ZN2nw3gfx8internal21NWCopyMtx34WithHeaderEPfPKfj` | `0018e184` | declared `gfx_CommandUtil.h:238`; reached through `ShaderProgram::SetUniversal` inlined into `00123e70`. |
| `_ZN2nw3gfx8internal17FastWordCopyAsm_6EPjS2_` | `0018423c` | `include/nw/gfx/gfx_MemoryUtil.h:13-14` (`DECL_SUB`), `:18` (`DECL_SUB(6)`); reached from `ShaderProgram::FlushUniform` in `001306c8`. Assembly routine: a name, not C credit. |
| `_ZN2nw3gfx13SkeletalModel10s_TypeInfoE` | `00242e28` | `NW_UT_RUNTIME_TYPEINFO` in `include/nw/gfx/gfx_SkeletalModel.h:18`; the `ut::DynamicCast<SkeletalModel*>` walk (`gfx_MeshRenderer.cpp:115`) in `00123e70` compares against it. |
| `__sti___17_func_002143bc_cpp_2e5c4683` (replaces `..._4e0d8d74`) | `002143bc` | initializer of the revised `func_002143bc.cpp` (above). |

None of the call-target names had a C definition or declaration in `src/` or `include/` once `func_001306c8.c` is
gone (`func_0018423c` survives only in the revised comment). The six call-target bindings are evidenced by the
in-place link of the matched bodies (relocations resolved to those addresses), not by matched bodies of their own.
No lock-family name is added (above). `readability_report.py --check`: PASS.

## Reopened R1 callers and compiler qualifications

Every `include/` change reopens all removed-helper callers: the **65** of the composed base (63 credited at seq 38
plus c046's two panel constructors), **65 rows / 29,056 B**; this checkpoint adds none. Each row is **QUALIFIED
[INFERENCE]**: the discarded callee symbol and source identity are witnessed by our separate compiled object and
exact caller comparison, not a symbol read back from the linked image. In the candidate build receipt every
linker-rewrite row (332 functions), every U1/special-member record and the one literal-rebinding unit equal
c046's composed build `pk-c046-wave6-s38-try1` (seq 38 + c046) in caller, rule, offset, target, word, removed symbol and size
(only global link section indices shift by one after the removed unit, and object paths). Columns: caller,
source, removed helper(s) with byte offsets in the caller.

| Caller | Source | Removed helper and call offsets |
|---|---|---|
| Caller | Source | Removed helper and call offsets |
|---|---|---|
| `func_0010be58` | `src/models/func_0010be58/func_0010be58.c` | `result_failure_bits` (inline_insn: +0x24) |
| `func_00112628` | `src/models/linear_buffer/func_00112628.c` | `InitializeLinearBufferAllocator` (inline_insn: +0xc) |
| `func_00112b5c` | `src/models/linear_buffer/func_00112b5c.c` | `InitializeLinearBufferAllocator` (inline_insn: +0xc) |
| `func_001131d4` | `src/models/linear_buffer/func_001131d4.c` | `InitializeLinearBufferAllocator` (inline_insn: +0xc) |
| `func_00134190` | `src/wave20/func_00134190.cpp` | `destroy_text_writer_copy` (inline_nop: +0x60) |
| `func_0013f06c` | `src/models/func_0013f06c/func_0013f06c_unbound.cpp` | `frame_heap_release_lock` (inline_nop: +0xc); `frame_heap_release_unlock` (inline_nop: +0x90) |
| `func_0015f890` | `src/models/func_0015f890/func_0015f890.cpp` | `completeTextResourceDestruction` (inline_nop: +0x1c) |
| `func_0015f8f0` | `src/game/scenes/scene_12_question_setup.cpp` | `tier4_page_count` (inline_insn: +0x34); `r41279_item_identifier` (inline_insn: +0x12c, +0x148); `tier4_panel_set_answer_id` (inline_insn: +0x13c) |
| `func_00161650` | `src/game/scenes/scene_12_exit_impl.cpp` | `release_choice_transient` (inline_nop: +0x48) |
| `func_001616f8` | `src/game/scenes/scene_12_init.cpp` | `TU924_page_count` (inline_insn: +0x4c); `TU924_reset_prompts` (inline_nop: +0x74) |
| `func_00167284` | `src/wave19/func_00167284.c` | `register_animation_state_cleanup` (inline_nop: +0x34) |
| `func_001686dc` | `src/game/scenes/scene_11_question_setup.cpp` | `tier4_page_count` (inline_insn: +0x74); `tier4_item_hint_id` (inline_insn: +0x1c4); `r41279_item_identifier` (inline_insn: +0x250, +0x26c); `tier4_panel_set_answer_id` (inline_insn: +0x260) |
| `func_00168d14` | `src/models/func_00168d14/func_00168d14.c` | `set_character_panel_minimum` (inline_insn: +0x8c) |
| `func_00169018` | `src/models2/training_visibility/func_00169018.c` | `r41279_item_category` (inline_insn: +0x44) |
| `func_001690a8` | `src/game/question/question_handwriting_refresh_item.c` | `tier4_item_hint_id` (inline_insn: +0x34, +0x60); `tier4_item_hint_detail_text` (inline_insn: +0x44, +0x54); `tier4_item_name_count` (inline_insn: +0xf8, +0x114, +0x150) |
| `func_0016e270` | `src/wave12/func_0016e270.cpp` | `register_prompt_manager_cleanup` (inline_nop: +0x64) |
| `func_00171208` | `src/game/menu/my_kanken_fade_out_start.cpp` | `set_scene_index` (inline_insn: +0x4) |
| `func_00171994` | `src/game/training/training_fade_out_start.cpp` | `set_scene_index` (inline_insn: +0x4) |
| `func_00172e00` | `src/models/func_00172e00/transition-qualified-removed.cpp` | `set_completion` (inline_insn: +0x4) |
| `func_00173078` | `src/checkpoint12/intake-r29/final_func_00173078/func_00173078.cpp` | `item_page_kind` (inline_insn: +0x40) |
| `func_001730ec` | `src/models/func_001730ec/func_001730ec_removed.c` | `w19_item_category` (inline_insn: +0x40); `w19_item_value` (inline_insn: +0x54) |
| `func_00176e24` | `src/engine/scene/scene_release_components.c` | `release_deferred_list20` (inline_nop: +0x10); `release_deferred_list16` (inline_nop: +0x1c) |
| `func_00179ad8` | `src/game/question/question_choice_text_controller.c` | `tier4_item_hint_id` (inline_insn: +0x40, +0x6c); `tier4_item_hint_detail_text` (inline_insn: +0x50, +0x60); `tier4_page_count` (inline_insn: +0x108); `tier4_item_name_count` (inline_insn: +0x1a4, +0x1f4) |
| `func_001819f4` | `src/wave18/func_001819f4.c` | `register_drawing_input_cleanup` (inline_nop: +0x34) |
| `func_00185bfc` | `src/wave7/func_00185bfc.c` | `register_stream_manager_cleanup` (inline_nop: +0x34) |
| `func_00185d1c` | `src/wave4/func_00185d1c.c` | `register_object_manager_cleanup` (inline_nop: +0x34) |
| `func_001916e8` | `src/wave7/func_001916e8.c` | `register_stream_manager_cleanup` (inline_nop: +0x34) |
| `func_001a00f8` | `src/models/func_001a00f8/func_001a00f8.c` | `r4040_transition_active` (inline_insn: +0x28) |
| `func_001a0250` | `src/game/scenes/scene_07_init.cpp` | `initialize_selector` (inline_nop: +0xb8); `initialize_handle_panel` (inline_nop: +0xc4); `initialize_category_panel` (inline_nop: +0xf8) |
| `func_001a2814` | `src/models/func_001a2814/func_001a2814_tu.cpp` | `tu441_update_secondary` (inline_nop: +0x38) |
| `func_001a3ee0` | `src/models/func_001a2814/func_001a2814_tu.cpp` | `tu441_transition_active` (inline_insn: +0x28) |
| `func_001a40bc` | `src/game/scenes/scene_09_init.cpp` | `initialize_selector` (inline_nop: +0x84); `initialize_handle_panel` (inline_nop: +0x90); `initialize_category_panel` (inline_nop: +0xc4) |
| `func_001a8048` | `src/models/transition_setters/func_001a8048_value_setter.c` | `transition_active` (inline_insn: +0x28) |
| `func_001a8224` | `src/game/scenes/scene_08_init.cpp` | `initialize_selector` (inline_nop: +0x74); `initialize_handle_panel` (inline_nop: +0x80); `initialize_category_panel` (inline_nop: +0xb4) |
| `func_001ab680` | `src/game/scenes/scene_10_flow.cpp` | `tier4_pageset_set_content` (inline_insn: +0x5a8, +0x6bc) |
| `func_001ac040` | `src/game/scenes/scene_10_init.cpp` | `initialize_selector` (inline_nop: +0x64); `initialize_handle_panel` (inline_nop: +0x70); `initialize_category_panel` (inline_nop: +0x94) |
| `func_001ae908` | `src/game/common/touch_panel_constructors.cpp` | `_ZN14InputRectangleC1Effff` (inline_insn: +0x94) |
| `func_001b0978` | `src/game/scenes/scene_04_init.cpp` | `initialize_handle_panel` (inline_nop: +0x15c); `initialize_category_panel` (inline_nop: +0x180) |
| `func_001b48c8` | `src/checkpoint10/func_001b48c8.c` | `register_sound_resource_cache_cleanup` (inline_nop: +0x34) |
| `func_001b6310` | `src/game/common/touch_panel_constructors.cpp` | `_ZN14InputRectangleC1Effff` (inline_insn: +0x94) |
| `func_001b8424` | `src/game/dictionary/kanji_dict_detail_step.c` | `tier4_menu_row_selected` (inline_insn: +0x334, +0x348) |
| `func_001b8908` | `src/models/func_001b8908/func_001b8908_removed.cpp` | `L034_set_input_enabled` (inline_insn: +0x40, +0x1c8); `L034_get_selected` (inline_insn: +0x1d0, +0x1e4) |
| `func_001b8c14` | `src/game/scenes/scene_15_init.cpp` | `initialize_selector` (inline_nop: +0xb0); `initialize_handle_panel` (inline_nop: +0xc8); `initialize_category_panel` (inline_nop: +0x130) |
| `func_001b9f18` | `src/models/func_001b9f18/func_001b9f18.cpp` | `scene_drawing_state` (inline_insn: +0x204) |
| `func_001ba338` | `src/game/scenes/scene_02_init.cpp` | `initialize_user_geometry` (inline_nop: +0xc0) |
| `func_001bbfc4` | `src/game/scenes/scene_16_detail_update.cpp` | `tier4_menu_row_selected` (inline_insn: +0x1c8, +0x1dc) |
| `func_001bc5ac` | `src/game/scenes/scene_16_init.cpp` | `set_message_layout_ready` (inline_insn: +0x70); `initialize_selector` (inline_nop: +0xbc); `initialize_handle_panel` (inline_nop: +0xd4); `initialize_category_panel` (inline_nop: +0x13c) |
| `func_001bd68c` | `src/models/func_001bd68c/func_001bd68c.cpp` | `r41262_drawing_state` (inline_insn: +0x204) |
| `func_001bdc7c` | `src/game/scenes/scene_17_init.cpp` | `initialize_selector` (inline_nop: +0x64); `initialize_handle_panel` (inline_nop: +0x7c) |
| `func_001c09e8` | `src/game/user/user_setup_name_input_update.c` | `scene_drawing_state` (inline_insn: +0x218) |
| `func_001c21c8` | `src/game/menu/menu_calendar_view_get_instance.cpp` | `register_display_collection_cleanup` (inline_nop: +0x8c) |
| `func_001ddde4` | `src/models/func_001ddde4/func_001ddde4.c` | `r41279_item_identifier` (inline_insn: +0x68); `r41279_item_category` (inline_insn: +0x128, +0x164) |
| `func_001ddfb4` | `src/game/question/question_handwriting_toggle_answer_view.c` | `r41279_item_category` (inline_insn: +0xb4); `r41279_item_identifier` (inline_insn: +0x218, +0x234); `tier4_panel_set_answer_id` (inline_insn: +0x228) |
| `func_001de2c0` | `src/game/question/question_prompt_header_init.c` | `tier4_page_count` (inline_insn: +0x38); `r41279_item_category` (inline_insn: +0x1e4) |
| `func_001dfcb0` | `src/game/training/training_item_category_step.c` | `r41279_item_category` (inline_insn: +0xa4) |
| `func_001e0afc` | `src/models/func_001e0afc/training_initialize_grouped_reset.cpp` | `TU924_page_count` (inline_insn: +0xb0); `TU924_reset_prompts` (inline_nop: +0x170); `TU924_reset_optional` (inline_nop: +0x228) |
| `func_001e30a0` | `src/game/training/question_handwriting_input_step.c` | `scene_drawing_state` (inline_insn: +0x13c) |
| `func_001e52a8` | `src/game/extra/name_edit_input_update.c` | `r41262_drawing_state` (inline_insn: +0x288) |
| `func_001e5d38` | `src/models2/counted_resources/func_001e5d38.cpp` | `w19_item_category` (inline_insn: +0x40) |
| `func_001e6df8` | `src/game/common/item_page_set_populate.c` | `set_item_page_limit` (inline_insn: +0xdc) |
| `func_001eade0` | `src/wave18/func_001eade0.cpp` | `register_style_owner_cleanup` (inline_nop: +0xc0) |
| `func_001ed874` | `src/models/func_001ed874/func_001ed874.cpp` | `initialize_selector` (inline_nop: +0x118); `initialize_handle_panel` (inline_nop: +0x124); `initialize_category_panel` (inline_nop: +0x164) |
| `func_001f580c` | `src/checkpoint10/func_001f580c_default.c` | `register_resource_service_lock_cleanup` (inline_nop: +0x14) |
| `func_00214d18` | `src/sdk/apt/apt_static_init.c` | `register_waitable_handle_cleanup` (inline_nop: +0x44) |
| `func_00216518` | `src/wave20/func_00216518.cpp` | `destroy_text_writer_copy` (inline_nop: +0x60) |

The unchanged `func_0015f890` explicitly installs the `ItemPage` dispatch table at `00223508` (`func_00172f50`
consumes the destructor slot): qualified project-side table reconstruction, not proof of the historical C++
type or a new native vtable alias. Existing removed or folded helper meanings remain inferred.

Extension inventory: the eight lock-family units use `__ldrex`, `__strex` and `__clrex` (approved intrinsics,
`docs/rulings/2026-10-17-armcc-extensions.md`) through `include/game/exclusive_access.h`; the revised
`func_0011359c` keeps its direct `__clrex`. No new `__forceinline`, `__inline`, `__declspec(noinline)`,
`__softfp`, `__weak`, `__svc`, CP15 register, register pinning or asm in any new or revised unit or header.
Reopened unchanged R1 callers that keep a direct `__forceinline`: `func_001b8908`, `func_001bdc7c`, `func_001c09e8`,
`func_001e52a8`, `func_001b8424`; `func_00214d18` keeps `__schedule_barrier()`. Each such row is QUALIFIED.

## Model uses, retained defects, and ABI adjudication

**v20 and literal v1.** No new linker-rewrite row, literal rebinding or U1 record: the candidate build's records
equal `pk-c046-wave6-s38-try1` (above). The new functions have none.

**argcheck** (composed ledger, flock'd): exits 2 with a review list, as c046's composed run on seq 38;
summary 3,251 functions, 103 issues, 60 flagged, 592 notes (c046: 3,241 / 103 / 60 / 593). Compared per function
with c046's run (declaration lines ignored): no new issue or note; the ten new functions have none. The one
removed note is the C view's `func_001306c8` `declared_inputs_not_observed: r1` (its two-parameter C prototype is
gone; the native unit is C++, unchecked like every C++ unit).

**interfaces:** 3,166 units, 2,047 checked, 1,119 unchecked for C++ declarations; 0 disagreements, 0 policy
findings (ODR agreement covers the header classes).

**Command cursor (inherited, disclosed).** `data_00242fc8` is declared `unsigned char *` in `game/command_buffer.h`
and `game/material.h`, and the same address as `unsigned *__cb_current_command_buffer` in
`nw/gfx/gfx_GlImplement.h`. Before this checkpoint the native view was referenced by
`src/checkpoint10/collect-r2/light_position.cpp` and `src/nw4c/gfx_GraphicsDevice.cpp`; the three new native gfx
units add references through the pinned command helpers, and the deleted C view `func_001306c8.c` was one of
the byte-view users. Ten objects of the candidate build reference `data_00242fc8`. Unifying the two is a
separate contract change; not attempted.

## Targets not packaged

| Function | Bytes | Lane | Reason |
|---|---:|---|---|
| `func_001927b8` | 100 | fable-lane1 | **Dropped.** Arena constructor: matches only by storing the lock word through a unit-local `store_interlocked(volatile unsigned int *, ...)`, while the shared `StreamCriticalSection::state` model stays non-volatile. That gives one word two access models (rules 7-8) and steers scheduling with a qualifier the type does not carry; the lane's evidence is binary only (re-reads in the unmatched `0x0018221c`/`0x0019ea6c`), and the faithful model (a volatile field in `stream_manager.h`) changes every accepted user. It also adds C++ members to the project C struct `MemoryArena` for SDK start-up code. |
| `_ZN2nw3lyt4PaneC1EPKNS0_3res4PaneE` (`0x0016b120`) | 296 | fable-lane1 | **Held** by the integrator: calls `Pane::Init` (`0x001405f4`) natively while its accepted provider is the C view `src/checkpoint10/c5f4_final2.cpp` (rule 6); needs an `nn/math.h` `MTX34() {}` overlay. |
| `MmlParser::CommandProc` (`0x001f30ec`) | - | fable-lane2 | Not a staged match: an experiment blocked by the linker model (null D1/D0 vtable cells) and opaque `nw::snd` driver layouts (lane MANIFEST `remaining`); its `snd_CurveLfo.h`/`snd_MoveValue.h` overlays are not packaged. |

The lanes' near misses (`remaining` in each MANIFEST) are not matches and are not listed here.

## Gates (composed seq 38 + c046 + c047)

- `tools/match.py` (frozen profiles, v20, literal v1; R1 helper units as `--extra-source`): **MATCH** for all
  11 candidate units (10 new functions + the moved `func_001306c8`), the 4 revised units, all 63 R1 caller units
  (65 rows), all 58 includers of `runtime_type_initializers.h`, all 808 includers of `nn/math.h` and the 9 of
  `exclusive_access.h` (candidates + `func_0011359c`).
- `tools/interfaces.py check --allow-unchecked-cpp`: as above, 0 disagreements, 0 policy findings.
- `tools/argcheck.py` (flock'd): as above; no new finding.
- `tools/readability_report.py --check`: PASS.
- One serialized fresh candidate build on this composition, `pk-c047-fable-wave1-s38-try1`: **PASS, 3,251 /
  4,545 functions; 445,124 / 1,120,082 B**; credited extents exact, `code.bin` and recompressed ExeFS `.code`
  identical; its receipt's header hashes equal the committed headers. Earlier compositions also passed:
  seq 37 + c045-r2 + c046 (`pk-c047-fable-wave1-try2`; `-try1` predates a comment-only and declaration-order
  edit of `exclusive_access.h`).
- `git diff --check` clean; no ROM bytes, keys, disassembly or compilers committed.

## Header-dependent units

Three changed or new headers; unique transitive includers in the candidate build (per-unit header hashes):
**817 units**.

| Header | Candidate includers |
|---|---:|
| `include/nn/math.h` | 808 |
| `include/game/runtime_type_initializers.h` | 58 |
| `include/game/exclusive_access.h` (new) | 9 |

The full per-header lists are in the packager's private `scratch/pk/c047/includers.json`.

## Post-review corrections (seq 40 finalize)

Both blind reviews (`claude-c047-a`, `claude-c047-b`) returned `PASS_WITH_QUALIFICATIONS` with no blocker or major finding. Open items, none with a byte effect, fixed in a following checkpoint:

- **b-F01:** `include/game/exclusive_access.h` declares the CTR-SDK svc 0x22 wrapper at `0x00185108` under its project label `CTR_SVC_ArbitrateAddress`, and three units reference that symbol; it should be declared as `func_00185108` like the other SDK internals here.
- **a-F02:** two different unit-local helpers are both named `negate_counter` (`os_critical_section_leave.cpp` returns the value, `os_critical_section_release_all.cpp` returns nothing); one is renamed.
- **a-F03:** the rewritten comment in `func_0011359c.cpp` cites `src/sdk/func_0010be14.c`, which the r002 re-homing moved to `src/sdk/os/os_mutex_try_lock.c`.
- **Notes:** the caller-contract note count is 590, not 592; the R1 table repeats its header row; the base text describes seq 37/38, while the landed parent is the seq 39 finalize; two notices say debug assertions are omitted although some are kept, and the MeshRenderer upstream line range is off by one; the `StepUpdater` comment says "toward zero" although 0 becomes −1 (the wake case); `func_0011359c` keeps its accepted `(unsigned *)` cast despite the header's "no pointer casts" comment, and `func_0010be58.c` keeps a duplicate `extern` of `data_00243128`; three newly credited addresses keep `CTR_OS_*` labels marked `unmatched_function` in `config/names.json`, as 84 credited addresses already do.
