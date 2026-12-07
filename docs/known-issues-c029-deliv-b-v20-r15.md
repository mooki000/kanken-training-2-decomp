# Known Issues — `c029-deliv-b-v20-r15`

## Resolution of ALL `c029-deliv-b-v20-r14` Review Findings (`codex-c029-r14-a` F01–F02 & `codex-c029-r14-b` F01)

- **Resolved `r14-a F01` (`func_0013f06c` / `frame_heap_release_{lock,unlock}` `void *` erasure):** Typed `frame_heap_release_lock` and `frame_heap_release_unlock` in `include/game/region_heap.h` as `nw::ut::FrameHeap *` under `#ifdef __cplusplus` and opaque incomplete `struct FrameHeap *` under C (`src/models/func_0013f06c/frame_heap_unbound_hooks.c`), eliminating `void *` erasure while matching `func_0013f06c_unbound.cpp` (`0xa4/0xa4` with both v20 `inline_nop` rewrites).
- **Resolved `r14-b F01` (`PromptGuard` & `ControllerGuard` byte/word union punning in reopened R1 callers):** Retired `union PromptGuard` from `include/game/prompt.h` and `union ControllerGuard` from `src/wave18/func_001819f4.c`; replaced both with single `volatile unsigned int` guard words (`data_0023eff8`, `data_0023ee98`) inspected via permitted `const volatile unsigned char *` character access in `src/wave12/func_0016e270.cpp` and `src/wave18/func_001819f4.c` (matching all sibling guard callers and verified byte-identical).
- **Resolved `r14-a F02` (minor mountain descriptor `ORIGINAL BUG:` annotations):** Added explicit `ORIGINAL BUG:` comments to `src/game/record/record_mountain_set_marker.c` (`bss_0024716c[5]`) and `src/game/record/record_mountain_set_progress.c` (`bss_0024716c[10]`) documenting unchecked forwarding of non-throwing tagged allocations to `func_0017a968`.

## Resolution of ALL `c029-deliv-b-v20-r13` Review Findings (`codex-c029-r13-b` PASS_WITH_QUALIFICATIONS & `codex-c029-r13-a` F01–F03)

- **Resolved `r13-a F03` (`animation_update_all.c`, `func_00141ab0` & unproved `DisplayBinding::action.callback`):** Deferred `src/engine/layout/animation_update_all.c` (`func_00141ab0`, `508 B`) out of `c029` and simplified `DisplayBinding +0x1c` in `include/game/screen.h` back to plain `struct DisplayPaneHolder *holder;` (retiring the unproved `action.callback` union member; updated `display_set_pane_color_slot.c`, verified byte-identical).
- **Resolved `r13-b F01` (minor `SetBasePositionH/V` precondition):** Clarified in `include/nw/lyt/lyt_Pane.h` and below that `SetBasePositionH/V` preserve the high nibble (`0xf0`) when the prior low nibble is in `0..8` and the input value is in `0..2`.
- **Resolved `r13-b F05` (minor trailing whitespace):** Trimmed trailing whitespace from `include/game/radar.h`, `src/engine/layout/display_layer_release_slot.c`, `src/game/record/record_graph_render_bars.c`, and `src/sdk/gx/gsp_write_hw_regs_with_mask.c` (`git diff --check 232a8cec5` now exits `0`).

## Resolution of ALL `c029-deliv-b-v20-r12` Review Findings (`codex-c029-r12-a` PASS_WITH_QUALIFICATIONS & `codex-c029-r12-b` F01)

- **Resolved `r12-b F01` (`func_0013f06c` / `nw::ut::FrameHeap::FreeByState` & `RecordState` C/C++ signature/receiver split):** Retired `struct RegionHeap`, `struct RegionBlock`, and the C declarations of `func_0013f06c`, `func_0013f110`, and `func_001467e8` from `include/game/region_heap.h` (`struct FrameHeap;` remains solely an opaque incomplete pointer in C; zero C files define or dereference `FrameHeap`). Typed `HeapStorage::heap` as native `nw::ut::FrameHeap *` in C++, moved all 5 tiny `FrameHeap` wrappers via explicit moves (`src/wave8/func_00125a5c.c` -> `.cpp`, `src/nw4c/snd/snd_func_00131504.c` -> `.cpp`, `src/nw4c/snd/snd_func_001855d8.c` -> `.cpp`, `src/wave6/func_001467e4.c` -> `.cpp`, `src/wave8/func_001834a4.c` -> `.cpp` implementing `nw::ut::FrameHeap::Destroy()`), updated `func_00125a5c.cpp`, `snd_func_00131504.cpp`, `func_001475d0.cpp`, and `func_001d99cc.cpp` to call native `RecordState()`, `FreeByState()`, and `Destroy()` directly, and added `[INFERENCE]` `_ZN2nw2ut9FrameHeap7DestroyEv` (`0x001834a4`) to `config/names.json` (all 8 affected files + `func_0013f06c_unbound.cpp` verified byte-identical).
- **Note on `r12-b F02` (inherited `README.md` / `docs/STATUS.md` lag):** `README.md` and `docs/STATUS.md` are refreshed on finalize once Seq 27 lands.

## Resolution of ALL `c029-deliv-b-v20-r11` Review Findings (`codex-c029-r11-a` F01–F05 & `codex-c029-r11-b` F01–F04)

- **Resolved `r11-b F01` (signed vs unsigned wave-archive relative-reference offsets):** Changed `SoundArchiveInfo::wave_archive_table_offset` (`+0x1c`) and `ArchiveFileReference::offset` in `include/game/archive.h` from `unsigned` to signed `int`, matching `func_001f206c` and NW4C `Util::Reference` signed relative offsets (verified byte-identical on `func_00144140` and `func_001f22ac`).
- **Resolved `r11-a F01` (`func_001b472c` / `func_001b4730` `void *` erasure):** Typed `func_001b472c` and `func_001b4730` in `include/game/selection.h`, `src/game/common/windows_widget_show_thunk.c`, and `src/game/menu/settings_screen_refresh_controls.c` as `struct R41169OptionalPanel *` (matching 100% of callers: `settings_screen_refresh_controls.c`, `scene_09_controller.cpp`, `scene_13_category_refresh.cpp`; all verified byte-identical).
- **Resolved `r11-a F02` (`func_001eafa0` / `func_001eafa4` `void *` erasure):** Typed `func_001eafa0` and `func_001eafa4` in `include/game/screen.h` and `src/engine/layout/display_set_set_text_wrapper.c` as `struct W8DisplaySet *` (matching 100% of callers: `name_edit_input_update.c`, `name_edit_update_cursor.c`, `func_0016c9f0.c`; all verified byte-identical).
- **Resolved `r11-a F03` & `r11-b F04` (`func_001af244` empty counted loop qualification):** Carried forward the inherited `func_001af244` (`src/game/record/record_mountain_tick.c`, originally qualified in `docs/known-issues-r002-rehome-c-clean-r4.md`) empty four-iteration loop code-generation qualification explicitly into Source-Level Qualifications below.
- **Resolved `r11-a F04` & `r11-b F02` (stale `DisplayPaneBase` mention):** Removed the stale `struct DisplayPaneBase *` text from Contract & Struct Unification Highlights below (`DisplayPaneLink` is opaque to C and defined only under `#ifdef __cplusplus` with `nw::lyt::TextBox *pane`).
- **Resolved `r11-a F05` & `r11-b F03` (literal `ORIGINAL BUG:` marker for `func_0015e954`):** Updated both `src/engine/layout/display_pane_link_set_active.cpp` and `include/nw/lyt/lyt_Pane.h` to use the exact literal `ORIGINAL BUG:` marker and included both in the regenerated `ORIGINAL BUG:` inventory below.

## Resolution of ALL `c029-deliv-b-v20-r10` Review Findings (`codex-c029-r10-a` PASS_WITH_QUALIFICATIONS & `codex-c029-r10-b` F01–F02)

- **Resolved `r10-b F01` (`DisplayPaneLink::pane` C vs C++ pointee split):** Retired `struct DisplayPaneBase` completely from `include/game/screen.h`, made `struct DisplayPaneLink` opaque to C (forward-declared only; zero C files dereference it) and defined strictly under `#ifdef __cplusplus` with a single native concrete type (`nw::lyt::TextBox *pane`), and migrated all 3 tiny `DisplayPaneLink` wrappers via explicit moves (`display_pane_link_set_active.c` -> `.cpp`, `display_pane_link_set_position.c` -> `.cpp`, `display_pane_link_set_scale.c` -> `.cpp`) to call `nw::lyt::Pane` methods (`SetVisibleRaw`, `SetTranslate`, `SetScale`) directly (all verified byte-identical).
- **Resolved `r10-b F02` (`struct Material` vs `nw::lyt::Material` C/C++ split):** Retired the C definition of `struct Material`, `struct MaterialPair`, `struct MaterialWord`, and C declarations of `func_0017fd68`, `func_0014d254`, and `func_0014d1ec` from `include/game/material.h` (`struct Material;` remains solely an opaque incomplete C forward declaration for unused pointer slots — zero C files define or dereference `struct Material`). Migrated all 4 tiny material wrappers via explicit moves (`src/wave20/func_0014d02c.c` -> `.cpp`, `src/engine/layout/layout_func_0014d254.c` -> `.cpp`, `src/wave13/func_0014aaf4.c` -> `.cpp`, `src/wave13/func_0014ab30.c` -> `.cpp`) to native `nw::lyt::Material` (`SetTextureDirty`, `Material::GetAlphaComparePtr()`, `SetAlphaCompare`, `SetBlendMode`) and `nw::lyt::Pane::GetMaterial()`, adding `[INFERENCE]` names `_ZN2nw3lyt8Material18GetAlphaComparePtrEv` (`0x0014d254`) and `_ZN2nw3lyt8Material15GetBlendModePtrEv` (`0x0014d1ec`) to `config/names.json` (all verified byte-identical).
- **Resolved `r10-a F01` (minor ARMCC-extension inventory line):** Added `__svc(0x32)` (`svcSendSyncRequest`) explicitly to `src/sdk/gx/gsp_ipc_00020084_write_hw_regs_with_mask.c` in the ARMCC-extension inventory below.

## Resolution of ALL `c029-deliv-b-v20-r9` Review Findings (`codex-c029-r9-a` & `codex-c029-r9-b`)

- **Resolved `r9-a F01`/`F02` & `r9-b F01`/`F02`/`F03` (`src/sdk/apt/apt_static_init.c`, `func_00214d18`):** Deferred `src/sdk/apt/apt_static_init.c` (`156 B`) out of `c029` pending reconciliation of the `__aeabi_atexit` (`0x00164ebc` / `src/wave2/func_00164ebc.c`) and `_ZN11OwnedHandleD1Ev` (`0x001c52bc` / `src/sdk/func_001c52bc.c`) cross-unit C/C++ signatures.
- **Resolved `r9-a F03` & `r9-b F04` (ARMCC extension inventory accuracy):** Generated the extension inventory directly from non-comment code across the full review scope (touched headers + direct sources + reopened review-required sources): removed the erroneous direct-SVC labels from `apt_register_handle_dtor.c` and `cfg_release_s_session.c` (only `gsp_ipc_00020084_write_hw_regs_with_mask.c` emits direct `SVC` + CP15 TLS), and added reopened `__forceinline` users (`scene_17_init.cpp`, `func_001b8908_removed.cpp`, and any other reopened `__forceinline` sources).

## Resolution of ALL `c029-deliv-b-v20-r8` Review Findings (`codex-c029-r8-a` & `codex-c029-r8-b`)

- **Resolved `r8-a F01` (`func_001d4554` unused 8-byte stack-shaping prefix):** Added an explicit `[INFERENCE]` code-generation stack-layout qualification (`status: "QUALIFIED"`) in both `src/nw4c/snd/snd_StreamSoundFileLoader_LoadFileHeader.cpp` and this document disclosing that `stack_info.reserved_header` (8 bytes) is never accessed directly, that only `&stack_info.info` is passed to `func_001f28cc`, that removing the 8-byte prefix mismatches while any 8-byte prefix matches, and that no historical enclosing object identity is claimed beyond the observed stack frame offset.
- **Resolved `r8-a F03` & `r8-b F01` (`include/nw/lyt/lyt_Pane.h` input-range precondition on `SetBasePositionH/V`):** Clarified in `include/nw/lyt/lyt_Pane.h` (including its 2026-12-07 GPL-3.0 §5(a) notice) and below that `SetBasePositionH` and `SetBasePositionV` preserve the high nibble (`0xf0`) for valid in-domain `0..2` alignment values, while out-of-range inputs are not re-masked so matched original instructions in `func_0015e830` are preserved.
- **Resolved `r8-b F05` (ARMCC extension inventory precision):** Separated files that directly invoke ARMCC compiler extensions (`__forceinline`, `__schedule_barrier`, `__svc`, CP15 TLS helpers `ctrIpcCommandBuffer`/`ctrGetThreadLocalStorage`) from files that only include `ctr/ipc.h` or `ctr/svc.h` for declarations (`cam_suspend_for_sleep.c`, `cfg_acquire_s_session.cpp`, `include/game/service_clients.h`, `include/game/sound_track.h`).
- **Resolved `r8-a F05` & `r8-b F06` (top-level review verdict enum):** Review requests for `c029-deliv-b-v20-r15` explicitly permit `"PASS"`, `"PASS_WITH_QUALIFICATIONS"`, and `"FAIL"` per `docs/REVIEWING.md` and `accept.validate_review`.
- **Note on `r8-a F02`/`F04` & `r8-b F02`/`F03`/`F04` (`tools/argcheck.py` historical receipts & inherited warnings):** Default `tools/argcheck.py` aggregates historical receipts across `accept/*/receipts/*.json`; current-checkpoint receipts (`accept/c029-deliv-b-v20-r15/receipts/`) record removed R1 registration helpers with `target: null`, not `func_00216140`. Inherited pre-existing `argcheck` candidates outside this checkpoint's required/affected scope remain open outside `c029`.

## Resolution of ALL `c029-deliv-b-v20-r7` Review Findings (`codex-c029-r7-a` F01–F03 & `codex-c029-r7-b` F01–F03)

- **Resolved `r7-a F01` & `r7-b F03` (`include/nw/lyt/lyt_Pane.h` packed `m_BasePosition` nibble contradiction):** Updated all four `Pane` base-position accessors (`GetBasePositionH`, `SetBasePositionH`, `GetBasePositionV`, `SetBasePositionV`) to consistently operate on the low nibble (`m_BasePosition & 0x0f`) while preserving the high nibble (`m_BasePosition & 0xf0`), matching `display_set_text_alignment_horizontal.c` and `func_0015e830` with an updated 2026-12-07 GPL-3.0 §5(a) modification notice.
- **Resolved `r7-a F02` (`func_0018271c` `void *` receiver erasure):** Typed `func_0018271c`, `func_00182718`, and `TransitionDisplayLink::object` (`include/game/screen.h`, `include/game/transition_state.h`) as `struct BoundDisplayObject *`, and updated all five callers/wrappers (`display_set_pane_alpha.c`, `display_set_pane_alpha_wrapper.c`, `display_create_colored_quad.c`, `display_configure_textured_quad.c`, `func_0014793c.c`) using evidenced first-member relationships (`&object->bound` and C99 6.7.2.1p13 `(struct DisplayObject *)`; all verified byte-identical).
- **Resolved `r7-a F03` (`src/wave13/func_00181100.cpp` unguarded `Pane::GetMaterial()` null case):** Added explicit `ORIGINAL BUG:` comment above line 26 documenting that `Pane::GetMaterial()` returns null when `GetMaterialNum() == 0` and is dereferenced unchecked by `SetTexMapNum(0)` / `SetTexCoordGenNum(0)`.
- **Resolved `r7-b F01` (`func_0014077c` `nw::snd::SoundArchive` vs legacy `ArchiveAccess`/`ArchiveHandle` layout mismatch):** Deferred `src/nw4c/snd/snd_sound_archive_loader_load_wave_archive_table.cpp` (`func_0014077c`, `392 B`) out of `c029` (removing its candidate entry, `config/names.json` entry, `func_001839cc` declaration in `include/game/archive.h`, and `THIRD_PARTY.md` citation) pending dedicated NW4C `SoundArchive` vs `ArchiveAccess` reconciliation.
- **Resolved `r7-b F02` (`func_001e5738` / `func_00181448` outgoing `r1=0` R1 caller contract):** Deferred `src/game/record/radar_chart_create.c` (`func_001e5738`, `460 B`) and its single-symbol R1 helper `src/models/func_001e5738/radar_display_screen.c` (plus `set_radar_display_screen` in `include/game/wave2_pure_c_decls.h`) out of `c029` pending direct resolution of the `func_00181448` two-site `r1=0` contract. `c029-deliv-b-v20-r15` now introduces **ZERO new R1 helpers**.
- **Note on `r7-a F04` & `r7-b F04` (inherited pre-existing `tools/argcheck.py` candidates outside `c029` review scope):** Whole-ledger `tools/argcheck.py` reports conservative inherited candidates on pre-existing finalized checkpoints outside this checkpoint's required/affected review scope; those inherited pre-existing items remain qualified outside `c029` scope per prior finalized checkpoints and are not regressions introduced by `c029-deliv-b-v20-r15`.

---

## Scope & Summary

`c029-deliv-b-v20-r15` applies cleanly on top of finalized **Seq 26 (`c028-pkg5-scene-controllers-r5`, `232a8cec5`)** under the already-live **`armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`** models (**ZERO model transition**, **ZERO new U1 destructors**, **ZERO new R1 helpers**, **12 explicit `.c` -> `.cpp` moves unifying NW4C `nw::lyt::TextBox`/`nw::lyt::Material`/`nw::ut::FrameHeap` wrappers**).

- **Net Phase 2 credit:** **+40** newly matched functions / **+19,428 B** (`+1.73%`, advancing live progress from `3,053 / 4,545` `67.17%`, `380,652 B` `33.98%` to **`3,093 / 4,545` `68.05%`, `400,080 / 1,120,082 B` `35.72%`**).
- **Ledger counts:** **`3,026`** total units (`2,103` checked C + `923` waived C++, `+40` net new units plus `12` explicit `.c` -> `.cpp` moves).
- **Directly touched ledger sources (`120` total = `52` added/moved-to + `68` revised):**
  - **`game` (`108`):** `ARMCC 5.04 b82 -O3 -Otime` (`[INFERENCE]` reproducing profile; 100% of game-specific units).
  - **`middleware` (`9`):** `ARMCC 4.1 b791 -O3 -Otime` (`[INFERENCE]` reproducing profile; genuine NW4C/HWR/CTR-SDK units only).
  - **`sdk` (`3`):** `ARMCC 4.1 b791 -O2 -Otime` (`[INFERENCE]` reproducing profile; genuine CTR-SDK units only).
- **`config/names.json` (`+8` native C++ method names, all labeled `[INFERENCE]`):** `AbilityIntroScene::onEnter` (`0x001ac200`), `UserSelectScene::onEnter` (`0x001ba5b8`), `DevStub19Scene::onEnter` (`0x001e7748`), `UserSetupScene::onInit` (`0x001be248`), `nw::lyt::Material::SetTexCoordGenNum` (`0x0017fc7c`), `nw::lyt::Material::GetAlphaComparePtr` (`0x0014d254`), `nw::lyt::Material::GetBlendModePtr` (`0x0014d1ec`), and `nw::ut::FrameHeap::Destroy` (`0x001834a4`).
- **Revised/added headers (`38`):**
  - `include/game/archive.h`
  - `include/game/category_progress.h`
  - `include/game/character_panel.h`
  - `include/game/command_state.h`
  - `include/game/display_animation.h`
  - `include/game/functions.h`
  - `include/game/hwr_runtime.h`
  - `include/game/item_pages.h`
  - `include/game/material.h`
  - `include/game/messages.h`
  - `include/game/notification.h`
  - `include/game/prompt.h`
  - `include/game/radar.h`
  - `include/game/region_heap.h`
  - `include/game/render_state.h`
  - `include/game/reset_reference.h`
  - `include/game/resource_runtime.h`
  - `include/game/scene_animation.h`
  - `include/game/scene_classes.h`
  - `include/game/scene_enter_decls.h`
  - `include/game/screen.h`
  - `include/game/screen_transition.h`
  - `include/game/selection.h`
  - `include/game/selection_collections.h`
  - `include/game/selection_components.h`
  - `include/game/service_clients.h`
  - `include/game/sound_cache_registration.h`
  - `include/game/sound_track.h`
  - `include/game/task_runtime.h`
  - `include/game/text.h`
  - `include/game/text_renderer.h`
  - `include/game/texture_mapper.h`
  - `include/game/transition_state.h`
  - `include/game/w11_control.h`
  - `include/game/wave2_pure_c_decls.h`
  - `include/nw/lyt/lyt_Common.h`
  - `include/nw/lyt/lyt_Pane.h`
  - `include/nw/lyt/lyt_TextBox.h`

## Contract & Struct Unification Highlights

- **Clean NW4C Pane/TextBox Separation, FrameHeap Unification & Typed Receivers (zero `#pragma anon_unions`, zero `bindings[]` casts, zero manual `MaterialVTable`, zero `void *` receiver erasure):** Preserves Seq 25–26 canonical structs (`DisplayPane`, `DisplayBinding`, `BoundDisplayObject`, `MenuItem::tables[4]` with `hint_text`, `TopBgPanel`, `CharacterPanel`, `W6DisplayCollection`, `W18DisplayCollection`, `ItemPage`/`ItemPageVTable`); keeps `DisplayPaneLink` opaque in C and types `DisplayPaneLink::pane` solely as native `nw::lyt::TextBox *` in C++ (retiring `DisplayPaneBase` and the C `struct Material` body) while `DisplayPane` strictly models the target NW4C 3.7.5 `+0x13c`-material pane (`DisplayVertexPane` `+0x150` vertices); reconciles all four `nw::lyt::Pane` `BasePosition` accessors consistently around the low nibble (`0x0f`) and high nibble (`0xf0`); retires `RegionHeap`, `RegionBlock`, `ColoredDisplayBinding`, `TextureDisplayBinding`, `DisplayAnimationSlot`, `DisplaySurface`, `SurfaceTextState`, `SurfaceSize`, `W11jPaneAlpha`, and `MaterialVTable`; types `UserProfileDraft::name` and `func_0017060c` as `wchar_t`; types `func_0018271c`/`func_00182718`/`TransitionDisplayLink::object` as `struct BoundDisplayObject *`; adds `DisplayBinding::payload` (`link`/`chart`/`texture_mode`), `DisplayBinding::holder`, `BoundDisplayObject::bindings[3]`, `ProgressPanel`, unified `AnimationState`, `RadarWidget`/`RadarChart`, typed `func_0017a818(const struct ResourceDescriptor *, ...)`, and shared `scene_enter_decls.h` / `wave2_pure_c_decls.h`.
- **Single-symbol R1 helper update (zero new R1 helpers):**
  - Revised single-symbol R1 helper `src/game/common/question_hint_accessor.c` (`tier4_item_hint_id`, narrowed from `int` to `const unsigned short *` matching `MenuItem::tables[4]` `hint_text`).

## Explicit Dispatch-Table Qualification (`docs/rulings/2026-10-25-explicit-dispatch-tables.md`)

- **Reopened table installer `func_0015f890` (`src/models/func_0015f890/func_0015f890.cpp`):** Conservatively reopened by `tools/accept.py` via header/R1 dependency closure; installs the explicit `ItemPageVTable` (`data_00223508`, null/VFE cell + `func_0015f890`) onto `ItemPage`.
- **Native-C++ impossibility proof (verified in Seq 25 `docs/known-issues-c027-atomic-scene-v20-r6.md` Section 2 & re-verified in Seq 26):** Under `ARMCC 5.04 b82` (`game`), defining `ItemPage::~ItemPage()` as a native virtual destructor with no second virtual function in the 8-byte `data_00223508` table to serve as an undefined key function unconditionally emits forbidden `_ZTV8ItemPage`/`_ZTI8ItemPage`/`_ZTS8ItemPage` definitions and splits into a 36-byte D0 + 32-byte D1 pair rather than the single 44-byte `func_0015f890`. Accordingly, `func_0015f890` retains its explicit `ItemPageVTable` qualification (`status: "QUALIFIED"`).
- **Zero new explicit dispatch/callback tables (and retired legacy `MaterialVTable`):** `c029-deliv-b-v20-r15` introduces zero new manual/explicit dispatch or callback tables and retires the pre-existing `MaterialVTable` in `include/game/material.h` (`func_00181100` and `func_0017fda4` now use native `nw::lyt::Pane` / `nw::lyt::Material`, and `func_0014077c`/`func_0016a3e0`/`func_001d54b0`/`func_0017e6c8` were deferred).

## Source-Level & Target-Version Qualifications (`status: "QUALIFIED"`)

- **`func_001af244` (`src/game/record/record_mountain_tick.c`, inherited empty four-iteration counted loop):** Retains the inherited empty four-iteration loop originally qualified in `docs/known-issues-r002-rehome-c-clean-r4.md`; replacing it with `return 4;` shrinks the emitted extent from `0x14` (20 B) to `0x08` (8 B) and mismatches (`[INFERENCE]` code-generation qualification; `status: "QUALIFIED"`).
- **`func_001b4d58` (`src/game/question/question_carousel_tick.c`, empty per-slot hook loop):** Lines 48–55 and 74–77 define and call an empty `static void tick_slot(struct WidgetSlot *slot)` across 10 slots. Replacing the loop with `return 10;`, omitting the slot load, or removing the loop body shrinks the emitted extent from `0x170` to `0x164` and fails byte match (`[INFERENCE]` code-generation qualification; historical empty hook identity and outlining remain unproved).
- **`func_001d4554` (`src/nw4c/snd/snd_StreamSoundFileLoader_LoadFileHeader.cpp`, NW4C 3.7.5 vs 3.7.4 ABI drift):** Target NW4C 3.7.5 takes 4 core-register arguments `(StreamFileLoader *self, ResourceBlock *reader, void *buffer, unsigned int buffer_size)`, whereas the public NW4C 3.7.4 header (`include/nw/snd/snd_StreamSoundFileLoader.h`) embeds `m_Reader` inside `StreamSoundFileLoader` and declares `LoadFileHeader(void *, unsigned long)`. Method identity, target-3.7.5 ownership, and the unused 8-byte `stack_info.reserved_header` prefix (required solely to preserve the matching stack frame layout; never accessed directly, no historical enclosing object claimed) therefore remain `[INFERENCE]` (`status: "QUALIFIED"`).
- **Target NW4C 3.7.5 `nw::lyt` header adaptations (`include/nw/lyt/{lyt_Common,lyt_Pane,lyt_TextBox}.h` & `DisplayPane` `+0x13c` material):** `[INFERENCE]` `m_TextAlignment` (`+0xfd`), byte `m_IsPTDirty` (`+0xfe`), reconciled low-nibble/high-nibble `BasePosition` accessors (`GetBasePositionH/V`, `SetBasePositionH/V`, preserving `0xf0` when prior low nibble is in `0..8` and input value is in `0..2` without re-masking out-of-range inputs), `SetVerticalPosition` `u32` parameter, and `DisplayPane::material` (`+0x13c`, matching `DisplayVertexPane::vertices` at `+0x150` vs NW4C 3.7.4 `Picture` `+0x138`/`+0x14c`) reflect observed target NW4C 3.7.5 binary offsets (`status: "QUALIFIED"`).
- **Variadic `func_00174cc8` callers (`scene_02_enter.cpp`, `scene_10_enter.cpp`, `scene_19_enter.cpp`):** All variadic command arguments are uniformly converted to `W11BaseCommand *` before ellipsis passing; the unrecovered `func_00174cc8` callee extraction contract remains `[INFERENCE]` until `func_00174cc8` is reconstructed.

## Third-Party Provenance (`THIRD_PARTY.md`)

Both newly added NW4C C++ units and all `3` modified NW4C headers adapted from `ctrdecomp/NintendoWare4Ctr` pinned commit `15ddb5632db5a6f0d2f46e3827fc78df468684bd` (`GPL-3.0-only`) carry SPDX license headers, verified upstream paths (`HTTP 200` at the pinned commit), accurate upstream routine references, dated GPL-3.0 §5(a) modification notices, and `THIRD_PARTY.md` attribution (upstream license preserved in `src/nw4c/LICENSE.txt`):
- `src/nw4c/gfx/gfx_ResTextureMapper_Setup.cpp` (`sources/libraries/gfx/res/gfx_ResTextureMapper.cpp`, static `ResPixelBasedTextureMapper_Setup`)
- `src/nw4c/snd/snd_StreamSoundFileLoader_LoadFileHeader.cpp` (`sources/libraries/snd/snd_StreamSoundFileLoader.cpp`)
- `include/nw/lyt/lyt_Common.h`, `include/nw/lyt/lyt_Pane.h`, `include/nw/lyt/lyt_TextBox.h` (dated 2026-12-07 target NW4C 3.7.5 adaptation notices)

## Newly Credited Bound-Callee `inline_nop` Sites (`3` Callers)

All `3` newly credited callers invoking existing 4-byte `BX LR` image functions rewritten via `inline_nop` carry caller-visible `[INFERENCE]` callee-identity provenance comments (original erased NOP bytes do not independently establish historical callee identities):

| Function | Source | Bound `BX LR` Target(s) | `inline_nop` Count |
|---|---|---|---|
| `AbilityIntroScene::onEnter` (`0x001ac200`) | `src/game/scenes/scene_10_enter.cpp` | `func_001ef884` (`0x1ef884`) | `8` |
| `UserSelectScene::onEnter` (`0x001ba5b8`) | `src/game/scenes/scene_02_enter.cpp` | `func_001ef884` (`0x1ef884`) | `4` |
| `DevStub19Scene::onEnter` (`0x001e7748`) | `src/game/scenes/scene_19_enter.cpp` | `func_001ef884` (`0x1ef884`) | `3` |

## Complete R1 Caller & Companion Helper Inventory (`48` Callers)

All `48` R1 callers (`2` new `c029` callers + `46` unchanged Seq 26 R1 callers conservatively reopened by `tools/accept.py` due to header changes; **ZERO new R1 helpers**) carry `[INFERENCE]` removed-callee provenance qualifications (`status: "QUALIFIED"`):

| Function | Caller Source | Companion Helper Source(s) |
|---|---|---|
| `func_0010be58` | `src/models/func_0010be58/func_0010be58.c` | `src/models/func_0010be58/result_failure_bits.c` |
| `func_00112628` | `src/models/linear_buffer/func_00112628.c` | `src/models/linear_buffer/linear_buffer_allocator.c` |
| `func_00112b5c` | `src/models/linear_buffer/func_00112b5c.c` | `src/models/linear_buffer/linear_buffer_allocator.c` |
| `func_001131d4` | `src/models/linear_buffer/func_001131d4.c` | `src/models/linear_buffer/linear_buffer_allocator.c` |
| `func_00134190` | `src/wave20/func_00134190.cpp` | `src/engine/scene/helpers/destroy_text_writer_copy.c` |
| `func_0013f06c` | `src/models/func_0013f06c/func_0013f06c_unbound.cpp` | `src/models/func_0013f06c/frame_heap_unbound_hooks.c` |
| `func_0015f890` | `src/models/func_0015f890/func_0015f890.cpp` | `src/models/func_0015f890/text_base_destruction.c` |
| `func_0015f8f0` | `src/game/scenes/scene_12_question_setup.cpp` | `src/game/common/item_page_count_accessor.c`, `src/game/common/panel_answer_id_setter.c`, `src/models/func_001ddde4/item_identifier.c` |
| `func_00161650` | `src/game/scenes/scene_12_exit_impl.cpp` | `src/engine/scene/helpers/release_choice_transient.c` |
| `func_00167284` | `src/wave19/func_00167284.c` | `src/models/object_registration/animation_state.c` |
| `func_001686dc` | `src/game/scenes/scene_11_question_setup.cpp` | `src/game/common/item_page_count_accessor.c`, `src/game/common/panel_answer_id_setter.c`, `src/game/common/question_hint_accessor.c`, `src/models/func_001ddde4/item_identifier.c` |
| `func_00168d14` | `src/models/func_00168d14/func_00168d14.c` | `src/models/func_00168d14/character_panel_minimum.c` |
| `func_00169018` | `src/models2/training_visibility/func_00169018.c` | `src/models/func_001ddde4/item_accessors.c` |
| `func_0016e270` | `src/wave12/func_0016e270.cpp` | `src/models/object_registration/prompt_manager.c` |
| `func_00172e00` | `src/models/func_00172e00/transition-qualified-removed.cpp` | `src/models/func_00172e00/transition-C-setter.c` |
| `func_00173078` | `src/checkpoint12/intake-r29/final_func_00173078/func_00173078.cpp` | `src/checkpoint12/intake-r29/final_func_00173078/item_page_kind.c` |
| `func_001730ec` | `src/models/func_001730ec/func_001730ec_removed.c` | `src/models/func_001730ec/item_accessors.c`, `src/models/func_001730ec/item_value.c` |
| `func_00176e24` | `src/engine/scene/scene_release_components.c` | `src/engine/scene/helpers/release_deferred_lists.c` |
| `func_001819f4` | `src/wave18/func_001819f4.c` | `src/models/object_registration/drawing_input.c` |
| `func_00185bfc` | `src/wave7/func_00185bfc.c` | `src/models/object_registration/stream_manager.c` |
| `func_00185d1c` | `src/wave4/func_00185d1c.c` | `src/models/object_registration/object_manager.c` |
| `func_001916e8` | `src/wave7/func_001916e8.c` | `src/models/object_registration/stream_manager.c` |
| `func_001a00f8` | `src/models/func_001a00f8/func_001a00f8.c` | `src/models/func_001a00f8/transition_active.c` |
| `func_001a2814` | `src/models/func_001a2814/func_001a2814_tu.cpp` | `src/models/func_001a2814/tu441_removed_helpers.c` |
| `func_001a3ee0` | `src/models/func_001a2814/func_001a2814_tu.cpp` | `src/models/func_001a2814/tu441_removed_helpers.c` |
| `func_001a8048` | `src/models/transition_setters/func_001a8048_value_setter.c` | `src/models/transition_setters/transition_active.c` |
| `func_001a8224` | `src/game/scenes/scene_08_init.cpp` | `src/models/func_001ed874/category_initializers.c`, `src/models/func_001ed874/handle_panel_initializer.c`, `src/models/func_001ed874/selector_initializer.c` |
| `func_001ab680` | `src/game/scenes/scene_10_flow.cpp` | `src/game/common/item_pageset_set_content.c` |
| `func_001ac040` | `src/game/scenes/scene_10_init.cpp` | `src/models/func_001ed874/category_initializers.c`, `src/models/func_001ed874/handle_panel_initializer.c`, `src/models/func_001ed874/selector_initializer.c` |
| `func_001b0978` | `src/game/scenes/scene_04_init.cpp` | `src/models/func_001ed874/category_initializers.c`, `src/models/func_001ed874/handle_panel_initializer.c` |
| `func_001b48c8` | `src/checkpoint10/func_001b48c8.c` | `src/models/object_registration/sound_resource_cache.c` |
| `func_001b8908` | `src/models/func_001b8908/func_001b8908_removed.cpp` | `src/models/func_001b8908/panel_accessors.c` |
| `func_001b9f18` | `src/models/func_001b9f18/func_001b9f18.cpp` | `src/models/func_001b9f18/drawing_state.c` |
| `func_001ba338` | `src/game/scenes/scene_02_init.cpp` | `src/engine/scene/helpers/init_user_geometry.c` |
| `func_001bbfc4` | `src/game/scenes/scene_16_detail_update.cpp` | `src/game/common/menu_row_accessors.c` |
| `func_001bd68c` | `src/models/func_001bd68c/func_001bd68c.cpp` | `src/models/func_001bd68c/drawing_state.c` |
| `func_001bdc7c` | `src/game/scenes/scene_17_init.cpp` | `src/models/func_001ed874/handle_panel_initializer.c`, `src/models/func_001ed874/selector_initializer.c` |
| `func_001c09e8` | `src/game/user/user_setup_name_input_update.c` | `src/models/func_001b9f18/drawing_state.c` |
| `func_001ddde4` | `src/models/func_001ddde4/func_001ddde4.c` | `src/models/func_001ddde4/item_accessors.c`, `src/models/func_001ddde4/item_identifier.c` |
| `func_001dfcb0` | `src/game/training/training_item_category_step.c` | `src/models/func_001ddde4/item_accessors.c` |
| `func_001e0afc` | `src/models/func_001e0afc/training_initialize_grouped_reset.cpp` | `src/models/func_001e0afc/removed_initializers.c` |
| `func_001e52a8` | `src/game/extra/name_edit_input_update.c` | `src/models/func_001bd68c/drawing_state.c` |
| `func_001e5d38` | `src/models2/counted_resources/func_001e5d38.cpp` | `src/models/func_001730ec/item_accessors.c` |
| `func_001e6df8` | `src/game/common/item_page_set_populate.c` | `src/models/func_001e6df8/item_page_limit.c` |
| `func_001eade0` | `src/wave18/func_001eade0.cpp` | `src/models/object_registration/style_owner.c` |
| `func_001ed874` | `src/models/func_001ed874/func_001ed874.cpp` | `src/models/func_001ed874/category_initializers.c`, `src/models/func_001ed874/handle_panel_initializer.c`, `src/models/func_001ed874/selector_initializer.c` |
| `func_001f580c` | `src/checkpoint10/func_001f580c_default.c` | `src/models/object_registration/resource_service_lock.c` |
| `func_00216518` | `src/wave20/func_00216518.cpp` | `src/engine/scene/helpers/destroy_text_writer_copy.c` |

## Documented ARMCC Compiler Extensions (`docs/rulings/2026-10-17-armcc-extensions.md`)

### Directly Using ARMCC Compiler Extensions Across Full Review Scope (`13` files)

- `include/game/command_state.h`: `__forceinline`
- `include/game/screen.h`: `__forceinline`
- `src/engine/layout/message_layout_set_slot_enabled.c`: `__forceinline`
- `src/engine/layout/widget_controller_set_slot_enabled.c`: `__forceinline`
- `src/game/common/scroll_widget_drag_update.c`: `__forceinline`
- `src/game/extra/dev_scene_19_slider_clamp.c`: `__forceinline`
- `src/game/extra/name_edit_input_update.c`: `__forceinline`
- `src/game/question/question_carousel_tick.c`: `__forceinline`
- `src/game/scenes/scene_17_init.cpp (reopened)`: `__forceinline`
- `src/game/user/user_setup_name_input_update.c`: `__forceinline`
- `src/models/func_001b8908/func_001b8908_removed.cpp (reopened)`: `__forceinline`
- `src/sdk/gx/gsp_ipc_00020084_write_hw_regs_with_mask.c`: `__schedule_barrier`, `__svc(0x32)` (`svcSendSyncRequest`), CP15 TLS (`ctrIpcCommandBuffer` / `ctrGetThreadLocalStorage`)
- `src/sdk/misc/cfg_release_s_session.c`: `__forceinline`

### Declaration-Only Includes of `ctr/ipc.h` or `ctr/svc.h` (zero emitted SVC/CP15 instructions, `5` files)

- `include/game/service_clients.h`: includes `ctr/ipc.h` and/or `ctr/svc.h` for declarations/pure helpers only (zero direct SVC/CP15 instruction emission)
- `include/game/sound_track.h`: includes `ctr/ipc.h` and/or `ctr/svc.h` for declarations/pure helpers only (zero direct SVC/CP15 instruction emission)
- `src/sdk/apt/apt_register_handle_dtor.c`: includes `ctr/ipc.h` and/or `ctr/svc.h` for declarations/pure helpers only (zero direct SVC/CP15 instruction emission)
- `src/sdk/misc/cam_suspend_for_sleep.c`: includes `ctr/ipc.h` and/or `ctr/svc.h` for declarations/pure helpers only (zero direct SVC/CP15 instruction emission)
- `src/sdk/misc/cfg_acquire_s_session.cpp`: includes `ctr/ipc.h` and/or `ctr/svc.h` for declarations/pure helpers only (zero direct SVC/CP15 instruction emission)

## Complete Review-Scope Preserved `ORIGINAL BUG:` Inventory

### Directly Touched Files with `ORIGINAL BUG:` Comments (`43` files)

- `include/game/archive.h`: /* ORIGINAL BUG: the native serialized table indexes its one-element tail
- `include/nw/lyt/lyt_Pane.h`: * (func_0015e948/func_0015e954). ORIGINAL BUG: under the preserved int active
- `src/engine/archive/archive_load_ecd_dictionary_image.c`: /* ORIGINAL BUG: func_001971a0 (Archive_GetEntryData) can return NULL if entry lookup fails; dereferenced unchecked. */
- `src/engine/archive/archive_load_ecd_font_image.c`: /* ORIGINAL BUG: func_001971a0 (Archive_GetEntryData) can return NULL if entry lookup fails; dereferenced unchecked. */
- `src/engine/audio/audio_manager_fade_channel.c`: /* ORIGINAL BUG: caller-supplied channel values other than -1 are not
- `src/engine/audio/audio_manager_start_slot.c`: /* ORIGINAL BUG: caller-supplied slot values outside -1..15 (other than 16) are not bounds-checked. */
- `src/engine/layout/animation_object_advance.c`: /* ORIGINAL BUG: object->bound.bindings[index] is dereferenced without a null check. */
- `src/engine/layout/display_layer_clear_group.c`: /* ORIGINAL BUG: unlinking a non-head node clears cur->next = 0 before
- `src/engine/layout/display_pane_link_set_active.cpp`: /* ORIGINAL BUG: under the preserved int active signature, non-boolean values
- `src/engine/layout/message_layout_set_slot_enabled.c`: /* ORIGINAL BUG: layout is not checked for null and index is not bounds-checked
- `src/engine/scene/scene_component_001b41b8_release.c`: /* ORIGINAL BUG: unchecked allocation return from func_0019ffa8 */
- `src/engine/scene/scene_component_001b64b0_release.c`: /* ORIGINAL BUG: unchecked allocation return from func_0019ffa8 */
- `src/engine/scene/scroll_bar_set_offset.c`: /* ORIGINAL BUG: checks state->slots[1] instead of state->slots[2] and does not check ->asset before dereferencing. */; /* ORIGINAL BUG: state->drag_touch is dereferenced without a null check. */
- `src/game/ability/ability_icons_prepare.c`: /* ORIGINAL BUG: table (bss_00290e98[index]) is not null-checked before; /* ORIGINAL BUG: handles is not null-checked before indexing handles[i]. */
- `src/game/common/scroll_widget_drag_update.c`: /* ORIGINAL BUG: last_pos is overwritten with cur before computing
- `src/game/common/scroll_widget_next_update.c`: /* ORIGINAL BUG: slot->asset (cleared to null on release) and data_0023ecc4[0]
- `src/game/common/scroll_widget_prev_update.c`: /* ORIGINAL BUG: slot->asset (cleared to null on release) and data_0023ecc4[0]
- `src/game/exam/exam_new_badge_init.c`: /* ORIGINAL BUG: label setup is not skipped if allocation fails.
- `src/game/extra/name_edit_input_update.c`: /* ORIGINAL BUG: updating the cursor position assumes display_object is non-null. */
- `src/game/question/handwriting_build_hint_boxes.c`: /* ORIGINAL BUG: buf[12] is written without bounds checking if a line exceeds 11 characters. */
- `src/game/question/question_carousel_tick.c`: /* ORIGINAL BUG: component->inputs[i] is dereferenced without a null check. */
- `src/game/record/category_progress_bars_update.c`: /* ORIGINAL BUG: count is not bounds-checked against slots[5..16] (12 bar slots). */
- `src/game/record/radar_widget_init_buffers.c`: /* ORIGINAL BUG: a missing chart is not checked before its buffers are written. */
- `src/game/record/record_category_loader_step.c`: /* ORIGINAL BUG: cat from func_00167590 is not bounds-checked against [0, 11]. */; /* ORIGINAL BUG: cat_count and entries[i].category are not bounds-checked against 12. */
- `src/game/record/record_graph_render_bars.c`: /* ORIGINAL BUG: func_0016eea4 may return null on allocation failure and is
- `src/game/record/record_mountain_release.c`: /* ORIGINAL BUG: unchecked allocation return from func_0019ffa8. */
- `src/game/record/record_mountain_set_marker.c`: /* ORIGINAL BUG: screen->slots[1] is dereferenced without a null check. */; /* ORIGINAL BUG: ratio is not clamped to [0, 1] before indexing the mountain point tables. */; /* ORIGINAL BUG: bss_0024716c[5] comes from the non-throwing tagged allocator
- `src/game/record/record_mountain_set_progress.c`: /* ORIGINAL BUG: screen->slots[3] is dereferenced before any null check; /* ORIGINAL BUG: bss_0024716c[10] comes from the non-throwing tagged allocator
- `src/game/record/record_statistics_panel_prepare.c`: /* ORIGINAL BUG: break only exits the inner bit loop; word_count > 1 would continue past index 12. */
- `src/game/scenes/scene_02_enter.cpp`: /* ORIGINAL BUG: failed allocations from operator new / W11PositionCommand are forwarded as null
- `src/game/scenes/scene_10_enter.cpp`: /* ORIGINAL BUG: failed allocations from operator new / W11PositionCommand are forwarded as null
- `src/game/scenes/scene_19_enter.cpp`: /* ORIGINAL BUG: failed allocations from operator new / W11PositionCommand are forwarded as null
- `src/game/title/title_bottom_logo_prepare.c`: /* ORIGINAL BUG: table (bss_00290d28[i]) is dereferenced without a null check,
- `src/game/user/user_grade_badge_set.c`: /* ORIGINAL BUG: data_0023f014[0] is dereferenced without a null check. */
- `src/game/user/user_setup_name_input_update.c`: /* ORIGINAL BUG: updating the cursor position assumes second_asset is non-null. */
- `src/hwr/hwr_rebuild_segment_chain.c`: /* ORIGINAL BUG: data_0024385c and stroke index s (0..31) are not bounds-checked. */
- `src/hwr/hwr_recompute_active_segments.c`: /* ORIGINAL BUG: data_0024385c and stroke_count (0..31) are not bounds-checked. */
- `src/nw4c/gfx/gfx_ResTextureMapper_Setup.cpp`: /* ORIGINAL BUG: successful setup of a null texture is followed by dereference. */
- `src/nw4c/snd/snd_StreamSoundFileLoader_LoadFileHeader.cpp`: /* ORIGINAL BUG: func_0017ded4 returns null on unsupported reference types,
- `src/nw4c/snd/snd_func_001f28cc.c`: /* ORIGINAL BUG: unsupported reference types yield null, but the original
- `src/wave13/func_0014aaf4.cpp`: /* ORIGINAL BUG: Pane::GetMaterial() returns null when GetMaterialNum() == 0 (dereferenced
- `src/wave13/func_0014ab30.cpp`: /* ORIGINAL BUG: Pane::GetMaterial() returns null when GetMaterialNum() == 0;
- `src/wave13/func_00181100.cpp`: /* ORIGINAL BUG: allocation failure is not checked before this access. */; /* ORIGINAL BUG: Pane::GetMaterial() returns null when GetMaterialNum() == 0;

### Unchanged Reopened Review-Required Sources with `ORIGINAL BUG:` Comments (`10` files; also documented in Seq 25–26)

- `src/game/scenes/scene_02_init.cpp`: /* ORIGINAL BUG: x and y are uninitialized; func_00179030 returns without writing
- `src/game/scenes/scene_08_init.cpp`: /* ORIGINAL BUG: data_0023ecf4 is allocated with a non-throwing tagged allocator at
- `src/game/scenes/scene_10_flow.cpp`: /* ORIGINAL BUG: data_0023ecf4 is allocated with a non-throwing tagged allocator at
- `src/game/scenes/scene_11_question_setup.cpp`: /* ORIGINAL BUG: data_0023ecf4 (allocated via non-throwing startup allocator) is passed; /* ORIGINAL BUG: func_0017a4e8 may return null; page is passed unchecked to tier4_page_count. */; /* ORIGINAL BUG: page and item lookups are dereferenced unchecked. */
- `src/game/scenes/scene_12_question_setup.cpp`: /* ORIGINAL BUG: data_0023ecf4 (allocated via non-throwing startup allocator) is passed; /* ORIGINAL BUG: func_0017a4e8 may return null; page is passed unchecked to tier4_page_count. */; /* ORIGINAL BUG: page and item lookups are dereferenced unchecked. */
- `src/game/training/training_item_category_step.c`: /* ORIGINAL BUG: data_0023ecf4 (allocated via non-throwing startup allocator) is passed; /* ORIGINAL BUG: func_0017a4e8 may return NULL when the page table is empty or
- `src/models/func_001a2814/func_001a2814_tu.cpp`: /* ORIGINAL BUG: func_00179030 returns without writing x and y
- `src/models/func_001ddde4/func_001ddde4.c`: /* ORIGINAL BUG: data_0023ecf4 (allocated via non-throwing startup allocator) is passed; /* ORIGINAL BUG: the original dereferences page/item lookup results unchecked. */
- `src/models/func_001e0afc/training_initialize_grouped_reset.cpp`: * ORIGINAL BUG: passes data_0023ecf4 directly to TU924_page_count without
- `src/models2/training_visibility/func_00169018.c`: /* ORIGINAL BUG: func_0017a4e8 may return NULL for an empty or
