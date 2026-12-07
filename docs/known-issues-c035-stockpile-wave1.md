# Known Issues — `c035-stockpile-wave1`

## Scope & Summary

`c035-stockpile-wave1` is prepared on top of finalized **Seq 28 (`c031-wave4-hwr-misc-r3`, `571d54855`)**
plus the docs-only commits through `0f61a0b71` and the unfinalized `c033-stockpile-nw4c` commits through
`cc967099e`, under the unchanged live models **`armlink5-inline-branchnop-v20` +
`anonymous-string-records-v1`**. It combines three packaged stockpile checkpoints into one review cycle,
because every header revision reopens the same removed-helper (R1) callers:

- **`c033-stockpile-nw4c`, revised** to answer `claude-c033-a` (FAIL) and `claude-c033-b`
  (PASS_WITH_QUALIFICATIONS): `8` native NW4C lyt/gfx functions, `764 B`.
- **`c034-deferred-contracts`** (packet `d0fb1c266`): `7` deferred-contract functions, `2,184 B`.
- **`c032-stockpile-game`** (packet `65f6bb7ef`): `20` game/engine functions, `7,072 B`, and `2` moves.

It lands **`35`** brand-new Phase 2 functions, **`+10,020 B`** (per-function sizes from
`config/catalogue.json`). If finalized as prepared, progress would move from `3,100 / 4,545` functions
(`68.21%`) and `402,524 / 1,120,082 B` (`35.94%`) to **`3,135 / 4,545` (`68.98%`)** and
**`412,544 / 1,120,082 B` (`36.83%`)**. These are projected candidate totals, not LIVE progress; the
packager's candidate build `pk-c035-stockpile-wave1-try1` reports exactly these credited totals
(`PASS`, `code.bin` and ExeFS `.code` identical).

**Review footprint: `96` functions** = `35` new + `2` moved (`func_00166f20`, `func_001e8810`) + `12`
revised existing units' functions + `47` reopened unchanged R1 callers. The composed ledger has `53` R1
callers: the `48` of Seq 28 (one of them, `func_001bd68c`, is also revised) and `5` new ones
(`func_00214d18`, `func_00171208`, `func_00171994`, `func_001b8424`, `func_001e30a0`).

### New functions

| Function | Size | Profile | Source | Packet |
| --- | ---: | --- | --- | --- |
| `func_00143318` | 16 B | `game` | `src/nw4c/lyt/lyt_ResourceAccessor_ctor.cpp` | c033 |
| `func_001ce8f4` | 76 B | `game` | `src/nw4c/lyt/lyt_Layout_CreateAnimTransform_res.cpp` | c033 |
| `func_001cc444` | 136 B | `game` | `src/nw4c/lyt/lyt_TextureContainer_FindTextureByName.cpp` | c033 |
| `func_001cceb8` | 104 B | `game` | `src/nw4c/lyt/lyt_ArcResourceAccessor_GetTexture.cpp` | c033 |
| `func_001f1610` | 76 B | `middleware` | `src/nw4c/lyt/lyt_Material_GetTevStageAry.cpp` | c033 |
| `func_001c7760` | 200 B | `game` | `src/nw4c/gfx/gfx_ResTextureMapper_SetupTexture.cpp` | c033 |
| `func_001c5e4c` | 84 B | `game` | `src/nw4c/gfx/gfx_FragmentLight_Initialize.cpp` | c033 |
| `func_001c93c8` | 72 B | `game` | `src/nw4c/gfx/gfx_Camera_Initialize.cpp` | c033 |
| `func_0016fcdc` | 556 B | `game` | `src/game/menu/menu_calendar_slot_show_pos.c` | c034 |
| `func_001c32f4` | 556 B | `game` | `src/game/user/user_select_top_slot_show_pos.c` | c034 |
| `func_00111114` | 264 B | `game` | `src/engine/archive/ecd_copy_buffer.c` | c034 |
| `func_00104e9c` | 244 B | `game` | `src/engine/archive/ecd_copy_worker_start.cpp` | c034 |
| `func_00103674` | 292 B | `game` | `src/engine/audio/audio_manager_start_loader_thread.cpp` | c034 |
| `func_00214d18` | 132 B | `sdk` | `src/sdk/apt/apt_static_init.c` | c034 |
| `func_001f2b04` | 140 B | `middleware` | `src/nw4c/snd/snd_archive_reader_read_wave_archive_info.cpp` | c034 |
| `func_00142a58` | 308 B | `game` | `src/sdk/apt/apt_capture_and_transfer_display.c` | c032 |
| `func_0016e874` | 176 B | `game` | `src/engine/layout/motion_state_evaluate.c` | c032 |
| `func_00173fb4` | 196 B | `game` | `src/game/common/visual_owner_activation.c` | c032 |
| `func_001779ec` | 152 B | `game` | `src/engine/layout/item_controller_set_record_visibility.c` | c032 |
| `func_001bbc50` | 388 B | `game` | `src/game/dictionary/idiom_dict_search_and_refresh.c` | c032 |
| `func_001b5cc0` | 284 B | `game` | `src/game/common/character_panel_position_slot.cpp` | c032 |
| `func_001ea0cc` | 256 B | `game` | `src/game/common/visual_owner_draw_single_digit.c` | c032 |
| `func_0019576c` | 264 B | `game` | `src/nw4c/ut/ut_float_color_to_pica_u32.cpp` | c032 |
| `func_001c21c8` | 184 B | `game` | `src/game/menu/menu_calendar_view_get_instance.cpp` | c032 |
| `func_00170a20` | 480 B | `game` | `src/engine/layout/display_create_textured_quad.c` | c032 |
| `func_001e30a0` | 464 B | `game` | `src/game/training/question_handwriting_input_step.c` | c032 |
| `func_00161240` | 1,040 B | `game` | `src/game/question/question_choice_step.c` | c032 |
| `func_001b8424` | 1,252 B | `game` | `src/game/dictionary/kanji_dict_detail_step.c` | c032 |
| `func_001632ac` | 208 B | `game` | `src/game/exam/exam_scene_sub_dispatch.c` | c032 |
| `func_001c2a34` | 336 B | `game` | `src/game/menu/main_menu_calendar_prepare.cpp` | c032 |
| `func_00171208` | 96 B | `game` | `src/game/menu/my_kanken_fade_out_start.cpp` | c032 |
| `func_00171994` | 96 B | `game` | `src/game/training/training_fade_out_start.cpp` | c032 |
| `func_001e958c` | 296 B | `game` | `src/engine/layout/list_controller_release.cpp` | c032 |
| `func_001e9f70` | 176 B | `game` | `src/engine/layout/list_controller_destroy.cpp` | c032 |
| `func_001ea6d8` | 420 B | `game` | `src/engine/layout/visual_owner_align_items.c` | c032 |
| **Total (35)** | **10,020 B** | | | c033 `764 B` + c034 `2,184 B` + c032 `7,072 B` |

New uncredited R1 helper units (`functions: []`, removed by the linker model):
`src/models/object_registration/waitable_handle.c` (`register_waitable_handle_cleanup`, c034) and
`src/models/func_00171208/scene_index_setter.c` (`set_scene_index`, c032).

### Moves (reopened, bodies unchanged)

- `func_00166f20` (224 B): `src/game/common/visual_owner_set_active.c` -> `src/game/common/visual_owner_activation.c`.
  `func_00173fb4` inlines it, so both share one translation unit (a separate TU calling it does not match).
- `func_001e8810` (292 B): `src/engine/layout/layout_resource_runtime_001e8810.cpp` -> `src/engine/layout/list_controller_release.cpp`.
  `func_001e958c` is the natural `for (index < 20) func_001e8810(screen, index)` loop with the call inlined.

Both old units leave the ledger.

## Revisions From `c033-stockpile-nw4c` (Answering `claude-c033-a` & `claude-c033-b`)

- **`claude-c033-a F01` (blocker; `TextureInfo::m_Format` width).** Reverted to the upstream 8-bit
  `u8 m_Format`, followed by an explicit `u8 m_Padding[3]` tail member (`[INFERENCE]` spelling, the same
  spelling the header already uses for explicit padding elsewhere). Evidence checked against the original:
  `lyt::LoadTexture` (`0x001cbc10`) builds its success result with halfword zeroing of the two `TexSize`
  members (`+0x08..+0x0e`), an `stm` of the first two words, word stores of the packed sizes at
  `+0x08`/`+0x0c` and **`strb r8, [r0, #0x10]`** for the format (its failure path writes `+0x00..+0x0e`
  only), so the field is a byte and nothing writes `+0x11..+0x13`; the 5-word whole-record copies in
  `func_001cc444`/`func_001cceb8` need those tail bytes to be a member (upstream `u8` alone copies
  17 bytes through `memcpy`). `sizeof(TextureInfo)` stays `20` and every
  offset is unchanged. With this header `func_001cc444` (`0x88`), `func_001cceb8` (`0x68`) and the only
  other accepted `TextureInfo` user `func_001cbfdc` (`src/wave18/func_001cbfdc.cpp`,
  `nw::lyt::DeleteTexture`, `0x74`) re-MATCH. The dated GPL-3.0 §5(a) notice in
  `include/nw/lyt/lyt_Types.h` now states this form and its evidence. Because no constructor writes
  `m_Padding`, the record copies are marked `ORIGINAL BUG:` (below).
- **`claude-c033-a F02` / `claude-c033-b F01` (major; reopened R1 scope denied).** This document lists all
  `53` R1 callers of the composed ledger (`47` reopened unchanged), with the R1 provenance, the
  `func_0015f890` dispatch table and the four `__forceinline` callers, in the sections below.
- **`claude-c033-a F03` / `claude-c033-b F02` (minor; names evidence offset).** The
  `_ZN2nw3lyt19ArcResourceAccessor10GetTextureEPKc` evidence now says address point `+0x10` (GetFont is
  `+0x0c` `0x001ccf78`, LoadTexture `+0x14` `0x001cc24c`); re-read from `0x00224128`.
- **`claude-c033-a F04` / `claude-c033-b F03` (minor; explicit-this alias for `ResTexture::Setup`).**
  `func_001c7760` now makes the upstream member call `setupTexture.Setup(allocator, graphicsFile)` on the
  canonical `nw::gfx::res::ResTexture` (`include/nw/gfx/res/gfx_ResTexture.h`) and re-MATCHes (`0xc8`, plus
  the uncredited runtime COMDAT `__ARM_common_memcpy4_5`). `config/names.json` binds
  `_ZN2nw3gfx3res10ResTexture5SetupEPNS_2os10IAllocatorENS1_15ResGraphicsFileE` to `0x001c74e8`
  (`[INFERENCE]`): its sole catalogue caller is `0x001c76d4` inside `func_001c7760`, and its body reads the
  texture data's type-info word, calls the matching cell of the five-entry hook table `data_002434fc` (the
  accepted empty hook `func_001c8890` is cell `+0x0c`, `data_00243508`) and returns `RESOURCE_RESULT_OK`,
  the upstream typeInfo switch over `s_TextureSetupTable`. No unit credits or defines `0x001c74e8`, so the
  binding has no conflict. The now-unused explicit-this alias header `include/game/texture_resource.h`
  (`func_001c74e8`, its only user was this unit) is removed, so the identity has one declaration path. The
  unit notice no longer claims a header shared with `func_001c8a40`, which includes only
  `game/texture_mapper.h` (the declaration of `func_001c7760` itself). The comment in the accepted
  `src/wave3/func_001c8890.c` still names the callee by address; it is unchanged.
- **`claude-c033-a F05` (note; profile choice).** Both profiles reproduce `func_001f1610` and
  `func_00143318`; the choices follow the nearest accepted native units of the same upstream file:
  - `func_00143318` (`game`): the accepted native `lyt_ResourceAccessor.cpp` unit (`LoadFont`
    `func_001cc2e8`) and its accepted caller, the native `ArcResourceAccessor` constructor
    (`src/nw4c/lyt_ArcResourceAccessor.cpp`, `func_0014055c`), are `game`, as is the address neighbour
    `src/nw4c/lyt_Arc.cpp` (`func_001432cc`).
  - `func_001f1610` (`middleware`): the adjacent accepted native const accessor of the same upstream
    offset chain, `GetBlendModePtr() const` (`func_001f165c`,
    `src/checkpoint10/collect-r2/func_001f165c_native_offset_chain.cpp`), is `middleware`. The sibling
    `func_001f15fc`/`func_001f16c4` are legacy `game` C views (inherited), and accepted lyt_Material units
    exist under both profiles (`lyt_Material__28bb0e7ddc14.cpp` `game`,
    `lyt_Material__af8d58ddba39.cpp` `middleware`), so this choice is `[INFERENCE]`; the bytes do not
    depend on it.
- **`claude-c033-a F06` (note; inherited).** The `ArcResourceAccessor` table `0x00224128` is also
  installed (`+0x04` cell) by the accepted deleting destructor `func_001ccfcc`
  (`src/wave18/func_001ccfcc.cpp`) through the C `FontManager` view and the opaque
  `const unsigned data_00224128[]` in `include/game/font_resource.h`, where the `+0x30` TextureContainer is
  a `PoolList`. Inherited and untouched: no new unit calls or defines it.
- **`claude-c033-a F07` / `claude-c033-b F04` (note; stale drafts).** The unledgered draft
  `src/checkpoint10/func_001c8a40.cpp` (an `INTEGRATOR:` marker, a local `extern "C"` redeclaration of
  `func_001c7760`, a duplicate of the accepted `src/nw4c/gfx/gfx_ResTextureMapper_Setup.cpp`) is removed.
  It appears in no `config/matches.json` (current or any past revision), no `accept/*/matches.json`,
  `prepare.json`, `selection.json`, `interfaces.json` or receipt, and not in `docs/progress-history.jsonl`;
  only earlier known-issues and review notes mention it. `c033` already removed its sibling
  `src/checkpoint10/func_001c7760.cpp` with the same evidence.
- **`claude-c033-a F08` / `claude-c033-b F05` (note; argcheck).** Re-run on this composed ledger; see the
  caller-contract section.
- **`claude-c033-b F06` (note; inherited legacy views).** Inherited and unchanged: the const Material
  accessors `func_001f15fc`/`func_001f16c4` keep C views; the FragmentLight table (`0x00223e3c`) holds the
  accepted type-info providers `func_001f014c` (`+0x08`) and `func_001f0164` (`+0x14`) and the
  explicit-this provider `func_001c5ea0` (`+0x28`); the Camera table (`0x00224068`) holds `func_001f0188`
  (`+0x08`) and `func_001f0164` (`+0x14`). (The `c033` document named `func_001f017c` here in error; that
  function is in neither table.) `ItemPageVTable` keeps its untyped `null_entry` cell. No new unit calls or
  redefines any of them.

`c033`'s other content is carried unchanged: its `12` `[INFERENCE]` `config/names.json` additions (native
names of `func_001ce8f4`, `func_001cc444`, `func_001cceb8` (evidence fixed per F03), `func_001f1610`,
`func_001c5e4c`, `func_001c93c8`; uncredited callees `RegistTexture` `0x001cc39c`,
`FragmentLight::CreateOriginalValue` `0x001c5f70`, `Light::CreateAnimGroup` `0x001c8e10`,
`Camera::StoreOriginal` `0x001c9410`, `Camera::CreateAnimGroup` `0x001c96c4`; the external
`_ZTVN2nw3lyt16ResourceAccessorE` `0x002240d4`), all checked against the original table cells and
catalogue call edges by both `c033` reviewers, and its seven other unit bodies (`func_001cc444` and
`func_001cceb8` gain only `ORIGINAL BUG:` comments).

## Contract Resolutions Carried From `c034-deferred-contracts`

1. **Slot types (`codex-c031-r2-a F02`, `F03`).** `DisplayRegistration` is not used by any new function.
   `func_0016fcdc` takes `struct DisplayHandle *const *`: its callers (`MainMenuScene_Update`,
   `func_0016f72c`) pass `MainMenuScene::small` (`+0x220`, `W17SmallCollection { DisplayHandle *handles[9]; }`),
   matching the 9-slot loop. `func_001c32f4` takes `struct AssetSlot *const *`: both calls in
   `UserSelectScene_Update` pass `UserSelectScene::slots3` (`+0x234`). No header edit and no cast.
   `codex-c031-r2-a F01` (ExamScene footer `DisplayRegistration` vs `WidgetSlot`) concerns exam units this
   checkpoint neither uses nor reopens.
2. **`func_00192c20` decoder arity (`codex-c031-r2-b F01`, c012 hold).** The provider reads only `r0`/`r1`
   (`r2` is overwritten by `add r2, r7, #7` before any read, `r3` is pushed for alignment, neither survives
   its internal `__aeabi_memclr4`). The accepted two-input contract in `include/game/runtime.h` is kept,
   now with this evidence; `func_00111114` is declared once there and `func_001110f0` drops its local `extern`.
3. **Thread-start contract.** One typed `struct ThreadStartOps { size; copy; destroy; invoke; }` and the
   start record `struct ThreadStartContext { destroy; invoke; function; storage; termination_argument; }`
   (moved from `input_device.h` into `runtime.h`) type the providers `func_001107b4` (copy),
   `func_001107d0` (destroy) and `func_001107c4` (invoke), the trampoline `func_0012d104` and the starters.
   `func_0019dd50` stores `ops[8]`/`ops[0xc]` at record `+0`/`+4`, the function at `+8` and the copied
   storage at `+0xc`; `func_0012d104` calls `invoke(function, storage)` then `destroy(storage)`;
   `func_001107c4` tail-calls the function with `r0 = *storage` and `r1 = storage` live, so the accepted
   thread functions keep their `(void *argument, void *context)` signature. The thread parameter really is
   a `void *` (no function-pointer casts, no punning). The C++ front end is `inline` code in the new
   `include/game/thread_start.h` (pointer-stack and fixed-array-stack overloads, one per starter's codegen).
4. **APT static initializer (`codex-c029-r9-a/b F01`, `F02`).** No `__aeabi_atexit`/`_ZN11OwnedHandleD1Ev`
   alias declarations. The two `ObjectDestructor`-compatible registrations (`func_00156dcc`,
   `func_001c5198`) call the accepted `func_00164ebc(void *, ObjectDestructor, void (*)(void))` with
   `func_00100000` as the image base; the `WaitableHandle` destructor `func_001c52bc` keeps its real type
   through the typed source-only R1 helper `register_waitable_handle_cleanup`. `data_00243014` is typed
   `struct WaitableHandle`.
5. **`func_001f2b04` provenance (`codex-c029-r3-b F05`).** Re-authored from the project's own analysis of
   the function's code; no upstream file is claimed and there is no THIRD_PARTY notice. `struct
   ArchiveStreamInfo` and `func_001f2030` are promoted into `include/game/archive_resource.h`, and
   `src/nw4c/snd/snd_func_001f2030.c` drops its local struct.

## Reopened Scope: Revised Units, Headers, Names and Removed Paths

### Revised existing units (`12` functions, `1,972 B`, all re-MATCH; all `game` profile)

| Function | Size | Source | Change | Packet |
| --- | ---: | --- | --- | --- |
| `func_001110f0` | 36 B | `src/engine/archive/archive_func_001110f0.c` | local `extern` of `func_00111114` -> `runtime.h` | c034 |
| `func_001107b4` | 16 B | `src/engine/system/sys_shared_engine_helper_a.c` | typed `ThreadStartOps::copy` provider (was a `WordProperty` view) | c034 |
| `func_001107c4` | 12 B | `src/engine/system/sys_shared_engine_helper_b.c` | typed `ThreadStartOps::invoke` provider (keeps `r1 = storage`) | c034 |
| `func_001107d0` | 4 B | `src/wave1/func_001107d0.c` | typed `ThreadStartOps::destroy` provider (`void **storage`) | c034 |
| `func_0012d104` | 68 B | `src/sdk/os/os_thread_entry_trampoline.c` | `ThreadStartContext` field names (`invoke`/`destroy`/`function`/`storage`) | c034 |
| `func_00110f1c` | 96 B | `src/engine/archive/archive_queue_thread_main.c` | comment only (`ThreadStartContext.function`) | c034 |
| `func_001f2030` | 60 B | `src/nw4c/snd/snd_func_001f2030.c` | local `ArchiveStreamInfo` -> `archive_resource.h` | c034 |
| `func_00146664` | 20 B | `src/sdk/apt/apt_func_00146664.c` | receiver `struct MappedMemoryBlock` (was a unit-local incomplete type); prototype in `memory_arena.h` | c032 |
| `func_001bd68c` | 696 B | `src/models/func_001bd68c/func_001bd68c.cpp` | `screen->recognized` -> `screen->query[0]` (same storage); also an R1 caller | c032 |
| `func_0017457c` | 220 B | `src/engine/layout/motion_screen_update_widgets.c` | drops local `extern` of `func_0016e874` (now credited) | c032 |
| `func_00176c6c` | 300 B | `src/engine/archive/archive_load_ecd_font_image.c` | drops local `extern` of `func_00170a20` | c032 |
| `func_001ae2e4` | 444 B | `src/game/record/record_statistics_panel_prepare.c` | drops local `extern` of `func_00170a20` | c032 |

Unchanged accepted definitions whose prototypes moved into headers (`func_0015fae4`, `func_00160298`,
`func_001601bc` -> `scene_classes.h`; `func_0016f4ec` -> `screen.h`; `func_00182198` -> `memory_arena.h`)
and the only other accepted `nw::lyt::TextureInfo` user `func_001cbfdc` re-MATCH; every accepted unit is
rebuilt by the full candidate build, which reproduces `code.bin`.

### Headers (`13` modified, `1` new, `1` removed)

- **`include/nw/lyt/lyt_Types.h`** (dated GPL-3.0 §5(a) notice): `TextureInfo` keeps `u8 m_Format` and gains
  `u8 m_Padding[3]` (see `claude-c033-a F01` above). The only `include/nw/...` change.
- `include/game/runtime.h`: `BufferOwner` tail `thread`/`stack`/`signal` at `+0xc20`/`+0xc28`/`+0x1c28`;
  `ThreadStartOps`/`ThreadStartContext`; provider, `func_0019dd50` and `func_00111114` prototypes; decoder
  arity note (c034). `func_0016e874` prototype moved here from `playback_screen.h` (c032). The two packets
  merged without conflict (disjoint hunks).
- `include/game/input_device.h`: `ThreadStartContext` moved out (c034).
- `include/game/font_resource.h`: stale `WordProperty` prototype of `func_001107b4` removed (c034).
- `include/game/task_runtime.h`: `worker0_*`, `init_*`, `loader_thread`/`loader_stack` fields over former
  reserved bytes (offsets annotated, total size unchanged); `func_0010a704` prototype; includes
  `waitable_handle.h` (c034).
- `include/game/waitable_handle.h`: `register_waitable_handle_cleanup` (R1 helper prototype, c034).
- `include/game/archive_resource.h`: `ArchiveStreamInfo`, `func_001f2030` (c034).
- New `include/game/thread_start.h`: C++ `inline` thread-start front end (c034).
- `include/game/scene_classes.h` (c032, layout-preserving): `IdiomDictionaryScene::query[8]` at `+0x4b0`
  (was `recognized` + reserved); `QuestionHandwritingScene::char_limit` (`+0xe0`) and `drawing_state`
  (`+0x3d0`); `QuestionChoiceScene` `states[3]`/`phase`/`reserveda8[2]` (was the unused `substates[6]`) and
  `audio_id` (`+0xd0`); `KanjiDictionaryScene::entries[450]` (`+0xcc..+0x44f`); `ExamScene`
  `stages[7]`/`selected`/`reservedb4[2]` (was `stages[10]`; `+0xb0` is reset to `-1` as a scalar by
  `func_001632ac`, and every use indexes `stages[depth]` with `depth` dispatched over `0..2`, or
  `stages[0]`/`stages[1]`); prototypes of `func_0015fae4`, `func_00160298`, `func_001601bc`.
- `include/game/w11_control.h` (c032): `W11jNumberFormat::flags` (`+0x08`), `W11jVisualNode::kinds[10]`
  (`+0x2e`) and `offset[2]` (`+0x88`) over former reserved bytes (sizes unchanged).
- `include/game/memory_arena.h` (c032): `func_00147f68`, `func_00146664`, `func_00182198` on
  `struct MappedMemoryBlock`.
- `include/game/playback_screen.h` (c032): `func_0016e874` prototype moved to `runtime.h`.
- `include/game/screen.h` (c032): `func_0016f4ec`, `func_00170a20` prototypes.
- `include/game/transition.h` (c032): `set_scene_index` (R1 helper) and `func_00171208`/`func_00171994`.
- **Removed `include/game/texture_resource.h`**: the explicit-this alias `func_001c74e8`, superseded by the
  native `ResTexture::Setup` binding (`claude-c033-a F04`); no remaining includer.
- None of these headers defines a partially opaque `*VTable` (`InputDeviceVTable`, `FontVTable` and
  `NameTableVTable` remain fully opaque, never defined).

### `config/names.json` (relative to Seq 28)

`+13` entries, `1` evidence correction, `0` removals or renames: the `12` `c033` entries (one with the
`claude-c033-a F03` offset fix) and `_ZN2nw3gfx3res10ResTexture5SetupEPNS_2os10IAllocatorENS1_15ResGraphicsFileE`
(`0x001c74e8`, `[INFERENCE]`). `c034` and `c032` add no names.

### Removed source paths

- `src/checkpoint10/func_001c7760.cpp` (`c033`) and `src/checkpoint10/func_001c8a40.cpp` (this revision):
  never-ledgered drafts (see `claude-c033-a F07`); no credited unit changes.
- `src/game/common/visual_owner_set_active.c`, `src/engine/layout/layout_resource_runtime_001e8810.cpp`:
  emptied by the two moves.

## Reopened Removed-Helper (R1) Callers

Every header change reopens every credited R1 caller (`accept.linker_review_summary` over-binds revised
headers), even where the caller source and its bytes are unchanged. The composed ledger has **`53`** R1
callers:

- **`47` reopened unchanged callers** (table below, all rows except `func_001bd68c`): caller and helper
  sources are byte-identical to the finalized Seq 28 record (checked against
  `docs/progress-history.jsonl` hashes for all `86` caller/helper paths), and every rewrite row equals
  Seq 28's receipt. All `48` Seq 28 rows re-MATCH with their helper sources passed as `--extra-source`.
- **`func_001bd68c`**: also a revised unit (c032 `query[0]`); its R1 row is unchanged.
- **`5` new R1 callers** (directly touched): `func_00214d18` (`register_waitable_handle_cleanup`, new
  helper unit), `func_00171208` and `func_00171994` (`set_scene_index`, new helper unit), `func_001e30a0`
  (accepted helper `scene_drawing_state`, `src/models/func_001b9f18/drawing_state.c`) and `func_001b8424`
  (accepted helper `tier4_menu_row_selected` x2, `src/game/common/menu_row_accessors.c`).

**Qualification for every R1 row (`[INFERENCE]`):** the selected `armlink5-inline-branchnop-v20` R1
rewrites establish the surviving instructions only, not the historical existence, identity or outlining of
the removed candidate-only helpers named in each row. No helper receives credit; every caller carries a
visible `[INFERENCE]` note.

| Function | Size | Profile | Caller source | Removed helper(s) (R1 rows) | Helper source(s) | Notes |
|---|---:|---|---|---|---|---|
| `func_0010be58` | 60 B | `game` | `src/models/func_0010be58/func_0010be58.c` | `result_failure_bits` (1 `inline_insn`) | `src/models/func_0010be58/result_failure_bits.c` |  |
| `func_00112628` | 36 B | `sdk` | `src/models/linear_buffer/func_00112628.c` | `InitializeLinearBufferAllocator` (1 `inline_insn`) | `src/models/linear_buffer/linear_buffer_allocator.c` |  |
| `func_00112b5c` | 36 B | `sdk` | `src/models/linear_buffer/func_00112b5c.c` | `InitializeLinearBufferAllocator` (1 `inline_insn`) | `src/models/linear_buffer/linear_buffer_allocator.c` |  |
| `func_001131d4` | 36 B | `sdk` | `src/models/linear_buffer/func_001131d4.c` | `InitializeLinearBufferAllocator` (1 `inline_insn`) | `src/models/linear_buffer/linear_buffer_allocator.c` |  |
| `func_00134190` | 124 B | `game` | `src/wave20/func_00134190.cpp` | `destroy_text_writer_copy` (1 `inline_nop`) | `src/engine/scene/helpers/destroy_text_writer_copy.c` |  |
| `func_0013f06c` | 164 B | `middleware` | `src/models/func_0013f06c/func_0013f06c_unbound.cpp` | `frame_heap_release_lock`, `frame_heap_release_unlock` (2 `inline_nop`) | `src/models/func_0013f06c/frame_heap_unbound_hooks.c` |  |
| `func_0015f890` | 44 B | `game` | `src/models/func_0015f890/func_0015f890.cpp` | `completeTextResourceDestruction` (1 `inline_nop`) | `src/models/func_0015f890/text_base_destruction.c` | installs explicit `ItemPageVTable` `data_00223508` |
| `func_0015f8f0` | 500 B | `game` | `src/game/scenes/scene_12_question_setup.cpp` | `r41279_item_identifier`, `tier4_page_count`, `tier4_panel_set_answer_id` (4 `inline_insn`) | `src/game/common/item_page_count_accessor.c`, `src/game/common/panel_answer_id_setter.c`, `src/models/func_001ddde4/item_identifier.c` |  |
| `func_00161650` | 168 B | `game` | `src/game/scenes/scene_12_exit_impl.cpp` | `release_choice_transient` (1 `inline_nop`) | `src/engine/scene/helpers/release_choice_transient.c` |  |
| `func_00167284` | 88 B | `game` | `src/wave19/func_00167284.c` | `register_animation_state_cleanup` (1 `inline_nop`) | `src/models/object_registration/animation_state.c` | plus 1 non-R1 `inline_nop` (bound callee) |
| `func_001686dc` | 748 B | `game` | `src/game/scenes/scene_11_question_setup.cpp` | `r41279_item_identifier`, `tier4_item_hint_id`, `tier4_page_count`, `tier4_panel_set_answer_id` (5 `inline_insn`) | `src/game/common/item_page_count_accessor.c`, `src/game/common/panel_answer_id_setter.c`, `src/game/common/question_hint_accessor.c`, `src/models/func_001ddde4/item_identifier.c` |  |
| `func_00168d14` | 168 B | `game` | `src/models/func_00168d14/func_00168d14.c` | `set_character_panel_minimum` (1 `inline_insn`) | `src/models/func_00168d14/character_panel_minimum.c` |  |
| `func_00169018` | 144 B | `game` | `src/models2/training_visibility/func_00169018.c` | `r41279_item_category` (1 `inline_insn`) | `src/models/func_001ddde4/item_accessors.c` |  |
| `func_0016e270` | 144 B | `game` | `src/wave12/func_0016e270.cpp` | `register_prompt_manager_cleanup` (1 `inline_nop`) | `src/models/object_registration/prompt_manager.c` | plus 1 non-R1 `inline_nop` (bound callee) |
| `func_00172e00` | 96 B | `game` | `src/models/func_00172e00/transition-qualified-removed.cpp` | `set_completion` (1 `inline_insn`) | `src/models/func_00172e00/transition-C-setter.c` |  |
| `func_00173078` | 116 B | `game` | `src/checkpoint12/intake-r29/final_func_00173078/func_00173078.cpp` | `item_page_kind` (1 `inline_insn`) | `src/checkpoint12/intake-r29/final_func_00173078/item_page_kind.c` |  |
| `func_001730ec` | 116 B | `game` | `src/models/func_001730ec/func_001730ec_removed.c` | `w19_item_category`, `w19_item_value` (2 `inline_insn`) | `src/models/func_001730ec/item_accessors.c`, `src/models/func_001730ec/item_value.c` |  |
| `func_00176e24` | 608 B | `game` | `src/engine/scene/scene_release_components.c` | `release_deferred_list16`, `release_deferred_list20` (2 `inline_nop`) | `src/engine/scene/helpers/release_deferred_lists.c` |  |
| `func_001819f4` | 88 B | `game` | `src/wave18/func_001819f4.c` | `register_drawing_input_cleanup` (1 `inline_nop`) | `src/models/object_registration/drawing_input.c` | plus 1 non-R1 `inline_nop` (bound callee) |
| `func_00185bfc` | 92 B | `game` | `src/wave7/func_00185bfc.c` | `register_stream_manager_cleanup` (1 `inline_nop`) | `src/models/object_registration/stream_manager.c` | plus 1 non-R1 `inline_nop` (bound callee) |
| `func_00185d1c` | 88 B | `game` | `src/wave4/func_00185d1c.c` | `register_object_manager_cleanup` (1 `inline_nop`) | `src/models/object_registration/object_manager.c` | plus 1 non-R1 `inline_nop` (bound callee) |
| `func_001916e8` | 88 B | `game` | `src/wave7/func_001916e8.c` | `register_stream_manager_cleanup` (1 `inline_nop`) | `src/models/object_registration/stream_manager.c` | plus 1 non-R1 `inline_nop` (bound callee) |
| `func_001a00f8` | 264 B | `game` | `src/models/func_001a00f8/func_001a00f8.c` | `r4040_transition_active` (1 `inline_insn`) | `src/models/func_001a00f8/transition_active.c` |  |
| `func_001a2814` | 480 B | `game` | `src/models/func_001a2814/func_001a2814_tu.cpp` | `tu441_update_secondary` (1 `inline_nop`) | `src/models/func_001a2814/tu441_removed_helpers.c` |  |
| `func_001a3ee0` | 412 B | `game` | `src/models/func_001a2814/func_001a2814_tu.cpp` | `tu441_transition_active` (1 `inline_insn`) | `src/models/func_001a2814/tu441_removed_helpers.c` |  |
| `func_001a8048` | 412 B | `game` | `src/models/transition_setters/func_001a8048_value_setter.c` | `transition_active` (1 `inline_insn`) | `src/models/transition_setters/transition_active.c` |  |
| `func_001a8224` | 700 B | `game` | `src/game/scenes/scene_08_init.cpp` | `initialize_category_panel`, `initialize_handle_panel`, `initialize_selector` (3 `inline_nop`) | `src/models/func_001ed874/category_initializers.c`, `src/models/func_001ed874/handle_panel_initializer.c`, `src/models/func_001ed874/selector_initializer.c` |  |
| `func_001ab680` | 2,212 B | `game` | `src/game/scenes/scene_10_flow.cpp` | `tier4_pageset_set_content` (2 `inline_insn`) | `src/game/common/item_pageset_set_content.c` |  |
| `func_001ac040` | 448 B | `game` | `src/game/scenes/scene_10_init.cpp` | `initialize_category_panel`, `initialize_handle_panel`, `initialize_selector` (3 `inline_nop`) | `src/models/func_001ed874/category_initializers.c`, `src/models/func_001ed874/handle_panel_initializer.c`, `src/models/func_001ed874/selector_initializer.c` |  |
| `func_001b0978` | 956 B | `game` | `src/game/scenes/scene_04_init.cpp` | `initialize_category_panel`, `initialize_handle_panel` (2 `inline_nop`) | `src/models/func_001ed874/category_initializers.c`, `src/models/func_001ed874/handle_panel_initializer.c` |  |
| `func_001b48c8` | 88 B | `game` | `src/checkpoint10/func_001b48c8.c` | `register_sound_resource_cache_cleanup` (1 `inline_nop`) | `src/models/object_registration/sound_resource_cache.c` | plus 1 non-R1 `inline_nop` (bound callee) |
| `func_001b8908` | 664 B | `game` | `src/models/func_001b8908/func_001b8908_removed.cpp` | `L034_get_selected`, `L034_set_input_enabled` (4 `inline_insn`) | `src/models/func_001b8908/panel_accessors.c` | direct `__forceinline` |
| `func_001b9f18` | 700 B | `game` | `src/models/func_001b9f18/func_001b9f18.cpp` | `scene_drawing_state` (1 `inline_insn`) | `src/models/func_001b9f18/drawing_state.c` |  |
| `func_001ba338` | 640 B | `game` | `src/game/scenes/scene_02_init.cpp` | `initialize_user_geometry` (1 `inline_nop`) | `src/engine/scene/helpers/init_user_geometry.c` |  |
| `func_001bbfc4` | 604 B | `game` | `src/game/scenes/scene_16_detail_update.cpp` | `tier4_menu_row_selected` (2 `inline_insn`) | `src/game/common/menu_row_accessors.c` |  |
| `func_001bd68c` | 696 B | `game` | `src/models/func_001bd68c/func_001bd68c.cpp` | `r41262_drawing_state` (1 `inline_insn`) | `src/models/func_001bd68c/drawing_state.c` | also revised (c032: `query[0]`) |
| `func_001bdc7c` | 252 B | `game` | `src/game/scenes/scene_17_init.cpp` | `initialize_handle_panel`, `initialize_selector` (2 `inline_nop`) | `src/models/func_001ed874/handle_panel_initializer.c`, `src/models/func_001ed874/selector_initializer.c` | direct `__forceinline` |
| `func_001c09e8` | 840 B | `game` | `src/game/user/user_setup_name_input_update.c` | `scene_drawing_state` (1 `inline_insn`) | `src/models/func_001b9f18/drawing_state.c` | direct `__forceinline` |
| `func_001ddde4` | 464 B | `game` | `src/models/func_001ddde4/func_001ddde4.c` | `r41279_item_category`, `r41279_item_identifier` (3 `inline_insn`) | `src/models/func_001ddde4/item_accessors.c`, `src/models/func_001ddde4/item_identifier.c` |  |
| `func_001dfcb0` | 472 B | `game` | `src/game/training/training_item_category_step.c` | `r41279_item_category` (1 `inline_insn`) | `src/models/func_001ddde4/item_accessors.c` |  |
| `func_001e0afc` | 1,740 B | `game` | `src/models/func_001e0afc/training_initialize_grouped_reset.cpp` | `TU924_page_count`, `TU924_reset_optional`, `TU924_reset_prompts` (1 `inline_insn`, 2 `inline_nop`) | `src/models/func_001e0afc/removed_initializers.c` |  |
| `func_001e52a8` | 944 B | `game` | `src/game/extra/name_edit_input_update.c` | `r41262_drawing_state` (1 `inline_insn`) | `src/models/func_001bd68c/drawing_state.c` | direct `__forceinline` |
| `func_001e5d38` | 116 B | `game` | `src/models2/counted_resources/func_001e5d38.cpp` | `w19_item_category` (1 `inline_insn`) | `src/models/func_001730ec/item_accessors.c` |  |
| `func_001e6df8` | 328 B | `game` | `src/game/common/item_page_set_populate.c` | `set_item_page_limit` (1 `inline_insn`) | `src/models/func_001e6df8/item_page_limit.c` |  |
| `func_001eade0` | 248 B | `game` | `src/wave18/func_001eade0.cpp` | `register_style_owner_cleanup` (1 `inline_nop`) | `src/models/object_registration/style_owner.c` | plus 1 non-R1 `inline_nop` (bound callee) |
| `func_001ed874` | 828 B | `game` | `src/models/func_001ed874/func_001ed874.cpp` | `initialize_category_panel`, `initialize_handle_panel`, `initialize_selector` (3 `inline_nop`) | `src/models/func_001ed874/category_initializers.c`, `src/models/func_001ed874/handle_panel_initializer.c`, `src/models/func_001ed874/selector_initializer.c` |  |
| `func_001f580c` | 96 B | `middleware` | `src/checkpoint10/func_001f580c_default.c` | `register_resource_service_lock_cleanup` (1 `inline_nop`) | `src/models/object_registration/resource_service_lock.c` |  |
| `func_00216518` | 124 B | `game` | `src/wave20/func_00216518.cpp` | `destroy_text_writer_copy` (1 `inline_nop`) | `src/engine/scene/helpers/destroy_text_writer_copy.c` |  |
| **Total (48)** | **19,480 B** | | | | | |

## Explicit Dispatch / Callback Tables (`docs/rulings/2026-10-25-explicit-dispatch-tables.md`)

- **Reopened unchanged R1 function `func_0015f890`** (`src/models/func_0015f890/func_0015f890.cpp`):
  installs the explicit typed dispatch table `data_00223508` into `ItemPage::vtable`
  (`include/game/item_pages.h`), whose typed `destroy` slot is consumed by `func_00172f50`
  (`src/checkpoint10/func_00172f50.cpp`). Requires a `QUALIFIED` row; historical class spelling remains
  `[INFERENCE]`.
- **New callback-record installers:** `func_00104e9c` and `func_00103674` build a stack
  `struct ThreadStartOps` (`copy`/`destroy`/`invoke` = `func_001107b4`/`func_001107d0`/`func_001107c4`,
  exact provider types) through `include/game/thread_start.h`.
- **Revised callback-record caller:** `func_0012d104` calls through `ThreadStartContext::invoke`/`destroy`.
  These records are stack-built, not placed at an original table address; evidence is the provider pool
  cells in the six starters (`func_00101c58`, `func_0010292c`, `func_00103674`, `func_00103878`,
  `func_00104e9c`, `func_001073c0`) and `func_0019dd50`'s record stores.
- No other new, revised or moved unit defines, installs or calls through an explicit table. The c033 units
  make genuine virtual calls through native classes (`Layout::CreateAnimTransform()`,
  `AnimTransform::SetResource`, `ResourceAccessor::LoadTexture`); `func_00171208`/`func_00171994` defer
  `&CallbackTarget::onExit` through the native `CallbackTarget` class, as the accepted `func_00172e00` does.

## Documented ARMCC Compiler Extensions (`docs/rulings/2026-10-17-armcc-extensions.md`)

Each function below requires a `QUALIFIED` review row. Checked by grepping every directly touched source
and R1 caller source, and by disassembling every unit object for `svc`/`mrc`/`mcr`.

- **Direct `__forceinline`:**
  - new: `func_0016fcdc`, `func_001c32f4` (slot-position and show-all helpers), `func_001b5cc0`
    (`set_active`), `func_00161240` (`set_state`, `switch_layer`, `close_overlay`), `func_001b8424`;
  - reopened unchanged R1 callers: `func_001b8908`, `func_001bdc7c`, `func_001c09e8`, `func_001e52a8`.
- **Header-inlined `__forceinline`:** `func_001f1610` uses `nw::lyt::internal::ConvertOffsToPtr`, declared
  `NW_FORCE_INLINE` in `include/nw/lyt/lyt_Types.h` (`__forceinline` because `include/preinclude.h`
  defines `NW_RELEASE`). No other new, revised, moved or reopened unit calls an `NW_FORCE_INLINE` function,
  directly or through the lyt/gfx inline members built on `SetBit`/`SetBits`/`MemCpy` (checked against
  each unit's armcc dependency list and source).
- **`__schedule_barrier()`:** `func_00214d18` (keeps the signal construction stores ahead of the final
  registration's argument loads; precedent `snd_voice_state_init.c`, `snd_worker_thread_stop.c`) and
  `func_001b5cc0` (keeps the constant `enabled = 1` argument setup of the kind-5 call in place). Both are
  output-shaping qualifications.
- **`__inline`:** `func_00170a20`, `func_001ea6d8` (static helpers).
- **`__svc`:** new `func_00142a58` (`svcCloseHandle` via `include/ctr/svc.h`); revised `func_00110f1c`
  (`svcSleepThread`, `__svc(0x0a)`, plus two `__nop()` hint words, as accepted in c019; comment-only change
  here).
- **None elsewhere:** no other new, revised, moved or reopened function uses CP15 named registers,
  `__current_pc`, `__asm`, `__packed`, `__weak` or `__attribute__((used))` (`func_0010be58` and
  `func_00214d18` include `ctr/svc.h` for types only; their objects contain no `svc`).

## Linker & Literal Model Uses (`armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`)

- **New functions:**
  - `func_00214d18`: `inline_nop` at `0x00214d3c` on the return-only `func_00164ebc`; R1 `inline_nop` at
    `0x00214d5c` removing `register_waitable_handle_cleanup`.
  - `func_00171208` / `func_00171994`: one R1 `inline_insn` each (`0x0017120c` / `0x00171998`, `set_scene_index`).
  - `func_001e30a0`: R1 `inline_insn` at `0x001e31dc` (`scene_drawing_state`).
  - `func_001b8424`: R1 `inline_insn` at `0x001b8758`, `0x001b876c` (`tier4_menu_row_selected`).
  - `func_001c21c8`: `inline_nop` at `0x001c2254` (`func_00164ebc`, static-destructor registration) and
    `0x001c2260` (`func_00215ec4`, guard release).
  - `func_001e958c`: `inline_nop` at `0x001e9600`, `0x001e9654`, `0x001e9660` (bound `0x0018f7f0`
    `~W6ListVec2` / `delete hit_bounds` calls).
  - `func_001e9f70`: `8` `inline_nop` (`0x001e9fa4`..`0x001e9ff8`, group member destructors bound to
    `func_001ef884`, identities `[INFERENCE]`).
  - All other new functions: `0` rewrites.
- **Moved / revised functions:** moved `func_001e8810` keeps its `3` `inline_nop` (`0x001e8884`,
  `0x001e88d8`, `0x001e88e4`, bound `0x0018f7f0`); revised `func_001110f0` and `func_0012d104` each keep
  their pre-existing `branchnop` (`0x00111110`, `0x0012d144`); the other revised units have `0` rewrites.
- **No new `L1`, `U1` or literal rebinding.** Full-ledger model uses in `pk-c035-stockpile-wave1-try1`:
  `53` R1 callers, `47` removed-helper records (Seq 28: `45`; `+register_waitable_handle_cleanup`,
  `+set_scene_index`), `21` U1 removals with their own-unwind companions and `1` literal rebinding, both
  unchanged from Seq 28. No model transition, so no `model_reviews` rows.
- `src/nw4c/gfx/gfx_ResTextureMapper_SetupTexture.cpp` also emits the uncredited runtime COMDAT
  `__ARM_common_memcpy4_5` (matching its catalogued copy at `0x00183458`; handled by v20 COMDAT
  deduplication). `lyt_Layout_CreateAnimTransform_res.cpp` and `lyt_ArcResourceAccessor_GetTexture.cpp`
  carry non-allocated `.arm_vfe_vcallinfo*` sections with weak undefined `_ZTI` references for their
  genuine virtual calls; no unit defines `_ZTV`/`_ZTI`/`_ZTS`.

## Caller-Contract Audit (`tools/argcheck.py`)

- Whole-ledger argcheck on the composed ledger exits `2` solely for inherited outside-scope findings:
  `57` flagged functions / `99` issue records, the Seq 28 counts. **No function in the `96`-row review
  scope has an issue row.**
- `declared_inputs_not_observed` notes (no caller sets the register inside the local window; all are
  tail calls or forwarded/earlier setup, prototypes retained):
  - new: `func_00161240` (`r0`, sole site a tail call from `0x0015f8bc`), `func_001b8424` (`r0`, tail
    call from `0x001b7fc0`), `func_001ea0cc` (`r0`-`r3`, sole site `0x0017a0c8` in the accepted
    `func_0017a034`, `src/game/common/visual_owner_draw_number.c`, which passes all four through a shared
    switch), `func_001f2b04` (`r1`, `r2`);
  - moved/revised: `func_001e8810` (`r0`, `r1`), `func_001f2030` (`r1`), `func_001110f0` (`r0`),
    `func_00176c6c` (`r0`), `func_001ae2e4` (`r0`);
  - reopened unchanged R1 callers: `func_00112628`, `func_00112b5c`, `func_001a00f8`, `func_001a3ee0`,
    `func_001a8048`, `func_001ab680`, `func_001b8908`, `func_001bbfc4`, `func_001dfcb0`, `func_001e6df8`
    (all `r0`), inherited: the same notes appear in the separate c032 and c034 packet runs (each Seq 28
    plus disjoint changes).
- C++ units are not parsed by the tool and were checked by hand against their header prototypes and
  callers: the `8` c033 units (constructor sites `0x00140560`/`0x001405a8` pass `this` in `r0`;
  `func_001cc444` sites pass the hidden result in `r0`, container `r1`, name `r2`; `func_001c7760` site
  `0x001c8a68` passes `allocator`/texture/file in `r0`-`r2` and reads `Result` from `r0`; `func_001f1610`
  sites `0x0017aae4`/`0x001ce360`; the vtable-cell providers have their native virtual signatures),
  `func_00104e9c`, `func_00103674`, `func_001f2b04`, `func_001b5cc0`, `func_0019576c`, `func_001c21c8`,
  `func_001c2a34`, `func_00171208`, `func_00171994`, `func_001e958c`, `func_001e9f70` and moved
  `func_001e8810`, revised `func_001bd68c`: each is `extern "C"` (or native C++) with the parameter types
  its header prototype or accepted caller uses; `func_0019576c`, `func_001c21c8`, `func_001e958c` and
  `func_001e9f70` have no credited caller.
- `tools/interfaces.py check --allow-unchecked-cpp` on the composed ledger: `0` disagreements, `0` policy
  findings (C++ units ODR-checked only).

## Interface Notes and Qualifications for Reviewers

- **Native `[INFERENCE]` names** (c033 and `ResTexture::Setup`) are checked against original vtable cells
  and catalogue call edges; `Camera::Initialize`'s class identity rests on its table position plus the
  unique upstream body shape.
- **Shared storage kept as one field:** `IdiomDictionaryScene::query` (`+0x4b0`) and
  `QuestionHandwritingScene::text` (`+0x1c2`) are each one array; `func_001bbc50` fills `query[0..6]` and
  `func_00168e80` fills `text`, while the handwriting steps (`func_001bd68c`, `func_001e30a0`) store the
  recognized character in element `0` of the same storage. No original access addresses `+0x4b0`/`+0x1c2`
  with another width, so a separate scalar would overlap the array.
- **`func_001c21c8`** calls the accepted tagged `operator new(size_t, const void *)` for the 63-entry
  `ResourceEvent *` table of `W6DisplayCollection` and registers the not-yet-matched static destructor
  `func_001c2c44` with the shared `ObjectDestructor` type (`void (void *)`), the type
  `__aeabi_atexit` (`func_00164ebc`) receives, as the accepted `static_init_mutex_*` units do; its guard is
  one `volatile unsigned int` read through `*(const volatile unsigned char *)`.
- **`func_00214d18`** repeats the unit-local `struct KernelHandleOwner { CtrHandle handle; }` and
  `extern struct KernelHandleOwner bss_004b35b8[3];` of the accepted `src/sdk/apt/apt_register_handle_dtor.c`
  (`func_00156dcc`) verbatim instead of reopening that unit to move them into a header; `interfaces.py`
  finds the two declarations identical.
- **Display-kind downcasts** (`DisplayObject *` -> `BoundDisplayObject *` for kinds 5/6, -> `DisplayData *`
  for layout items) follow the first-member pattern of accepted units.
- **`func_0019576c`** supplies the body of the declared-only `nn::math::Clamp` after its use (inlined; no
  separate symbol is emitted).
- **New local `extern` declarations** are for uncredited callees declared nowhere else, except
  `func_00181748`, declared with the same type and parameter names in the accepted sibling
  `display_create_colored_quad.c`, and `data_001bc29c`, declared identically in the accepted
  `src/wave15/func_0016c9f0.c`. `func_001ea0cc` takes `func_00170088` from `game/scene_enter_decls.h`.
- **Inherited and untouched:** see `claude-c033-a F06` / `claude-c033-b F06` above.

## Preserved `ORIGINAL BUG:` Comments

- `src/nw4c/lyt/lyt_TextureContainer_FindTextureByName.cpp` (`func_001cc444`): the hit path copies the
  whole record including the never-initialized `m_Padding`; the miss path returns a default `TextureInfo`
  whose `m_Size`, `m_RealSize`, `m_Format` and `m_Padding` are uninitialized (only `IsValid()` is meaningful).
- `src/nw4c/lyt/lyt_ArcResourceAccessor_GetTexture.cpp` (`func_001cceb8`): every record copy (and the
  registered copy) moves the never-initialized `m_Padding` bytes.
- `src/game/menu/menu_calendar_slot_show_pos.c` (`func_0016fcdc`), `src/game/user/user_select_top_slot_show_pos.c`
  (`func_001c32f4`): `handles`/`slots` and `bss_00290e2c[index]`/`bss_00290fc4[index]` are not null-checked;
  an existing slot's null object is dereferenced by the position stores.
- `src/engine/archive/ecd_copy_buffer.c` (`func_00111114`): destination/source not null-checked; the 16-byte
  header is read without a size check; the decoded length is not checked against the destination
  capacity; the `func_0019d798` result and `bss_002d4270.buffer` are not null-checked.
- `src/nw4c/snd/snd_archive_reader_read_wave_archive_info.cpp` (`func_001f2b04`): the `func_001441f8`
  result (null for a non-internal reference) is read without a null check.
- `src/engine/layout/motion_state_evaluate.c` (`func_0016e874`): neighbouring / stepped key indices are
  not bounds-checked against `count`.
- `src/game/question/question_choice_step.c` (`func_00161240`): page/item lookups not null-checked; layer
  index not bounds-checked against `states[3]`.
- `src/game/dictionary/kanji_dict_detail_step.c` (`func_001b8424`): negative `item_count`/`item_index`
  reach `entries[]`; layer index unchecked against `states[3]`.
- `src/game/menu/main_menu_calendar_prepare.cpp` (`func_001c2a34`): `func_0017a818` results not
  null-checked before labelling and storing.
- `src/game/training/question_handwriting_input_step.c` (`func_001e30a0`): layer index and
  `answer_index` unbounded.
- `src/engine/layout/visual_owner_align_items.c` (`func_001ea6d8`): `index` and `nodes[index]` unchecked.
- `src/game/dictionary/idiom_dict_search_and_refresh.c` (`func_001bbc50`): a negative page reads
  `indices[]` out of bounds.
- `src/game/common/visual_owner_draw_single_digit.c` (`func_001ea0cc`): `bss_00245344[kind]` and
  `nodes[index]` unchecked.
- `src/game/common/character_panel_position_slot.cpp` (`func_001b5cc0`): `slot_index` / placement entry
  unchecked.
- Revised units keep their existing comments: `src/engine/archive/archive_load_ecd_font_image.c`
  (`func_00176c6c`, unchecked `func_001971a0` result), `src/game/record/record_statistics_panel_prepare.c`
  (`func_001ae2e4`, inner-loop `break` past index 12).

No other new or revised body dereferences an unchecked pointer, indexes out of range, relies on integer or
shift UB, reads uninitialized storage or loops without bound.

## Targets Not Packaged

Each packet re-ran its prior `MATCH` claims at its base and dropped units that would extend a legacy C
shadow or a shared contract it could not reconcile cleanly. Summary (full reasons in the packets'
records):

- **From the c033 target list (`51`):** FONT-SLOTS families (`func_0010cc94`, `func_00110838`,
  `func_001db3ec`, `func_001db404`, `func_001efcec`, `func_001efd80`, `func_001efeac`, `func_001f4920`,
  `func_001f4994`, `func_001f4a2c`, `func_001f4b58`); `nw::ut::LinkListImpl` mutations bound to accepted C
  `PoolList` providers (`func_001cc1d4`, `func_001ce940`, `func_001ce998`, `func_001cc4cc`, `func_001cddec`,
  `func_001551a0`, `func_001ce9e8`); other unreconciled accepted C contracts (`func_001cbf34`,
  `func_00182818`, `func_001cde44`, `func_001163ac`, `func_001308a0`, `func_001d4078`, `func_001911f0`,
  `func_00216284`, `func_002162e8`); legacy sound C shadows (`func_00131330`, `func_0014385c`,
  `func_00147124`, `func_0014b8d8`, `func_0016a708`, `func_001d01dc`, `func_001d3e90`, `func_001d5694`,
  `func_001d5864`, `func_001d6954`, `func_001d8398`, `func_001d8714`, `func_001d8d7c`, `func_001d90c8`,
  `func_001d96e8`, `func_001f1b64`, `func_001f1cf0`, `func_001f30ec`); `__aeabi_atexit` callback casts
  (`func_002108b0`, `func_00212b20`, `func_00215120`); vtable emission / destructor ownership
  (`func_001ceca8`, `func_001cf104`); class absent from the pinned headers (`func_001cd008`).
- **From the c034 deferred list:** `func_0010292c` (`W22StreamVTable` partially untypable),
  `func_00135058` (27 unbound `ResourceObject` slots), `func_001473d4` (native `Voice` vs accepted C
  `LinkListImpl` providers), `func_001912b0` (`StreamEvent` command-header split), `func_0017e6c8`
  (native `CurveLfo` layout lacks game fields), `func_001ae140` (`ResourceDescriptor` vs `NameTable`
  tables), `func_00140ecc` (`archive.h` partially opaque vtables), `func_00141ab0` (no `DisplayBinding`
  `+0x1c` provider), `func_001e5738` (caller contract unproved), `func_0014077c` (native `SoundArchive` vs
  accepted C receiver), `func_0016a3e0`, `func_001d54b0` (unproved explicit tables, `AnimationTrack` union).
- **From the c032 stockpile list:** withdrawn verified MATCHes `func_001cf504`, `func_0017f7f8` (would
  extend `LayoutDrawPane`/`DisplayVertexArray` stand-ins for native `TextBox`/`TexCoordAry`) and
  `func_00186710` (needs a file-local `Pane` subclass to write protected fields); contract drops
  `func_00140700`, `func_00151204`, `func_001512a0`, `func_001512cc`, `func_001512e4`, `func_00151390`,
  `func_001514dc`, `func_0016bde0`, `func_001c4598`, `func_001c4d44`, `func_001eb6bc`, `func_001ebb14`,
  `func_001e9ea4`, `func_001c1c74`, `func_001c0fb8`, `func_00212650`; plus `33` targets not attempted
  (do not compile at Seq 28 headers or need further contract work).
