# Known Issues — `c040-names-rehome-r2`

## Scope & Summary

`c040-names-rehome-r2` replaces `c040-names-rehome` (staged as `c98a6d7e2`, failed both blind reviews on name quality,
reverted by `708305bda`). It keeps c040's byte-identical rehomes and names but re-reads every one of the `374` c040 names
against its matched source and callers, renames or drops what the source does not support, gives each receiver type one
prefix, and re-derives every move destination. It is rebased onto main `93501aa64` and composed and gated over
`config/matches.json` (seq 35, `c041-drift-wave`: `3,191` functions / `435,172 B`) plus this candidate, under the models
**`armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`**. Answers to each review finding are in
[Revisions from c040](#revisions-from-c040); the rebase onto seq 35 is in [Revisions in r3](#revisions-in-r3-rebase-onto-seq-35).

- **`0`** new functions; credited totals stay **`3,191 / 4,545`** functions and **`435,172 / 1,120,082 B`**. No source
  text, header, profile or author changes.
- **`126`** moves of accepted units (**`131`** functions, **`14,948 B`**): git renames with identical text
  from legacy folders into `src/{engine,game,sdk}/<area>/` and `src/hwr/bridge/`. Each unit keeps every ledger field
  except `source` and `reason`. Every moved unit re-MATCHes at its new path. c040 moved `142` units; the `16` whose only
  name is dropped here are left at their accepted paths (below).
- **`config/names.json`: `+355`** `[INFERENCE]` names (kind `function`, all credited): `201` keep their c040 spelling,
  `154` are renamed from c040 and `19` are dropped. **`5` accepted names
  are renamed** so that each receiver type has one prefix (old names removed, no alias kept). `7` other accepted entries
  change only in their evidence text: `6` cite a moved path, `1` cites a renamed name. The longer behaviour statements are in
  `docs/names/c040-evidence.md`. No definition or declaration changes. Two proposed labels already appear in source comments.
- **Headers:** none changed. No `include/nw/...` header, `src/nw4c` or `src/models` unit is touched.
- **Projected readability** (`tools/readability_report.py --check`, run on this tree): semantic names for creditable
  functions `1,521` -> **`1,876 / 4,545`** (`33.47%` -> `41.28%`); within credited matches `1,235 / 3,191` ->
  **`1,590 / 3,191`** (`38.70%` -> `49.83%`).

**Review footprint: `131` moved function rows** (no new, revised or reopened function; no header change, so no R1
caller is reopened) plus `355` new and `5` renamed name entries.

## Revisions from c040

Finding ids are the review records `accept/c040-names-rehome/reviews/claude-c040-a.json` (a-) and
`claude-c040-b.json` (b-). Every name was re-read by hand against its accepted source, its callees and its
`config/catalogue.json` callers; the per-name changes are listed in [Names renamed from c040](#names-renamed-from-c040-154) and [Names dropped](#names-dropped-19).

**Reviewer a (`claude-c040-a`, FAIL)**

- **a-F01 (blocker, `func_001543b8`):** name dropped and move undone. The function is the NDSP AUX-bus callback dispatcher
  (`AuxCallback` field, only caller `src/sdk/snd/ndsp_aux_process_samples.c`); `InputSession` came from the legacy
  `InputSessionContext` header type. As an SDK sound-library internal it is held for native names like its
  `ndsp_aux_*` siblings, and the unit stays at `src/checkpoint12/intake-r22/final_func_001543b8/func_001543b8.cpp`.
- **a-F02 (blocker, `func_00178f84`):** renamed `W6ListController_TakeSelected`; the evidence states that a set selection
  is reset through `func_001e8934` (a second call returns `-1`). File: `src/engine/layout/w6_list_controller_take_selected.cpp`,
  beside the other `W6ListController_` units (`21` in `src/engine/layout/`).
- **a-F03 (blocker):** the eight `Animation_*` names on `W6ListController` are now `W6ListController_GetItemSavedFrame`,
  `_SetItemPosition`, `_IsListVisible`, `_GetListMode`, `_SetListInteractive`, `_GetListPosition`, `_GetListBase`,
  `_GetItemPosition` (flag bit `0x1` = visible and `0x2` = interactive, as the group setters in `func_00179600` use them).
  `Engine_FreeRenderEntryPool` (`0x135ab8`) is `TaggedBufferState_FreeRecords` (`bss_0049cbc0` is a `TaggedBufferState`); its
  byte-identical twin `0x104cd8` (only caller `nnMain`'s exit sequence) is `TaggedBufferState_FreeRecordsOnExit`.
- **a-F04 (major):** one prefix per receiver type; see the [receiver-type table](#receiver-types-and-prefixes). All `30` names
  on `W6ListController` (28 new, 2 accepted renamed from `TouchGroup_`) use `W6ListController_`; the two start-motion names
  carry their axis: `W6ListController_StartListMotionY` (`0x16cf80`, flag `0x20`, `base[1]`) and `_StartListMotionX`
  (`0x1e96d4`, flag `0x10`, `base[0]`), with `_StartListMotionYRange` (`0x1e9754`). `W11jVisualOwner_SetNodeScale` /
  `_SetNumber`, `W11jItemController_SetRecordComponentFlag`, `DictionaryControl_SetEnabled` / `_SetSlotPosition`
  (`W11ControlScreen`), `ProgressPanel_SetSlotEnabled`, `MenuItem_GetTable3FirstEntry`, `ParameterRecord_Init`.
- **a-F05 (major):** the eight teardown helpers share one style, `<Owner>_Release[Top|Bottom]Resources`, owner named by the
  type or descriptor table they release, each homed with its callers: `MenuOptionGroup_ReleaseBottomResources` /
  `_ReleaseTopResources` (`src/game/title/`, beside `MenuOptionGroup_CreateTopDisplays`, `_SelectTopOption` and their
  title-scene callers), `W18DisplayCollection_ReleaseResources` (`src/game/ability/`), `W18WideDisplayCollection_ReleaseResources`
  (`src/game/record/`), `W6DisplayCollection_ReleaseResources`, `W17WideCollection_ReleaseResources`,
  `W17SmallCollection_ReleaseResources` (`src/game/menu/`), `PromptManager_ReleaseResources` (`src/game/extra/`). The
  same style is used for `UserSelectScene_`/`UserSetupScene_Release{Top,Bottom}Resources`, `ExamResultIconSlots_ReleaseResources`,
  `AnimationState_ReleaseResources` and `TransitionController_ReleaseResources`. None remains in `src/engine/`.
- **a-F06 (minor):** twins named in parallel and homed together: `AllocationRecordTable_FreeRecordsOnExit` (`0x105084`,
  `src/engine/graphics/allocation_record_table_free_records_on_exit.c`) / `AllocationRecordTable_FreeRecords` (`0x12d2e8`,
  same folder), named like their allocator `AllocationRecordTable_AllocateRecords`; `TaggedBufferState_FreeRecordsOnExit` /
  `_FreeRecords`; `W11HandleA_Ctor` / `W11HandleB_Ctor`; `ShaderConfiguration_Release` / `ShaderConfiguration_Dtor` (the
  second returns the object, the destructor shape); `MenuOptionGroup_SelectBottomOption` / `_SelectTopOption`;
  `Display_SetBindingTextureMode3` / `Display_SetBindingTextureMode2AndUnbind`; `DisplaySet_SetPositionX` / `_SetPositionY`;
  `MyKankenScene_StartFadeOut` / `TrainingScene_StartFadeOut`.
- **a-F07 (minor):** every evidence string that states a type -> handler mapping was re-checked against its source (`19`
  strings). All now read `3 Display_UpdateSlotFlag, 5 Display_SetLinkActive, 6 Display_SetPaneVisible` for activation and
  `5 Display_SetPosition3D, 6 Display_SetRotation` for position: `ProgressPanel_SetSlotEnabled`, `ScalarCollection_DeactivateEntry`
  (was `Display_DeactivateCollectionEntry`), `W6ListController_SetItemEnabled`, `DictionaryControl_SetSlotPosition`,
  `W6ListController_SetItemPosition` and `WidgetSlot_SetPositionXY` were corrected, in `config/names.json` and the appendix.
- **a-F08 (minor):** the `6` accepted evidence strings and `4` docs (`docs/SUBSYSTEM_CITATIONS.md`,
  `docs/subsystems/archive-and-romfs.md`, `docs/subsystems/graphics-and-layout.md`, `docs/LINKER.md`) now cite the new paths;
  stale `src/` paths in `config/names.json` are back to the `8` present at seq 33 (still `8` at seq 35).
- **a-F09 (note):** mechanics-only names now name the purpose the source shows: `Display_GetBindingFontSize`,
  `Display_SetPartFontSize`, `Display_SetTextTopColor`, `ArrayOwner_Dtor`, `HeapArena_Finalize`,
  `AbilityDetourScene_RefreshModeDisplay`, `IdiomDictionaryScene_ShowCurrentItem`, `CharacterPanel_SelectAndSetCharacter`.
- **a-F10 (note):** evidence lengths are measured on the committed file: `256.3` characters on average, at most `439`
  (`MenuOptionGroup_ReleaseBottomResources`).
- **a-F11 (note):** argcheck re-run on the r2 composed ledger: `58` flagged functions, `100` issues and `640` notes; all issues and notes are inherited from seq 35 (see Caller-Contract Audit).
- **a-F12 (note):** the extension inventory is re-derived over the r2 moved units (below), with b-F06 added.

**Reviewer b (`claude-c040-b`, FAIL)**

- **b-F01 (blocker):** as a-F03/a-F04: one prefix (`W6ListController_`) on the type; no `WidgetController_` name is on
  `W6ListController` (`WidgetController_StartListMotion` / `_UpdateListMotions` -> `W6ListController_StartListMotionY` /
  `_UpdateListMotions`); the axis is in both start-motion names; `TransformEntry_Reset` -> `W6ListController_ResetTransformEntry`.
- **b-F02 (major):** as a-F02 (`W6ListController_TakeSelected`).
- **b-F03 (minor):** as a-F03/a-F06 (`TaggedBufferState_` and `AllocationRecordTable_` twins, both pairs in `src/engine/graphics/`).
- **b-F04 (minor):** the `bss_00290120` category table: `QuestionBank_` throughout (`QuestionBank_FindCategoryItemIndex`,
  `_FindCategoryMemberSelection`, `_GetCategoryItemLimit`; `QuestionBank_SetCategoryItemRect` -> `_SetCategoryItemValues`,
  since its readers multiply `values[mode][0] * values[mode][1]`); `W11jVisualOwner_DeactivateAllNodes`; on `CharacterPanel`
  `CharacterPanel_SetSlot7Active`, `_DeactivateModeSlots`, `_IsModeSlotAnimationPlaying`, `_SetSlots19To26Active` and the
  accepted `WidgetController_SetSlotActive` -> `CharacterPanel_SetSlotActive`; `MenuOptionGroup_CreateBottomDisplays` /
  `_CreateTopDisplays`, `MenuOptionGroup_RequestTopDescriptorTable`; `RadarWidget_GetVertexPosition`; `AnimationState_`
  (`_GetBoundState`, `_SetEnabled`, `_SetBarPosition`; `AnimationTrack_Update` is dropped in r3), so `Animation_` stays with the
  animation clock. Siblings: `UserSelectScene_ReleaseTopResources` / `_ReleaseBottomResources`,
  `UserSetupScene_ReleaseTopResources` / `_ReleaseBottomResources`, `MyKankenScene_` / `TrainingScene_UpdateScrollControls`
  and `_StartFadeOut`, `UserSave_SetFlag01` / `UserSave_IsFlag01Set`, and the `-1` initializers as constructors
  (`W11HandleA_Ctor`, `W11HandleB_Ctor`, `ParameterValue_Ctor`, `ParameterRecord_Ctor`; `Handle_SetSlotToMinusOne` is
  dropped, its receiver being an address-named type). Mechanics-only: `ChoiceCollection_DeactivateAllChoices`,
  `W6ListController_UpdateAllLists`, `RadarWidget_ReleaseChartBuffers`, `AbilityDetourScene_RefreshModeDisplay`.
- **b-F05 (minor):** every destination was re-derived with the rule below. `MenuItem_GetTable1Entry` / `_GetTable2Entry` and
  `ItemPage_Init` -> `src/game/question/`; `MenuOptionGroup_CreateTopDisplays` and both `MenuOptionGroup_Release*Resources`
  -> `src/game/title/`; both `PromptManager_` units -> `src/game/extra/`.
- **b-F06 (minor):** `func_0013e260` (`src/sdk/misc/ac_connect_async.cpp`) also lists the header `static __inline`
  `ctrIpcStaticBufferDescriptor` (`include/ctr/ipc.h`); no other moved unit calls a header `static __inline` function.
- **b-F07 (note):** lengths as in a-F10; the not-moved list below names, per unit, the function that has no name.
- **b-F08 (note):** totals, moves and build re-derived for r2 ([Packager Gates](#packager-gates-pre-prepare-toolsacceptpy-not-run)).
- **b-F09 (note):** mechanical checks repeated on r2: all `355` new entries are kind `function` at credited addresses with
  no prior name, no address or case-insensitive name collision, and every evidence path equals the defining source in the
  composed ledger. Call-site clauses are c040's (re-derived by both reviewers), with renamed callers substituted.
- **b-F10 (note):** argcheck as in a-F11.
- **b-F11 (note):** `include/game/selection_collections.h` (C++ view and C body of the same structs) is inherited and
  unchanged; still open for a later header cleanup.

## Revisions in r3 (rebase onto seq 35)

r2 was staged on the first c043 stage, which was later reverted. r3 is the same checkpoint cherry-picked onto main
`93501aa64` (seq 35: `c043-nw4c-names-r3` seq 34, `c041-drift-wave` seq 35); nothing from the reverted c043 stage is carried.

- **`config/names.json`:** all 431 names added in seq 34 and all seven spellings introduced in seq 35 retain their exact
  entries. None of the 355 new addresses had a seq 35 name; none of their spellings collides case-insensitively. No c041
  candidate unit shares a move destination. Historical ledgers and receipts keep their recorded paths.
  Three call-site clauses now cite `_ZN9ExamScene6onInitEv`, which replaced the caller name `ExamScene_Prepare`.
- **NW4C internals found through the c043-r3 names (`13` names dropped):** c043-r3 named the NintendoWare vtables and
  many library functions. Re-checking every name here against them showed `13` c040 names on NintendoWare library
  functions: nine are slots of NintendoWare vtables (`nw::lyt::Picture`, `nw::font::ResFontBase`, the `nw::snd` sound
  vtables, `WaveSoundPlayer`, the `SoundDataManager` block, `internal::Task`), one is only called by `nw::snd::SoundHeap::Alloc`,
  one tears down the frame heap it allocates from, and one is the `nw::snd` sequence-track tick. One more reads the
  `nw::lyt::AnimTransform` frame size. They are dropped and held for native names like the other library internals;
  the `10` of them that c040 moved stay at their accepted paths. Each is listed under [Names dropped](#names-dropped-19).
- **c041 retyped two receivers:** `func_001c0f5c` now takes `struct ExamResultIconSlots *` (was `struct WidgetSlot **`); its
  name becomes `ExamResultIconSlots_ReleaseResources` and its statement follows the revised source (each `PairHandle` is
  zeroed whole). `func_00177bcc` now takes the unused `struct L041PromptTable *`; `TextChoices_GetEntryByCategoryAndKind`
  keeps its name (the prefix is the owner of the global `bss_00290ec4` it reads) and its statement names the argument.
  c041 also changed the text of one moved unit (`src/wave14/func_001677a4.cpp`, a `signed char` cast); the move carries
  the seq 35 text unchanged. No c041 unit is created at or moved to a destination used here.
- **Ledger:** every moved unit's seq 35 ledger entry equals its seq 33 entry apart from `source` and `reason`, so the
  candidate units are unchanged except for the `10` removed moves. All gates were re-run on the seq 35 ledger.

## Moves (`126` units, `131` functions)

Destination rule: the folder that already holds most accepted units whose names share the unit's prefix (after the
renames here); with no such folder or a tie, the area of the unit's callers and data. File names are the snake-case
name of the unit's first function (SDK wrappers drop their `CTR_` / `nn_` prefix, IPC wrappers keep their command id,
units defining mangled C++ members keep c040's descriptive file name). `Overlay name`
is the name at that address after this checkpoint (`new` = added here).

| Function | Size | Profile | From | To | Overlay name | Source edit |
| --- | ---: | --- | --- | --- | --- | --- |
| `func_0018269c` | 96 B | `game` | `src/wave9/func_0018269c.c` | `src/engine/archive/archive_get_entry_data.c` | `Archive_LookupEntryOffset` | none (git rename) |
| `func_001851f0` | 156 B | `game` | `src/wave9/func_0018269c.c` | `src/engine/archive/archive_get_entry_data.c` | `Archive_LookupCacheEntry` | none (git rename) |
| `func_001971a0` | 124 B | `game` | `src/wave9/func_0018269c.c` | `src/engine/archive/archive_get_entry_data.c` | `Archive_GetEntryData` | none (git rename) |
| `func_00104d30` | 20 B | `game` | `src/wave16/func_00104d30.c` | `src/engine/archive/archive_reset_cache_table_ptr.c` | `Archive_ResetCacheTablePtr` | none (git rename) |
| `func_00103258` | 136 B | `game` | `src/pilot/loop_cleanup.c` | `src/engine/archive/archive_term_cache_and_toc_tables.c` | `Archive_TermCacheTable` | none (git rename) |
| `func_00103358` | 116 B | `game` | `src/pilot/loop_cleanup.c` | `src/engine/archive/archive_term_cache_and_toc_tables.c` | `Archive_TermTocTable` | none (git rename) |
| `func_00104dd8` | 24 B | `game` | `src/wave16/func_00104dd8.c` | `src/engine/archive/save_fs_worker_reset_work_items.c` | `SaveFsWorker_ResetWorkItems` | none (git rename) |
| `func_0018ff34` | 120 B | `game` | `src/checkpoint10/func_0018ff34.cpp` | `src/engine/archive/save_fs_worker_seek_and_write_chunk.cpp` | `SaveFsWorker_SeekAndWriteChunk` (new) | none (git rename) |
| `func_0010af8c` | 340 B | `game` | `src/checkpoint15/recon-small/filesystem_worker.cpp` | `src/engine/archive/save_fs_worker_thread_main.cpp` | `SaveFsWorker_ThreadMain` | none (git rename) |
| `func_00104d58` | 20 B | `game` | `src/wave16/func_00104d58.c` | `src/engine/audio/audio_manager_deactivate.c` | `AudioManager_Deactivate` | none (git rename) |
| `func_00170234` | 100 B | `game` | `src/checkpoint11/intake-r7/np017/func_00170234.cpp` | `src/engine/audio/audio_manager_is_channel_active.cpp` | `AudioManager_IsChannelActive` | none (git rename) |
| `func_0014b5d8` | 52 B | `game` | `src/retries/func_0014b5d8.cpp` | `src/engine/audio/deferred_queue_insert_entry.cpp` | `DeferredQueue_InsertEntry` (new) | none (git rename) |
| `func_00105084` | 64 B | `game` | `src/pilot/loop_resources.c` | `src/engine/graphics/allocation_record_table_free_records_on_exit.c` | `AllocationRecordTable_FreeRecordsOnExit` (new) | none (git rename) |
| `func_00103978` | 52 B | `game` | `src/checkpoint10/func_00103978.c` | `src/engine/graphics/font_sheet_init.c` | `FontSheet_Init` | none (git rename) |
| `func_00104abc` | 140 B | `game` | `src/wave18/func_00104abc.cpp` | `src/engine/graphics/renderer_shutdown_state_cleanup.cpp` | `RendererShutdownState_Cleanup` (new) | none (git rename) |
| `func_0010dd88` | 224 B | `game` | `src/checkpoint10/func_0010dd88.cpp` | `src/engine/graphics/renderer_state_init.cpp` | `RendererState_Init` (new) | none (git rename) |
| `func_00117684` | 92 B | `game` | `src/checkpoint11/func_00117684.cpp` | `src/engine/graphics/shader_configuration_dtor.cpp` | `ShaderConfiguration_Dtor` (new) | none (git rename) |
| `func_0010de68` | 556 B | `game` | `src/large/func_0010de68.c` | `src/engine/graphics/shader_resource_setup_by_kind.c` | `ShaderResource_SetupByKind` (new) | none (git rename) |
| `func_00106120` | 20 B | `game` | `src/wave16/func_00106120.c` | `src/engine/graphics/texture_registry_init.c` | `TextureRegistry_Init` | none (git rename) |
| `func_00104f90` | 52 B | `game` | `src/wave6/func_00104f90.c` | `src/engine/graphics/texture_registry_release.c` | `TextureRegistry_Release` | none (git rename) |
| `func_0010d644` | 148 B | `middleware` | `src/checkpoint10/func_0010d644.cpp` | `src/engine/graphics/viewport_bind_target_with_full_viewport.cpp` | `Viewport_BindTargetWithFullViewport` (new) | none (git rename) |
| `func_00191134` | 16 B | `game` | `src/wave8/func_00191134.c` | `src/engine/layout/animation_get_interval.c` | `Animation_GetInterval` | none (git rename) |
| `func_00174cb0` | 24 B | `game` | `src/wave11/func_00174cb0.cpp` | `src/engine/layout/array_owner_ctor.cpp` | `ArrayOwner_Ctor` (new) | none (git rename) |
| `func_00181448` | 160 B | `game` | `src/wave11/func_00181448.c` | `src/engine/layout/display_queue_enqueue.c` | `DisplayQueue_Enqueue` | none (git rename) |
| `func_0015e948` | 12 B | `game` | `src/wave6/func_0015e948.c` | `src/engine/layout/display_set_link_active.c` | `Display_SetLinkActive` | none (git rename) |
| `func_0015e830` | 148 B | `game` | `src/checkpoint11/alignment_vertical-r15.cpp` | `src/engine/layout/display_set_pane_text_and_base_position_v.cpp` | `Display_SetPaneTextAndBasePositionV` (new) | none (git rename) |
| `func_001826fc` | 28 B | `game` | `src/wave6/func_001826fc.c` | `src/engine/layout/display_set_pane_visible.c` | `Display_SetPaneVisible` | none (git rename) |
| `func_0015e684` | 20 B | `game` | `src/retries/func_0015e684.c` | `src/engine/layout/display_set_position_3d.c` | `Display_SetPosition3D` | none (git rename) |
| `func_00181700` | 36 B | `game` | `src/wave7/func_00181700.c` | `src/engine/layout/display_set_rotation.c` | `Display_SetRotation` | none (git rename) |
| `func_001816e0` | 32 B | `game` | `src/wave7/func_001816e0.c` | `src/engine/layout/display_set_scale_2d.c` | `Display_SetScale2D` | none (git rename) |
| `func_0015e4a8` | 96 B | `game` | `src/wave20/func_0015e4a8.cpp` | `src/engine/layout/display_set_text_spacing.cpp` | `Display_SetTextSpacing` (new) | none (git rename) |
| `func_00195a08` | 72 B | `game` | `src/wave6/func_00195a08.c` | `src/engine/layout/display_update_slot_flag.c` | `Display_UpdateSlotFlag` | none (git rename) |
| `func_001ad6ec` | 28 B | `game` | `src/wave7/func_001ad6ec.cpp` | `src/engine/layout/message_layout_set_entry2_animation_pos.cpp` | `MessageLayout_SetEntry2AnimationPos` (new) | none (git rename) |
| `func_0016ec28` | 68 B | `middleware` | `src/wave11/func_0016ec28.c` | `src/engine/layout/motion_state_play.c` | `MotionState_Play` | none (git rename) |
| `func_0016ec6c` | 24 B | `sdk` | `src/wave11/func_0016ec6c.c` | `src/engine/layout/motion_state_set_looping.c` | `MotionState_SetLooping` | none (git rename) |
| `func_00169878` | 124 B | `middleware` | `src/wave19/func_00169878.c` | `src/engine/layout/packed_record_set_find.c` | `PackedRecordSet_Find` | none (git rename) |
| `func_001351bc` | 116 B | `sdk` | `src/wave15/func_001351bc.c` | `src/engine/layout/resource_event_pool_destroy.c` | `ResourceEventPool_Destroy` (new) | none (git rename) |
| `func_0015dc14` | 92 B | `game` | `src/wave14/func_0015dc14.cpp` | `src/engine/layout/text_format_container_set_formatted_text.cpp` | `TextFormatContainer_SetFormattedText` (new) | none (git rename) |
| `func_001721d8` | 12 B | `game` | `src/wave11/func_001721d8.cpp` | `src/engine/layout/w11_handle_a_ctor.cpp` | `W11HandleA_Ctor` (new) | none (git rename) |
| `func_001748ac` | 12 B | `game` | `src/wave11/func_001748ac.cpp` | `src/engine/layout/w11_handle_b_ctor.cpp` | `W11HandleB_Ctor` (new) | none (git rename) |
| `func_00178f84` | 44 B | `game` | `src/wave8/func_00178f84.cpp` | `src/engine/layout/w6_list_controller_take_selected.cpp` | `W6ListController_TakeSelected` (new) | none (git rename) |
| `func_001ebca0` | 260 B | `game` | `src/checkpoint10/func_001ebca0_canonical.cpp` | `src/engine/scene/scene_flush_pending_display_update.cpp` | `Scene_FlushPendingDisplayUpdate` (new) | none (git rename) |
| `func_00177b10` | 24 B | `game` | `src/wave10/func_00177b10.cpp` | `src/engine/scene/scene_set_deferred_callback.cpp` | `Scene_SetDeferredCallback` | none (git rename) |
| `func_0014793c` | 88 B | `sdk` | `src/checkpoint10/func_0014793c.c` | `src/engine/scene/transition_curtain_reset.c` | `TransitionCurtain_Reset` | none (git rename) |
| `func_001071cc` | 32 B | `game` | `src/wave9/func_001071cc.c` | `src/engine/system/engine_boot_initialize.c` | `Engine_BootInitialize` | none (git rename) |
| `func_001852f4` | 4 B | `game` | `src/wave4/func_001852f4.c` | `src/engine/system/engine_delete_wrapper.c` | `Engine_DeleteWrapper` | none (git rename) |
| `func_0019dd28` | 40 B | `game` | `src/wave17/func_0019dd28.cpp` | `src/engine/system/heap_arena_finalize.cpp` | `HeapArena_Finalize` (new) | none (git rename) |
| `func_001b7308` | 52 B | `game` | `src/retries/func_001b7308.cpp` | `src/engine/system/joined_handle_owner14_dtor.cpp` | `JoinedHandleOwner14_Dtor` (new) | none (git rename) |
| `func_001bba58` | 52 B | `game` | `src/retries/func_001bba58.cpp` | `src/engine/system/joined_handle_owner18_dtor.cpp` | `JoinedHandleOwner18_Dtor` (new) | none (git rename) |
| `func_0019ebd0` | 68 B | `game` | `src/checkpoint10/func_0019ebd0.cpp` | `src/engine/system/resource_publication_publish.cpp` | `ResourcePublication_Publish` | none (git rename) |
| `func_0020e32c` | 24 B | `game` | `src/checkpoint10/func_0020e32c.cpp` | `src/engine/system/service_runtime_init_result.cpp` | `ServiceRuntime_InitResult` (new) | none (git rename) |
| `func_00148304` | 84 B | `game` | `src/retries/func_00148304.cpp` | `src/engine/system/service_workers_dtor.cpp` | `ServiceWorkers_Dtor` (new) | none (git rename) |
| `func_00215eac` | 8 B | `game` | `src/wave8/func_00215eac.cpp` | `src/engine/system/signal_callback_signal_event.cpp` | `SignalCallback_SignalEvent` (new) | none (git rename) |
| `func_0015dc70` | 236 B | `game` | `src/wave12/func_0015dc70.cpp` | `src/engine/system/system_get_date_time.cpp` | `System_GetDateTime` | none (git rename) |
| `func_00195ad0` | 156 B | `game` | `src/wave16/func_00195ad0.c` | `src/engine/system/task_scheduler_remove_task.c` | `TaskScheduler_RemoveTask` | none (git rename) |
| `func_001074d0` | 32 B | `game` | `src/wave9/func_001074d0.c` | `src/engine/system/task_scheduler_remove_task2_if_enabled.c` | `TaskScheduler_RemoveTask2IfEnabled` (new) | none (git rename) |
| `func_00190688` | 32 B | `sdk` | `src/wave17/func_00190688.c` | `src/engine/system/task_scheduler_set_callback.c` | `TaskScheduler_SetCallback` | none (git rename) |
| `func_00186944` | 24 B | `game` | `src/wave17/func_00186944.c` | `src/engine/system/task_scheduler_set_wait.c` | `TaskScheduler_SetWait` | none (git rename) |
| `func_00170f6c` | 88 B | `game` | `src/wave18/func_00170f6c.cpp` | `src/game/ability/w18_display_collection_release_resources.cpp` | `W18DisplayCollection_ReleaseResources` (new) | none (git rename) |
| `func_00175838` | 16 B | `game` | `src/wave11/func_00175838.c` | `src/game/common/app_selection_get_screen.c` | `AppSelection_GetScreen` | none (git rename) |
| `func_0016e3e0` | 156 B | `game` | `src/wave10/func_0016e3e0.cpp` | `src/game/common/character_panel_apply_slot_name_table.cpp` | `CharacterPanel_ApplySlotNameTable` (new) | none (git rename) |
| `func_001b54ec` | 268 B | `game` | `src/checkpoint10/func_001b54ec.cpp` | `src/game/common/character_panel_set_slots_active.cpp` | `CharacterPanel_SetSlotsActive` (new) | none (git rename) |
| `func_001b376c` | 344 B | `game` | `src/checkpoint11/choice_activation-r8.cpp` | `src/game/common/choice_grid_activate_entry_objects.cpp` | `ChoiceGrid_ActivateEntryObjects` (new) | none (git rename) |
| `func_00167860` | 96 B | `game` | `src/wave8/func_00167860.cpp` | `src/game/common/item_page_set_init.cpp` | `ItemPageSet_Init` (new) | none (git rename) |
| `func_001b7d50` | 92 B | `game` | `src/checkpoint10/resume_names_varargs.cpp` | `src/game/common/name_table_populate_names.cpp` | `NameTable_PopulateNames` | none (git rename) |
| `func_00190c1c` | 240 B | `game` | `src/checkpoint10/func_00190c1c.c` | `src/game/common/question_bank_set_category_pattern_members.c` | `QuestionBank_SetCategoryPatternMembers` (new) | none (git rename) |
| `func_0016de90` | 124 B | `sdk` | `src/sdk2/func_0016de90.cpp` | `src/game/common/scalar_collection_deactivate_entry.cpp` | `ScalarCollection_DeactivateEntry` (new) | none (git rename) |
| `func_001b695c` | 176 B | `game` | `src/checkpoint11/scalar_collection.cpp` | `src/game/common/scalar_collection_get_instance.cpp` | `ScalarCollection_GetInstance` (new) | none (git rename) |
| `func_001b6904` | 88 B | `game` | `src/checkpoint11/func_001b6904.cpp` | `src/game/common/selection_collections_destroy.cpp` | `_ZN14PairCollectionD2Ev` | none (git rename) |
| `func_001b6b9c` | 88 B | `game` | `src/checkpoint11/func_001b6904.cpp` | `src/game/common/selection_collections_destroy.cpp` | `_ZN16ScalarCollectionD2Ev` | none (git rename) |
| `func_001b7cf8` | 88 B | `game` | `src/checkpoint11/func_001b6904.cpp` | `src/game/common/selection_collections_destroy.cpp` | `ChoiceCollection_Dtor` (new) | none (git rename) |
| `func_001aced0` | 88 B | `game` | `src/checkpoint11/slot_teardown.cpp` | `src/game/common/selection_set2_dtor.cpp` | `SelectionSet2_Dtor` (new) | none (git rename) |
| `func_001c3010` | 88 B | `game` | `src/checkpoint10/func_001c3010.cpp` | `src/game/common/timed_display_controller_dtor.cpp` | `TimedDisplayController_Dtor` (new) | none (git rename) |
| `func_0017a9b4` | 220 B | `game` | `src/checkpoint10/func_0017a9b4.cpp` | `src/game/common/top_bg_panel_set_all_slots_enabled.cpp` | `TopBgPanel_SetAllSlotsEnabled` (new) | none (git rename) |
| `func_0017a71c` | 200 B | `game` | `src/checkpoint10/collect-r2/func_0017a71c.cpp` | `src/game/common/top_bg_panel_set_slot_enabled.cpp` | `TopBgPanel_SetSlotEnabled` (new) | none (git rename) |
| `func_001c1dc4` | 24 B | `game` | `src/wave17/func_001c1dc4.cpp` | `src/game/exam/exam_scene_request_new_icon_descriptor_table.cpp` | `ExamScene_RequestNewIconDescriptorTable` (new) | none (git rename) |
| `func_001c1600` | 104 B | `game` | `src/checkpoint10/func_001c1600.cpp` | `src/game/extra/prompt_manager_release_resources.cpp` | `PromptManager_ReleaseResources` (new) | none (git rename) |
| `func_001c16e8` | 24 B | `game` | `src/wave17/func_001c16e8.cpp` | `src/game/extra/prompt_manager_request_descriptor_table.cpp` | `PromptManager_RequestDescriptorTable` (new) | none (git rename) |
| `func_001c1700` | 148 B | `game` | `src/wave12/func_001c1700.cpp` | `src/game/extra/prompt_manager_tick_delay.cpp` | `PromptManager_TickDelay` (new) | none (git rename) |
| `func_001c1abc` | 88 B | `game` | `src/wave17/func_001c1abc.cpp` | `src/game/menu/w17_small_collection_release_resources.cpp` | `W17SmallCollection_ReleaseResources` (new) | none (git rename) |
| `func_001c2d74` | 92 B | `game` | `src/wave17/func_001c2d74.cpp` | `src/game/menu/w17_wide_collection_release_resources.cpp` | `W17WideCollection_ReleaseResources` (new) | none (git rename) |
| `func_001c29ac` | 136 B | `game` | `src/wave17/func_001c29ac.cpp` | `src/game/menu/w6_display_collection_release_resources.cpp` | `W6DisplayCollection_ReleaseResources` (new) | none (git rename) |
| `func_001677a4` | 188 B | `game` | `src/wave14/func_001677a4.cpp` | `src/game/question/item_page_init.cpp` | `ItemPage_Init` (new) | none (git rename) |
| `func_00178f5c` | 40 B | `game` | `src/checkpoint11/text_table_lookup-r9.c` | `src/game/question/menu_item_get_table1_entry.c` | `MenuItem_GetTable1Entry` (new) | none (git rename) |
| `func_001eb694` | 40 B | `game` | `src/wave12/func_001eb694.c` | `src/game/question/menu_item_get_table2_entry.c` | `MenuItem_GetTable2Entry` (new) | none (git rename) |
| `func_001c13f4` | 88 B | `game` | `src/wave18/func_001c13f4.cpp` | `src/game/record/w18_wide_display_collection_release_resources.cpp` | `W18WideDisplayCollection_ReleaseResources` (new) | none (git rename) |
| `func_0016c9f0` | 272 B | `game` | `src/wave15/func_0016c9f0.c` | `src/game/scenes/idiom_dictionary_scene_refresh_page.c` | `IdiomDictionaryScene_RefreshPage` (new) | none (git rename) |
| `func_0016dae8` | 220 B | `game` | `src/wave19/func_0016dae8.c` | `src/game/scenes/idiom_dictionary_scene_set_input_mode.c` | `IdiomDictionaryScene_SetInputMode` (new) | none (git rename) |
| `func_001bbdd4` | 496 B | `game` | `src/checkpoint10/collect-r2/func_001bbdd4.cpp` | `src/game/scenes/idiom_dictionary_scene_update_options_menu.cpp` | `IdiomDictionaryScene_UpdateOptionsMenu` (new) | none (git rename) |
| `func_0016d600` | 220 B | `game` | `src/wave19/func_0016d600.c` | `src/game/scenes/kanji_dictionary_scene_set_input_mode.c` | `KanjiDictionaryScene_SetInputMode` (new) | none (git rename) |
| `func_001e3050` | 80 B | `game` | `src/wave19/func_001e3050.cpp` | `src/game/scenes/question_handwriting_scene_init_entry_table.cpp` | `QuestionHandwritingScene_InitEntryTable` (new) | none (git rename) |
| `func_001e807c` | 384 B | `game` | `src/wave11/func_001e807c.cpp` | `src/game/scenes/title_screen_scene_prepare.cpp` | `_ZN16TitleScreenScene6onInitEv` | none (git rename) |
| `func_001e387c` | 224 B | `game` | `src/wave19/func_001e387c.cpp` | `src/game/scenes/title_splash_scene_prepare.cpp` | `_ZN16TitleSplashScene6onInitEv` | none (git rename) |
| `func_0016c0f8` | 88 B | `game` | `src/checkpoint11/func_0016c0f8.cpp` | `src/game/scenes/user_setup_scene_apply_action_list.cpp` | `UserSetupScene_ApplyActionList` (new) | none (git rename) |
| `func_001b6c90` | 156 B | `game` | `src/checkpoint15/func_001b6c90.cpp` | `src/game/title/menu_option_group_create_top_displays.cpp` | `MenuOptionGroup_CreateTopDisplays` (new) | none (git rename) |
| `func_001685c0` | 88 B | `game` | `src/checkpoint10/func_001685c0.cpp` | `src/game/title/menu_option_group_release_bottom_resources.cpp` | `MenuOptionGroup_ReleaseBottomResources` (new) | none (git rename) |
| `func_00168618` | 88 B | `game` | `src/checkpoint10/func_00168618.cpp` | `src/game/title/menu_option_group_release_top_resources.cpp` | `MenuOptionGroup_ReleaseTopResources` (new) | none (git rename) |
| `func_0016dbc4` | 140 B | `sdk` | `src/retries/func_0016dbc4.c` | `src/hwr/bridge/drawing_input_begin_session.c` | `DrawingInput_BeginSession` | none (git rename) |
| `func_0018191c` | 120 B | `game` | `src/checkpoint14/image_activation.cpp` | `src/hwr/bridge/drawing_input_init_hwr.cpp` | `DrawingInput_InitHwr` | none (git rename) |
| `func_001eb1cc` | 44 B | `middleware` | `src/wave18/func_001eb1cc.c` | `src/hwr/bridge/drawing_input_set_speed_scale.c` | `DrawingInput_SetSpeedScale` | none (git rename) |
| `func_0017d214` | 1072 B | `middleware` | `src/hwr/func_0017d214.c` | `src/hwr/hwr_score_bucket_stroke_split.c` | `Hwr_ScoreBucketStrokeSplit` (new) | none (git rename) |
| `func_001235f8` | 60 B | `sdk` | `src/sdk/func_001235f8.cpp` | `src/sdk/apt/apt_cancel_library_applet.cpp` | `APT_CancelLibraryApplet` | none (git rename) |
| `func_00115a98` | 60 B | `sdk` | `src/sdk/func_00115a98.cpp` | `src/sdk/apt/apt_prepare_to_close_application.cpp` | `APT_PrepareToCloseApplication` | none (git rename) |
| `func_0012ff20` | 68 B | `sdk` | `src/sdk/func_0012ff20.cpp` | `src/sdk/apt/apt_reply_sleep_query.cpp` | `APT_ReplySleepQuery` | none (git rename) |
| `func_0010d418` | 60 B | `sdk` | `src/sdk/func_0010d418.cpp` | `src/sdk/apt/apt_set_screen_capture_post_permission.cpp` | `APT_SetScreenCapturePostPermission` | none (git rename) |
| `func_0015dd7c` | 76 B | `middleware` | `src/checkpoint12/intake-r22/final_func_0015dd7c/func_0015dd7c.c` | `src/sdk/crt/ascii_compare.c` | `Ascii_Compare` | none (git rename) |
| `func_001852f8` | 64 B | `game` | `src/checkpoint10/func_001852f8.cpp` | `src/sdk/fnd/ctr_fnd_default_free.cpp` | `CTR_FND_DefaultFree` | none (git rename) |
| `func_0018d074` | 400 B | `middleware` | `src/wave12/func_0018d074.c` | `src/sdk/fnd/fnd_date_time_convert_days_to_date.c` | `nn_fnd_DateTime_ConvertDaysToDate` | none (git rename) |
| `func_00122280` | 208 B | `middleware` | `src/retries/func_00122280.cpp` | `src/sdk/font/char_writer_print_glyph.cpp` | `nn_font_CharWriter_PrintGlyph` | none (git rename) |
| `func_00192a7c` | 52 B | `sdk` | `src/checkpoint14/service_handle.cpp` | `src/sdk/fs/fs_get_user_session.cpp` | `CTR_FS_GetUserSession` | none (git rename) |
| `func_00120eb8` | 52 B | `game` | `src/wave15/func_00120eb8.cpp` | `src/sdk/fs/fs_is_sdmc_detected.cpp` | `CTR_FS_IsSdmcDetected` (new) | none (git rename) |
| `func_0012fa6c` | 68 B | `middleware` | `src/sdk/func_0012fa6c.cpp` | `src/sdk/gx/gspgpu_acquire_right.cpp` | `GSPGPU_AcquireRight` | none (git rename) |
| `func_00193620` | 128 B | `game` | `src/wave9/func_00193620.c` | `src/sdk/math/matrix34_get_identity.c` | `Matrix34_GetIdentity` (new) | none (git rename) |
| `func_0013e260` | 88 B | `middleware` | `src/checkpoint15/func_0013e260.cpp` | `src/sdk/misc/ac_connect_async.cpp` | `AC_ConnectAsync` | none (git rename) |
| `func_0010b804` | 180 B | `game` | `src/retries/func_0010b804.cpp` | `src/sdk/misc/ac_finalize.cpp` | `CTR_AC_Finalize` | none (git rename) |
| `func_0010b628` | 280 B | `game` | `src/wave14/func_0010b628.cpp` | `src/sdk/misc/ac_initialize.cpp` | `CTR_AC_Initialize` | none (git rename) |
| `func_00112558` | 84 B | `game` | `src/wave15/func_00112558.cpp` | `src/sdk/misc/am_initialize.cpp` | `CTR_AM_Initialize` | none (git rename) |
| `func_00192afc` | 72 B | `sdk` | `src/checkpoint11/fatal_header.c` | `src/sdk/misc/err_throw_fatal_result.c` | `CTR_ERR_ThrowFatalResult` (new) | none (git rename) |
| `func_0012ef30` | 140 B | `game` | `src/checkpoint10/func_0012ef30.cpp` | `src/sdk/misc/ndm_initialize.cpp` | `CTR_NDM_Initialize` | none (git rename) |
| `func_0010b8b8` | 116 B | `game` | `src/wave15/func_0010b8b8.cpp` | `src/sdk/nim/nim_aoc_initialize.cpp` | `CTR_NIM_AocInitialize` | none (git rename) |
| `func_001016e4` | 48 B | `game` | `src/wave11/func_001016e4.cpp` | `src/sdk/os/nninit_start_up.cpp` | `nninitStartUp` | none (git rename) |
| `func_0010bed4` | 32 B | `game` | `src/checkpoint11/func_0010bed4.c` | `src/sdk/os/os_initialize.c` | `CTR_OS_Initialize` | none (git rename) |
| `func_00195ec4` | 28 B | `game` | `src/wave12/func_00195ec4.c` | `src/sdk/os/os_mutex_initialize.c` | `CTR_OS_MutexInitialize` | none (git rename) |
| `func_00148094` | 64 B | `game` | `src/checkpoint10/func_00148094.cpp` | `src/sdk/snd/dsp_convert_process_address_from_dsp_dram.cpp` | `CTR_DSP_ConvertProcessAddressFromDspDram` (new) | none (git rename) |
| `func_00145eb0` | 44 B | `game` | `src/wave18/func_00145eb0.cpp` | `src/sdk/snd/dsp_get_semaphore_event_handle.cpp` | `CTR_DSP_GetSemaphoreEventHandle` (new) | none (git rename) |
| `func_00136878` | 56 B | `sdk` | `src/sdk/func_00136878.cpp` | `src/sdk/snd/dsp_ipc_00200040_force_headphone_out.cpp` | `DSP_ForceHeadphoneOut` | none (git rename) |
| `func_00146008` | 52 B | `game` | `src/wave18/func_00146008.cpp` | `src/sdk/snd/dsp_recv_data.cpp` | `CTR_DSP_RecvData` (new) | none (git rename) |
| `func_00145e08` | 52 B | `game` | `src/wave18/func_00145e08.cpp` | `src/sdk/snd/dsp_recv_data_is_ready.cpp` | `CTR_DSP_RecvDataIsReady` (new) | none (git rename) |
| `func_00148014` | 44 B | `game` | `src/wave18/func_00148014.cpp` | `src/sdk/snd/dsp_set_semaphore.cpp` | `CTR_DSP_SetSemaphore` (new) | none (git rename) |
| `func_00145e84` | 44 B | `game` | `src/wave18/func_00145e84.cpp` | `src/sdk/snd/dsp_set_semaphore_mask.cpp` | `CTR_DSP_SetSemaphoreMask` (new) | none (git rename) |
| `func_00145e3c` | 72 B | `middleware` | `src/checkpoint15/reconcile/SERVICE-RESOURCE/func_00145e3c.cpp` | `src/sdk/snd/dsp_write_process_pipe.cpp` | `CTR_DSP_WriteProcessPipe` (new) | none (git rename) |
| **Total (131)** | **14,948 B** | | | | | |

### Moves considered and not made

- **c040 moves undone (`16`):** the only name of each was dropped here (see [Names dropped](#names-dropped-19)), so the unit stays at
  its accepted path: `src/checkpoint10/func_0012f84c.cpp`, `src/checkpoint10/func_001d2fe8.c`, `src/checkpoint12/intake-r22/final_func_001543b8/func_001543b8.cpp`, `src/checkpoint15/func_001d2204.cpp`, `src/retries/func_001d5c10.c`, `src/retries/func_001d995c.cpp`, `src/retries/func_001f281c.cpp`, `src/wave12/func_001c4484.cpp`, `src/wave12/func_001cf1cc.c`, `src/wave13/func_001f1890.cpp`, `src/wave16/func_001f4d38.cpp`, `src/wave18/func_001d2be8.c`, `src/wave18/func_001d5c50.cpp`, `src/wave8/func_0017e634.c`, `src/wave8/func_001d99cc.cpp`, `src/wave8/func_001f0000.cpp`.
- **R1 removed-helper callers (`2`):** `src/wave18/func_001819f4.c` (`func_001819f4`) and `src/wave18/func_001eade0.cpp`
  (`func_001eade0`); their helpers live in `src/models/object_registration/`, so they stay put and no R1 row is reopened.
  Their names are still added.
- **Explicit dispatch tables (`6`):** `src/wave8/func_00185ba0.cpp`, `src/wave15/func_00216130.cpp`, `src/wave17/func_00183234.cpp`,
  `src/checkpoint10/func_0018d894.cpp`, `src/checkpoint10/func_0016cb6c.cpp`, `src/wave17/func_001c5b68.cpp` install or call
  through an explicit typed table; they stay put so no explicit-table row is reopened. Their names are still added, except
  `func_00185ba0`, an `nw::snd::internal::Task` vtable slot dropped in r3.
- **A function without a name (`9`):** a unit moves only when every function in it is named. Unnamed here:
  `src/checkpoint10/func_00116c1c.c` (`func_00116c1c`), `src/checkpoint10/func_00193168.cpp` (`func_00193168`), `src/checkpoint11/pair_collection.cpp` (`func_001b6400`), `src/checkpoint15/recon-small/category_variadic.c` (`func_00190d0c`), `src/sdk2/func_001267c0.c` (`func_001267c0`), `src/wave1/func_00102cb0.c` (`func_00102cb0`), `src/wave10/func_00179724.cpp` (`func_00179724`), `src/wave14/func_001e37e0.c` (`func_001e37e0`), `src/wave14/func_001f15e0.cpp` (`func_001f15e0`).
- Not proposed at all: `src/models*` units and companions, `src/nw4c` destinations, units with local struct/union/class
  definitions, users of the interior symbols `data_00242d8c` / `bss_00280af8`, and every unit touched by c039-r2.

## `config/names.json` (`+355`, `5` renamed)

New entries: `{address, kind: "function", evidence}`; the evidence is one line, `[INFERENCE] <behaviour>; <call sites>;
<source path>.` (`256.3` characters on average, at most `439`). Call sites and pool cells come from `config/catalogue.json`
and the image's literal pools, with caller names as of seq 33 except where seq 35 renamed or newly named the caller
(`ExamScene_Prepare` -> `_ZN9ExamScene6onInitEv`) and the `5` renamed accepted names under their new names (`func_XXXXXXXX`
= unnamed at seq 33). The path is the defining source after this checkpoint. Names are descriptive
readability labels, not recovered historical identifiers. Library internals (`nw::snd`, `nw::lyt`, `nw::gfx`, `nw::font`,
nngx, SDK service internals) are not named; they are left for native names.

How r2 checked each name (no drafting model): every c040 name was read against its matched source, the callees it uses
and its catalogued callers. A word stays only when the source supports it: no class or prefix taken from file names, old
aliases or unrelated headers; a getter with a side effect says so (`Take`); byte-identical or same-shaped functions get
parallel names; a name that only transcribes calls is replaced by the purpose the source shows, or dropped. Each receiver
type has one prefix, matching the names it already had; arrays of slots (`T **`) and globals take the prefix of the
owner whose descriptor table or global they use. Constructor/destructor-shaped functions use `_Ctor` / `_Dtor` like the
accepted `DrawingInput_Ctor` and `*_Dtor` names. Totals over the `374` c040 names:

| Verdict | Names |
| --- | ---: |
| spelling retained (see evidence corrections below) | 201 |
| renamed | 154 |
| dropped | 19 |
| **total** | **374** |

### Receiver types and prefixes

First-parameter type of each new name and the prefixes used on it. `Accepted` counts names that already existed on the
type (after the `5` renames). Where the accepted names were already mixed before c040 (an area prefix for scene
controllers such as `QuestionHandwriting_MainController`, archive operations such as `ArchiveJiten_`), new names follow
the type prefix and the accepted ones are left as they are.

| Receiver type | New names (prefix: count) | Accepted names on the type |
| --- | --- | --- |
| `W6ListController*` | W6ListController: 28 | W6ListController: 2 |
| `CharacterPanel*` | CharacterPanel: 16 | CharacterPanel: 1 |
| `BoundDisplayObject*` | Display: 11 | Display: 6, DisplayQueue: 4 |
| `MessageLayout*` | MessageLayout: 10 | ArchiveFontImg: 2, Archive: 2, MessageLayout: 2 |
| `ItemPageSet*` | ItemPageSet: 7 | QuestionSession: 1 |
| `RadarWidget*` | RadarWidget: 7 | — |
| `QuestionHandwritingScene*` | QuestionHandwritingScene: 7 | QuestionHandwriting: 3 |
| `AnimationState*` | AnimationState: 7 | — |
| `AssetSlot**` | UserSelectScene: 5, UserSetupScene: 2 | — |
| `ItemPage*` | ItemPage: 6 | — |
| `RecordScene*` | RecordScene: 6 | — |
| `W11jVisualOwner*` | W11jVisualOwner: 6 | — |
| `TrainingScene*` | TrainingScene: 6 | — |
| `QuestionChoiceScene*` | QuestionChoiceScene: 5 | QuestionChoice: 1 |
| `MenuOptionGroup*` | MenuOptionGroup: 5 | — |
| `IdiomDictionaryScene*` | IdiomDictionaryScene: 5 | IdiomDictionary: 1 |
| `ProgressPanel*` | ProgressPanel: 5 | — |
| `MyKankenScene*` | MyKankenScene: 5 | — |
| `MenuItem*` | MenuItem: 5 | MenuItem: 1 |
| `PromptManager*` | PromptManager: 5 | — |
| `FileSessionObject*` | FileSession: 5 | — |
| `W11ControlScreen*` | DictionaryControl: 4 | — |
| `W11jItemController*` | W11jItemController: 4 | — |
| `ChoiceCollection*` | ChoiceCollection: 4 | — |
| `ShaderConfiguration*` | ShaderConfiguration: 3 | — |
| `DisplayPaneLink*` | Display: 3 | — |
| `AbilityDetourScene*` | AbilityDetourScene: 3 | — |
| `W8DisplaySet*` | DisplaySet: 3 | DisplaySet: 3 |
| `W19SelectionPanel*` | W19SelectionPanel: 3 | — |
| `W6DisplayCollection*` | W6DisplayCollection: 3 | — |
| `NameEditScene*` | NameEditScene: 3 | — |
| `DisplayData*` | Display: 2 | — |
| `ExamScene*` | ExamScene: 2 | — |
| `WidgetSlot**` | WidgetSlot: 2 | — |
| `DisplayHandle**` | MenuOptionGroup: 2 | — |
| `KanjiDictionaryScene*` | KanjiDictionaryScene: 2 | — |
| `MainMenuScene*` | MainMenuScene: 2 | — |
| `SelectionSet2*` | SelectionSet2: 2 | — |
| `ArrayOwner*` | ArrayOwner: 2 | — |
| `ParameterRecord*` | ParameterRecord: 2 | — |
| `TopBgPanel*` | TopBgPanel: 2 | TopBgPanel: 1 |
| `SelectionOwner*` | Exam: 2 | — |
| `PackedRecordSet*` | ArchiveJiten: 1, PackedRecordSet: 1 | ArchiveJiten: 3, PackedRecordSet: 3 |
| `ViewportState*` | Viewport: 1 | — |
| `RendererState*` | RendererState: 1 | — |
| `ShaderResource*` | ShaderResource: 1 | — |
| `OwnerIdentifierRegistry*` | OwnerIdentifierRegistry: 1 | — |
| `AttributeCursor*` | AttributeCursor: 1 | — |
| `unsigned int*` | CTR: 1 | AM: 2, AC: 1, : 1 |
| `ServiceWorkers*` | ServiceWorkers: 1 | — |
| `DeferredQueue*` | DeferredQueue: 1 | — |
| `TextFormatContainer*` | TextFormatContainer: 1 | — |
| `AnimationDisplayObject*` | Display: 1 | — |
| `DisplayObject*` | Display: 1 | Display: 9 |
| `QuestionTable*` | QuestionTable: 1 | — |
| `ScreenActionOwner*` | UserSetupScene: 1 | — |
| `RenderResourceGroup*` | RenderResourceGroup: 1 | — |
| `ScalarCollection*` | ScalarCollection: 1 | — |
| `MotionState*` | MotionState: 1 | MotionState: 4 |
| `Screen*` | Screen: 1 | — |
| `W18DisplayCollection*` | W18DisplayCollection: 1 | — |
| `W11HandleA*` | W11HandleA: 1 | — |
| `ParameterValue*` | ParameterValue: 1 | — |
| `RecordSet*` | ArchiveSiken: 1 | QuestionRecord: 9, ArchiveSiken: 5 |
| `W11HandleB*` | W11HandleB: 1 | — |
| `L041PromptTable*` | TextChoices: 1 | — |
| `HwrCharBucket*` | Hwr: 1 | — |
| `AllocatorBase*` | AllocatorBase: 1 | — |
| `DisplayObjectList*` | DisplayObjectList: 1 | — |
| `VramAllocator*` | VramAllocator: 1 | — |
| `W15iRenderer*` | Renderer: 1 | — |
| `PositionedOutputStream*` | SaveFsWorker: 1 | — |
| `PackageView*` | PackageView: 1 | — |
| `SizedBufferHandle*` | SizedBufferHandle: 1 | — |
| `FileHandle*` | FileHandle: 1 | — |
| `ReadResultState*` | ReadResultState: 1 | — |
| `RenderResourceConfiguration*` | RenderResourceGroup: 1 | — |
| `HeapArena*` | HeapArena: 1 | — |
| `IdentifierRegistry*` | IdentifierRegistry: 1 | — |
| `AbilityIntroScene*` | AbilityIntroScene: 1 | — |
| `Widget1ace94*` | Widget: 1 | — |
| `W6HandlePanel10*` | W6HandlePanel10: 1 | — |
| `ChoiceGridState*` | ChoiceGrid: 1 | — |
| `PairCollection*` | TransitionController: 1 | TransitionController: 2 |
| `JoinedHandleOwner14*` | JoinedHandleOwner14: 1 | — |
| `JoinedHandleOwner18*` | JoinedHandleOwner18: 1 | — |
| `UserSetupScene*` | UserSetupScene: 1 | — |
| `ExamResultIconSlots*` | ExamResultIconSlots: 1 | — |
| `W18WideDisplayCollection*` | W18WideDisplayCollection: 1 | — |
| `L044TrainingFrame*` | RecordScene: 1 | — |
| `W17SmallCollection*` | W17SmallCollection: 1 | — |
| `W17Panel1dc4*` | ExamScene: 1 | — |
| `DisplayRegistration**` | ExamScene: 1 | — |
| `W17WideCollection*` | W17WideCollection: 1 | — |
| `TimedDisplayController*` | TimedDisplayController: 1 | — |
| `AudioChannelState*` | AudioChannelState: 1 | — |
| `LayoutDrawState*` | Layout: 1 | — |
| `LayoutParameterBase*` | Layout: 1 | — |
| `W11TextResource*` | TextResource: 1 | ArchiveJiten: 3 |
| `ResourceEvent*` | ResourceEvent: 1 | ResourceEvent: 1 |
| `W6ListItem*` | W6ListItem: 1 | — |
| `ScreenResourceManager*` | Scene: 1 | Scene: 1 |
| `SignalCallback*` | SignalCallback: 1 | — |
| `RuntimeFinalizer*` | RuntimeFinalizer: 1 | — |

### Accepted names renamed (`5`)

| Function | Old | New | Why |
| --- | --- | --- | --- |
| `func_0016f930` | `TouchGroup_EnableReset` | `W6ListController_EnablePreserveSelected` | receiver is `W6ListController`; sets `preserve_selected` on a list |
| `func_00178fd4` | `TouchGroup_IsActive` | `W6ListController_IsListMoving` | receiver is `W6ListController`; tests whether a list's motion is still running |
| `func_0016e7e0` | `WidgetController_SetSlotActive` | `CharacterPanel_SetSlotActive` | receiver is `CharacterPanel` |
| `func_0015eba4` | `WidgetController_Destroy` | `TopBgPanel_Dtor` | receiver is `TopBgPanel`; destructor shape (returns the object) |
| `func_001791e0` | `TextTable_GetEntry` | `MenuItem_GetTable0Entry` | receiver is `MenuItem`; parallel to `MenuItem_GetTable1Entry` / `_GetTable2Entry` |

### Names renamed from c040 (`154`)

| Function | c040 name | r2 name | Why |
| --- | --- | --- | --- |
| `func_00104cd8` | `GlobalAllocation_FreeBufferAndReset` | `TaggedBufferState_FreeRecordsOnExit` | a-F06 / b-F03: GlobalAllocation_ vs Engine_FreeRenderEntryPool |
| `func_00105084` | `LoopResources_FreeRecordAllocations` | `AllocationRecordTable_FreeRecordsOnExit` | a-F06 / b-F03: LoopResources_ prefix |
| `func_0010608c` | `GraphicsResources_ClearFields` | `GraphicsResources_Init` | mechanics-only name; init style of its nnMain neighbours |
| `func_00108f94` | `GraphicsResources_ClearAndAssignSlots0To2` | `GraphicsResources_CreateResources` | mechanics-only name |
| `func_0010d644` | `Viewport_BuildAndPassTargetSizedRect` | `Viewport_BindTargetWithFullViewport` | mechanics-only name |
| `func_001109fc` | `Engine_ClearSuspendAndSetCallbacks` | `Engine_InstallSuspendModeCallbacks` | twin naming with 0x110a28 |
| `func_00110a28` | `Engine_SetAppControlAndSchedulerCallbacks` | `Engine_InstallMainModeCallbacks` | twin naming with 0x1109fc |
| `func_00110ed8` | `Engine_SetRecordAllocationAndCountFields` | `AllocationRecordTable_AllocateRecords` | one prefix per global; pairs with the free twins |
| `func_00117684` | `ShaderConfiguration_ReleaseResources` | `ShaderConfiguration_Dtor` | a-F06: twin of ShaderConfiguration_Release |
| `func_0012d2e8` | `Engine_FreeRecordAllocations` | `AllocationRecordTable_FreeRecords` | a-F06 / b-F03 |
| `func_001351bc` | `Engine_DestroyResourceEventPool` | `ResourceEventPool_Destroy` | one prefix per global |
| `func_00135a58` | `Engine_FreeGraphicsResourceBuffer` | `GraphicsResources_FreeBuffer` | one prefix per global (GraphicsResources) |
| `func_00135ab8` | `Engine_FreeRenderEntryPool` | `TaggedBufferState_FreeRecords` | a-F03 / b-F03: RenderEntry borrowed from the legacy file name |
| `func_00148304` | `ServiceWorkers_DestroyThreadMembers` | `ServiceWorkers_Dtor` | destructor style |
| `func_0014d000` | `Display_ForwardTexCoordsForFirstBindingPane` | `Display_SetTexCoords` | mechanics-only name |
| `func_0015e5f0` | `Display_ForwardBindingLink` | `Display_GetBindingFontSize` | a-F09: mechanics-only name |
| `func_0015e624` | `DisplayData_CallWithPartSurface` | `Display_SetPartFontSize` | a-F09 + one prefix (DisplayData_ vs Display_) |
| `func_001672dc` | `QuestionRecord_IsEnabled` | `QuestionTable_IsRecordEnabled` | one prefix per receiver type (QuestionTable) |
| `func_00167590` | `CategoryConfig_FindMemberSelection` | `QuestionBank_FindCategoryMemberSelection` | b-F04 |
| `func_00167f7c` | `MenuOptionGroup_SetActiveOption` | `MenuOptionGroup_SelectBottomOption` | a-F06: twin of 0x168118 named apart |
| `func_00168118` | `MenuOptionGroup_ApplyActiveIndex` | `MenuOptionGroup_SelectTopOption` | a-F06: twin of 0x167f7c named apart |
| `func_001685c0` | `DisplayHandle_ReleaseObjectsAndDescriptorTable` | `MenuOptionGroup_ReleaseBottomResources` | a-F05 / b-F05: engine/graphics placement and DisplayHandle_ prefix unsupported |
| `func_00168618` | `DisplayHandle_ReleaseSixObjects` | `MenuOptionGroup_ReleaseTopResources` | a-F05 / b-F05 |
| `func_00168f10` | `QuestionHandwriting_SetSlots19To26Active` | `CharacterPanel_SetSlots19To26Active` | b-F04: QuestionHandwriting_ prefix on CharacterPanel |
| `func_00168f40` | `CharacterPanel_SubmitTextAndMaskedLines` | `CharacterPanel_SetTextAndMaskedLines` | verb Submit unsupported; func_0016e47c sets slot text |
| `func_0016c55c` | `AbilityDetourScene_DispatchModeCalls` | `AbilityDetourScene_RefreshModeDisplay` | a-F09 / b-F04: mechanics-only name |
| `func_0016cb00` | `IdiomDictionaryScene_ProcessItemIndex` | `IdiomDictionaryScene_ShowCurrentItem` | a-F09 / b-F04: mechanics-only name |
| `func_0016cb6c` | `RenderResourceGroup_SetVtableAndFinalize` | `RenderResourceGroup_Dtor` | mechanics-only name; _Dtor style |
| `func_0016cf80` | `WidgetController_StartListMotion` | `W6ListController_StartListMotionY` | a-F04, b-F01: WidgetController_ prefix on a type that does not embed WidgetController; axis was missing (collided with 0x1e96d4) |
| `func_0016dd10` | `DictionaryControls_ApplyEnabledState` | `DictionaryControl_SetEnabled` | a-F04: DictionaryControls_ vs DictionaryControl_ on W11ControlScreen |
| `func_0016de28` | `Animation_SetEnabled` | `AnimationState_SetEnabled` | b-F04 |
| `func_0016de90` | `Display_DeactivateCollectionEntry` | `ScalarCollection_DeactivateEntry` | a-F07: types 3/6 were reversed; one prefix for ScalarCollection |
| `func_0016e03c` | `CharacterPanel_GetSlotText0` | `CharacterPanel_GetCharacter` | mechanics-only name |
| `func_0016e61c` | `CharacterPanel_SetSelected` | `CharacterPanel_SelectAndSetCharacter` | a-F09: name omitted that it writes the slot's character |
| `func_0016e798` | `CharacterPanel_ForwardValueThenSetSlot10Active` | `CharacterPanel_SetIndicator` | mechanics-only name |
| `func_0016f288` | `Animation_UpdateSlotPositionsAndDragTouch` | `AnimationState_SetBarPosition` | b-F04 + mechanics-only name |
| `func_0016f9a8` | `VisualOwner_SetNodeScale` | `W11jVisualOwner_SetNodeScale` | a-F04: VisualOwner_ prefix |
| `func_0016ff08` | `WidgetController_SetSlotPosition` | `DictionaryControl_SetSlotPosition` | a-F04 + a-F07: types 5/6 were reversed |
| `func_00170014` | `Display_ForwardFirstBindingLinkAndRGBA` | `Display_SetTextTopColor` | a-F09: mechanics-only name |
| `func_001701b4` | `WidgetController_SetSlotEnabled` | `ProgressPanel_SetSlotEnabled` | a-F04 + a-F07: mapping was wrong; WidgetController_ prefix |
| `func_001702fc` | `ProgressPanel_SetSlotObjectIfNull` | `ProgressPanel_CreateSlotObject` | mechanics-only name |
| `func_00170a20` | `Display_CreateTexturedQuad` | `ResourceEvent_CreateTexturedQuad` | parallel to ResourceEvent_ConfigureTexturedQuad |
| `func_00170dc0` | `MessageLayout_SetSlotEnabled` | `MessageLayout_SetEntryEnabled` | entries[] are entries (MessageLayout_SetEntry2* siblings) |
| `func_00170e58` | `Display_SetScreenSlotEnabled` | `Screen_SetSlotEnabled` | one prefix per receiver type (Screen) |
| `func_00170f6c` | `DisplayCollection_ReleaseObjects` | `W18DisplayCollection_ReleaseResources` | a-F05: engine/layout placement unsupported; teardown family style |
| `func_00171208` | `MyKankenScene_ClearModePhaseAndSetDeferredOnExitCallback` | `MyKankenScene_StartFadeOut` | b-F04: twin naming; mechanics-only name |
| `func_00171994` | `TrainingScene_ClearModePhaseAndSetDeferredOnExit` | `TrainingScene_StartFadeOut` | b-F04: twin naming |
| `func_00171a98` | `TrainingScene_CheckXBoundsForControls16And17` | `TrainingScene_UpdateScrollControls` | b-F04: twin naming |
| `func_00171c44` | `ListController_GetGroupCount` | `W6ListController_GetItemCount` | a-F04, b-F01; the count is the item count |
| `func_00171d40` | `ListController_ApplyItemTableAndSaveValue` | `W6ListController_ApplyItemFrame` | a-F04, b-F01: ListController_ prefix; mechanics-only name |
| `func_00171d88` | `Animation_GetListItemSavedFrame` | `W6ListController_GetItemSavedFrame` | a-F03/a-F04, b-F01: Animation_ prefix borrowed from legacy file names |
| `func_00171db8` | `Animation_SetChildPosition` | `W6ListController_SetItemPosition` | a-F03/a-F04/a-F07, b-F01: evidence had types 5/6 reversed |
| `func_001721d8` | `W11HandleA_SetIdToMinusOne` | `W11HandleA_Ctor` | a-F06: twins named in parallel |
| `func_001725e8` | `ParameterValue_Init` | `ParameterValue_Ctor` | b-F04: -1 initializers named in one style |
| `func_00172f28` | `RecordSet_IsStateOne` | `ArchiveSiken_IsEntryPending` | existing names on RecordSet use ArchiveSiken_ for load state; 'StateOne' mechanics |
| `func_00173630` | `TransformEntry_Reset` | `W6ListController_ResetTransformEntry` | a-F04, b-F01: one prefix for the receiver type |
| `func_00173fb4` | `Display_DeactivateAllVisualGroups` | `W11jVisualOwner_DeactivateAllNodes` | b-F04: Display_ prefix on W11jVisualOwner |
| `func_00174160` | `ListController_GetItemValue` | `W6ListController_GetItemValue` | a-F04, b-F01 |
| `func_00174324` | `Animation_TestGroupFlagBit0` | `W6ListController_IsListVisible` | a-F03/a-F04, b-F01; bit 0 is the visible bit set by func_00179600 (set_group_visible) |
| `func_0017457c` | `WidgetController_UpdateListMotions` | `W6ListController_UpdateListMotions` | a-F04, b-F01: WidgetController_ prefix |
| `func_001748ac` | `W11HandleB_ResetId` | `W11HandleB_Ctor` | a-F06: twins named in parallel |
| `func_001748b8` | `ArrayOwner_ProcessAndClearElementsPointer` | `ArrayOwner_Dtor` | a-F09: an array delete |
| `func_00174cb0` | `ArrayOwner_Init` | `ArrayOwner_Ctor` | ctor/dtor pair with 0x1748b8 |
| `func_00175108` | `ParameterRecord_SetKindToMinusOne` | `ParameterRecord_Ctor` | b-F04: -1 initializers in one style |
| `func_00175114` | `Layout_InitParameterRecord` | `ParameterRecord_Init` | a-F04: Layout_ prefix on ParameterRecord |
| `func_001770b4` | `Animation_GetListGroupMode` | `W6ListController_GetListMode` | a-F03/a-F04, b-F01 |
| `func_001770cc` | `Animation_SetListGroupEnabled` | `W6ListController_SetListInteractive` | a-F03/a-F04, b-F01; flag 0x2 is the interactive bit of func_00179600 |
| `func_00177520` | `MessageLayout_BlankTextPairs` | `MessageLayout_Clear` | name omitted the entry-1 hide |
| `func_00177564` | `W11jItemController_RecordHasNonzeroObjectAndState4` | `W11jItemController_IsRecordInState4` | mechanics-only name tidied; state 4 has no recovered meaning |
| `func_00177a84` | `ItemController_SetComponentFlag` | `W11jItemController_SetRecordComponentFlag` | a-F04: ItemController_ prefix |
| `func_00178f84` | `ListController_GetSelectedValue` | `W6ListController_TakeSelected` | a-F02/b-F02: the getter consumes the selection |
| `func_00178fb0` | `Animation_GetListGroupPosition` | `W6ListController_GetListPosition` | a-F03/a-F04, b-F01 |
| `func_00179008` | `Animation_GetGroupBaseValue` | `W6ListController_GetListBase` | a-F03/a-F04, b-F01 |
| `func_00179030` | `Animation_GetListItemPosition` | `W6ListController_GetItemPosition` | a-F03/a-F04, b-F01 |
| `func_00179090` | `QuestionItem_GetFirstTable3Text` | `MenuItem_GetTable3FirstEntry` | a-F04: QuestionItem_ prefix on MenuItem |
| `func_00179148` | `UserSave_GetFlagBit0` | `UserSave_IsFlag01Set` | b-F04: parallel to UserSave_SetFlag01 / IsFlag20Set |
| `func_0017a034` | `VisualOwner_DispatchNumberByFormat` | `W11jVisualOwner_SetNumber` | a-F04: VisualOwner_ prefix; mechanics-only name |
| `func_0017a210` | `Animation_GetBoundState` | `AnimationState_GetBoundState` | b-F04: Animation_ vs AnimationState_ |
| `func_0017a71c` | `Display_SetSlotEnabled` | `TopBgPanel_SetSlotEnabled` | one prefix per receiver type (TopBgPanel) |
| `func_0017a9b4` | `Display_SetSlotsActiveWithNames` | `TopBgPanel_SetAllSlotsEnabled` | one prefix per receiver type |
| `func_001810e4` | `Display_SetBindingTextureModeTo2` | `Display_SetBindingTextureMode2AndUnbind` | a-F06: parallel to Display_SetBindingTextureMode3; names the unbind |
| `func_001815a8` | `Display_SetScreenIndexAndInsertIfUnqueued` | `Display_AttachToLayer` | mechanics-only name |
| `func_00182744` | `Engine_CopyBytesIfNonZero` | `Mem_CopyBytesIfNonZero` | generic helper, parallel to Mem_ZeroBytes |
| `func_00183234` | `AllocatorBase_Destruct` | `AllocatorBase_Dtor` | destructor style (Destruct) |
| `func_0018d894` | `Renderer_CallEnd` | `Renderer_End` | mechanics-only name (CallEnd) |
| `func_00190b1c` | `QuestionBank_SetCategoryItemRect` | `QuestionBank_SetCategoryItemValues` | c040 name 'Rect' contradicted by the readers |
| `func_00194d58` | `FileHandle_CallThenClearFieldsIfNonzero` | `FileHandle_Release` | mechanics-only name |
| `func_0019dd28` | `HeapArena_CallHeapHelperAndClearSignatureIfNonzero` | `HeapArena_Finalize` | a-F09: mechanics-only name |
| `func_001a7494` | `MyKankenScene_SelectDisplayForSelection` | `MyKankenScene_SelectDisplayForKind` | b-F04: parallel to TrainingScene_SelectDisplayForKind |
| `func_001a78a4` | `MyKankenScene_UpdateControls15And16ByXBounds` | `MyKankenScene_UpdateScrollControls` | b-F04: twin naming |
| `func_001aced0` | `SelectionSet2_ClearCells` | `SelectionSet2_Dtor` | component destructor style |
| `func_001ad288` | `W6HandlePanel10_ReleaseSlots` | `W6HandlePanel10_Dtor` | component destructor style |
| `func_001adabc` | `TitleScreenScene_DeactivatePanel` | `W19SelectionPanel_Deactivate` | one prefix per receiver type (W19SelectionPanel) |
| `func_001af154` | `ProgressPanel_UpdateSlot3DisplayWithPercentage` | `ProgressPanel_SetPercentage` | mechanics-only name |
| `func_001af258` | `Display_SetFourSlotsActive` | `ProgressPanel_SetAllSlotsEnabled` | one prefix per receiver type |
| `func_001b3c0c` | `DevStub19Scene_StepSliderClamped` | `AnimationState_AddToCurrent` | one prefix per receiver type (was DevStub19Scene_) |
| `func_001b3f04` | `AnimationState_UpdateNextTouchAndStep` | `AnimationState_UpdateNextTouch` | twin naming with 0x1b405c |
| `func_001b405c` | `AnimationState_UpdateFromPrevTouch` | `AnimationState_UpdatePrevTouch` | twin naming with 0x1b3f04 |
| `func_001b41b8` | `Scene_ReleaseAnimationComponent` | `AnimationState_ReleaseResources` | component-release family style; Scene_ prefix on AnimationState |
| `func_001b5a28` | `DictionaryWidget_SetSlot7Active` | `CharacterPanel_SetSlot7Active` | b-F04: DictionaryWidget_ prefix on CharacterPanel |
| `func_001b5c88` | `QuestionHandwriting_IsPanelAnimationPlaying` | `CharacterPanel_IsModeSlotAnimationPlaying` | b-F04: QuestionHandwriting_ prefix on CharacterPanel |
| `func_001b5ddc` | `QuestionChoice_DeactivateSlots8And9` | `CharacterPanel_DeactivateModeSlots` | b-F04: QuestionChoice_ prefix on CharacterPanel |
| `func_001b64b0` | `Scene_ReleasePairCollection` | `TransitionController_ReleaseResources` | PairCollection's existing names use TransitionController_; component-release family style |
| `func_001b6c90` | `MenuOptionGroup_InitDisplays` | `MenuOptionGroup_CreateTopDisplays` | twin of 0x1b7e9c; b-F05 move |
| `func_001b6d2c` | `Title_RequestArchiveDescriptorTable` | `MenuOptionGroup_RequestTopDescriptorTable` | b-F04: Title_ prefix on MenuOptionGroup |
| `func_001b7308` | `JoinedHandleOwner14_CloseCompletionHandle` | `JoinedHandleOwner14_Dtor` | destructor style; twin of JoinedHandleOwner18_Dtor |
| `func_001b7598` | `ChoiceCollection_CallWithZeroAtFourIndexOffsets` | `ChoiceCollection_DeactivateAllChoices` | b-F04 mechanics-only name; the four ids per choice are the ones ChoiceCollection_SetSelected also resets |
| `func_001b7cf8` | `ChoiceCollection_ClearEntries` | `ChoiceCollection_Dtor` | component destructor style (siblings _ZN14PairCollectionD1Ev, _ZN16ScalarCollectionD1Ev) |
| `func_001b7e9c` | `Display_AssignMissingHandleObjects` | `MenuOptionGroup_CreateBottomDisplays` | b-F04: Display_ prefix on MenuOptionGroup; twin naming |
| `func_001bba58` | `JoinedHandleOwner18_CloseCompletionHandle` | `JoinedHandleOwner18_Dtor` | destructor style; twin of JoinedHandleOwner14_Dtor |
| `func_001bbdd4` | `IdiomDictionaryScene_UpdateOptionsState` | `IdiomDictionaryScene_UpdateOptionsMenu` | parallel to KanjiDictionaryScene_UpdateOptionsMenu (same options-menu state machine) |
| `func_001bdb70` | `AbilityDetourScene_StepModes3To5` | `AbilityDetourScene_UpdateTransition` | mechanics-only name; parallel to NameEditScene_UpdateTransition |
| `func_001c0f5c` | `ExamScene_ReleaseWidgetSlots` | `ExamResultIconSlots_ReleaseResources` | a-F05 teardown family; c041 retyped the receiver as ExamResultIconSlots, so the name takes that type's prefix |
| `func_001c13f4` | `W18WideDisplayCollection_ReleaseHandleObjects` | `W18WideDisplayCollection_ReleaseResources` | a-F05 teardown family style |
| `func_001c1600` | `PromptManager_ReleaseHandle0ObjectsAndDescriptorTable` | `PromptManager_ReleaseResources` | a-F05 / b-F05 |
| `func_001c16e8` | `CreditsScene_RequestDescriptorTable` | `PromptManager_RequestDescriptorTable` | one prefix per receiver type |
| `func_001c1794` | `PromptManager_MaybeApplyNameTableThenSetDelay` | `PromptManager_ResetPrompt` | mechanics-only name |
| `func_001c1924` | `PromptManager_IsHandle0Object0AnimationNotReportedPlaying` | `PromptManager_IsAnimationFinished` | mechanics-only name |
| `func_001c1abc` | `W17SmallCollection_ClearHandleObjects` | `W17SmallCollection_ReleaseResources` | a-F05 teardown family style |
| `func_001c1dc4` | `ExamScene_RequestDescriptorTable` | `ExamScene_RequestNewIconDescriptorTable` | request/release family style |
| `func_001c1e6c` | `Display_UpdateSlotAndMaybeApplyNameTable` | `ExamScene_SetNewIconActive` | mechanics-only name; owner by its descriptor table |
| `func_001c29ac` | `W6DisplayCollection_ReleaseAndClearGroup0Objects` | `W6DisplayCollection_ReleaseResources` | a-F05 teardown family style |
| `func_001c2a34` | `MainMenuScene_PopulateDisplayObjectSlots` | `W6DisplayCollection_CreateCalendarObjects` | one prefix per receiver type (W6DisplayCollection) |
| `func_001c2b9c` | `Display_SetCollectionActive` | `W6DisplayCollection_SetActive` | one prefix per receiver type |
| `func_001c2d74` | `MainMenuScene_ReleaseResourceHandles` | `W17WideCollection_ReleaseResources` | a-F05: MainMenuScene_ prefix on W17WideCollection |
| `func_001c3010` | `TimedDisplayController_ClearSlots` | `TimedDisplayController_Dtor` | component destructor style |
| `func_001c31c0` | `UserSelectScene_ReleaseSlotAssetsAndDescriptorTable` | `UserSelectScene_ReleaseTopResources` | b-F04: twin naming |
| `func_001c32c8` | `UserSelectScene_RequestDescriptorTable` | `UserSelectScene_RequestTopDescriptorTable` | twin naming (top table bss_00290fc4) |
| `func_001c32f4` | `UserSelectScene_ShowSlotAtPosition` | `UserSelectScene_ShowTopSlotAtPosition` | twin naming (top table bss_00290fc4) |
| `func_001c3618` | `UserSelectScene_ReleaseSlotAssets` | `UserSelectScene_ReleaseBottomResources` | b-F04: twin naming |
| `func_001c3670` | `UserSelectScene_CreateSlotAssets` | `UserSelectScene_CreateBottomSlotAssets` | twin naming (bottom table bss_00290f8c) |
| `func_001c3854` | `UserSetupScene_ReleaseSlotAssets` | `UserSetupScene_ReleaseTopResources` | b-F04: twin naming |
| `func_001c42e8` | `UserSetupScene_ReleaseAssets` | `UserSetupScene_ReleaseBottomResources` | b-F04: twin naming |
| `func_001c599c` | `AudioChannelState_MarkDirtyIfSlotPendingAndStateNot3` | `AudioChannelState_MarkPendingSlotDirty` | mechanics-only name |
| `func_001dcebc` | `PackedRecordSet_IsStateOne` | `ArchiveJiten_IsSecondaryPending` | existing names on PackedRecordSet use ArchiveJiten_ for load state; twin of ArchiveSiken_IsEntryPending |
| `func_001dd3a4` | `CategoryConfig_FindItemIndexByKind` | `QuestionBank_FindCategoryItemIndex` | b-F04: CategoryConfig_ prefix on the QuestionBank table |
| `func_001dd44c` | `QuestionCategoryConfig_GetModeValue` | `QuestionBank_GetCategoryItemLimit` | b-F04: QuestionCategoryConfig_ prefix; 'ModeValue' vague |
| `func_001dd4f8` | `ItemPageSet_ForwardGroupIndexVariant` | `ItemPageSet_GetPatternItemTotal` | b-F04: mechanics-only name |
| `func_001e5904` | `RadarChart_GetVertexPosition` | `RadarWidget_GetVertexPosition` | b-F04: RadarChart_ prefix on RadarWidget |
| `func_001e59d4` | `RadarWidget_CallAndClearChartBufferSlots` | `RadarWidget_ReleaseChartBuffers` | b-F04 mechanics-only name; releases the two buffers RadarWidget_InitChartBuffers creates |
| `func_001e5b30` | `Display_ConfigureTexturedQuad` | `ResourceEvent_ConfigureTexturedQuad` | one prefix per receiver type (ResourceEvent_Release); parallel to ResourceEvent_CreateTexturedQuad |
| `func_001e5ce0` | `ItemPageSet_SumPerPageResults` | `ItemPageSet_CountSetFlags` | 'Results' unsupported; parallel to ItemPage_CountSetFlags |
| `func_001e8810` | `ListController_ReleaseGroupItems` | `W6ListController_ReleaseList` | a-F04, b-F01: ListController_ prefix |
| `func_001e89e8` | `ListController_ApplyItemNameTable` | `W6ListController_ApplyItemNameTable` | a-F04, b-F01 |
| `func_001e958c` | `ListController_ReleaseAllGroupItems` | `W6ListController_ReleaseAllLists` | a-F04, b-F01 |
| `func_001e96d4` | `W6ListController_StartListMotion` | `W6ListController_StartListMotionX` | a-F04, b-F01: axis was missing |
| `func_001e9754` | `W6ListController_PlayListMotion` | `W6ListController_StartListMotionYRange` | a-F04, b-F01: parallel to StartListMotionY; sets the vertical flag 0x20 |
| `func_001e981c` | `W6ListController_SetListItemValue` | `W6ListController_SetItemValue` | a-F04, b-F01 (prefix kept); side effect on selected stated |
| `func_001e9af8` | `ListItem_UpdatePointerInput` | `W6ListItem_UpdatePointerInput` | prefix matches the W6ListItem type and the W6ListController family |
| `func_001e9e7c` | `W6ListController_CallHelperForIndices0To19` | `W6ListController_UpdateAllLists` | b-F04: mechanics-only name |
| `func_001e9f70` | `ListController_ClearAllSlots` | `W6ListController_Dtor` | a-F04, b-F01 + destructor family style (_Dtor) |
| `func_001eaf84` | `DisplaySet_SetY` | `DisplaySet_SetPositionY` | a-F06: parallel to DisplaySet_SetPositionX |
| `func_001ebca0` | `Display_FlushPendingUpdate` | `Scene_FlushPendingDisplayUpdate` | one prefix per receiver type (ScreenResourceManager has Scene_ReleaseComponents); the owner argument is unused |
| `func_00213798` | `MenuCalendar_InitPaneDescriptors` | `MenuCalendar_InitNameTables` | parallel to the other NameTable initializers (QuestionScrollbar_InitNameTables) |

### Names dropped (`19`)

| Function | c040 name | Why |
| --- | --- | --- |
| `func_0012f84c` | `GraphicsContext_WaitForCompletion` | SDK graphics internal: its only caller is src/sdk/gx/gsp_wait_interrupt_relay.c; held for the native-name pass, move undone |
| `func_001409c0` | `DisplayBindingTarget_GetFrameCount` | NW4C layout-library internal: returns the frame size of the animation resource at +0x0C of an object whose +0x10 is the current frame, the nw::lyt::AnimTransform layout used by game code through DisplayBinding targets. Held for native names |
| `func_001543b8` | `InputSession_DispatchBlockCallback` | a-F01: NDSP AUX callback dispatcher; its sdk/snd siblings are held for native names, so the name is dropped and the unit stays in its legacy folder |
| `func_0017e634` | `ObjectManager_UnlinkActiveEntry` | NW4C sound-library internal: the ObjectManager active list is unlinked for the nw4c/snd sound players (func_00150658, SequenceSoundPlayer_InvalidateData); held for the native-name pass like its siblings, move undone |
| `func_00185ba0` | `BaseObject_SetVtable` | NW4C sound-library internal: the first slot of the nw::snd::internal::Task vtable (named by c043-r3) and it stores that vtable, i.e. a base destructor. Held for native names |
| `func_001c4484` | `Handle_SetSlotToMinusOne` | address-named type Handle1c4484 (slot = -1 initializer) gives no recoverable purpose; generic Handle_ prefix; name dropped, move undone |
| `func_001cf1cc` | `Layout_SetColorEntry` | NW4C layout-library internal: a slot of the nw::lyt::Picture vtable (named by c043-r3) between its destructors and nw::lyt::Pane::SetColorElement. Held for native names; move undone |
| `func_001d2204` | `RenderCompleteLifetime_DeletingDtor` | NW4C sound-library internal: a deleting destructor in the nw::snd vtable block after SoundDataManager's, next to SoundArchivePlayer::detail_SetupSound (named by c043-r3). Held for native names; move undone |
| `func_001d2be8` | `ProgressCounters_StepAll` | NW4C sound-library internal: the same slot of the nw::snd::internal::BasicSound, SequenceSound and WaveSound vtables (named by c043-r3). Held for native names; move undone |
| `func_001d2fe8` | `ExtendedTimedState_Tick` | NW4C sound-library internal: a slot in the nw::snd sound vtable block that starts at BasicSound's (named by c043-r3); it calls 0x1d2be8 first. Held for native names; move undone |
| `func_001d4b88` | `Animation_UpdateTrack` | NW4C sound-library internal: the sequence-track tick (five move-value counters, a wait counter, a virtual parse step capped at 10,000 iterations) declared in game/sequence.h, between nw::snd::internal::driver::SequenceTrack members named by c043-r3. Held for native names |
| `func_001d5c10` | `Operation_Stop` | NW4C sound-library internal (Operation in include/game/object_manager.h, sibling of the nw4c/snd operations); held for the native-name pass, move undone |
| `func_001d5c50` | `SceneToggle_SetEnabled` | NW4C sound-library internal: a slot of the nw::snd::internal::driver::WaveSoundPlayer vtable (named by c043-r3) after WaveSoundPlayer::Start; it calls nw::snd::internal::driver::Voice::Pause. Held for native names; move undone |
| `func_001d995c` | `CleanupRegistry_AllocWithCallback` | NW4C sound-library internal: its only caller is nw::snd::SoundHeap::Alloc (named by c043-r3), which passes its frame-heap member; it allocates from that heap and registers a dispose callback. Held for native names; move undone |
| `func_001d99cc` | `HeapStorage_Destroy` | NW4C sound-library internal: tears down the same frame-heap struct (calls nw::ut::FrameHeap::Destroy, named by c043-r3). Held for native names; move undone |
| `func_001f0000` | `Layout_GetAnimationStatusFlags` | NW4C font-library internal: a slot of both nw::font::ResFontBase-derived vtables (named by c043-r3), after IsLinearFilterEnableAtLarge. Held for native names; move undone |
| `func_001f1890` | `OptionalVoiceMode_GetActiveMode` | NW4C sound-library internal: a slot in the nw::snd sound vtable block that starts at BasicSound's (named by c043-r3). Held for native names; move undone |
| `func_001f281c` | `PackedRecordSet_ReadRecord` | NW4C sound-library internal: its only caller is src/nw4c/snd/snd_stream_load_seek_info.c (stream seek-info reader); held for the native-name pass, move undone |
| `func_001f4d38` | `IndexedSlots_ExchangeSlot` | NW4C sound-library internal: a slot of nw::snd::SoundDataManager's secondary vtable (named by c043-r3); it swaps a file-table entry. Held for native names; move undone |

### Evidence changes with spelling retained

- `WidgetSlot_SetPositionXY` (`func_0016c020`): evidence tidied with the type mapping.
- `W6ListController_SetItemEnabled` (`func_00179d48`): a-F07: type mapping was wrong.
- `TextChoices_GetEntryByCategoryAndKind` (`func_00177bcc`): the ignored argument has the seq 35 prompt-table type.
- `CharacterPanel_SelectModeSlot` now cites `CharacterPanel_SetSlotActive`. Caller-label and path updates do not change the behaviour described.

Names by folder of the defining source (after this checkpoint):

| Folder | Names |
| --- | ---: |
| `src/engine/layout/` | 82 |
| `src/game/common/` | 56 |
| `src/game/question/` | 29 |
| `src/engine/system/` | 22 |
| `src/game/record/` | 19 |
| `src/game/user/` | 19 |
| `src/engine/graphics/` | 15 |
| `src/game/scenes/` | 15 |
| `src/game/menu/` | 10 |
| `src/game/exam/` | 9 |
| `src/game/extra/` | 9 |
| `src/game/title/` | 8 |
| `src/checkpoint10/` | 7 |
| `src/engine/scene/` | 7 |
| `src/game/dictionary/` | 7 |
| `src/sdk/snd/` | 7 |
| `src/game/training/` | 6 |
| `src/wave17/` | 6 |
| `src/game/mykanken/` | 3 |
| `src/engine/audio/` | 2 |
| `src/game/ability/` | 2 |
| `src/wave14/` | 2 |
| `src/wave18/` | 2 |
| `src/checkpoint10/collect-r2/` | 1 |
| `src/checkpoint15/recon-small/` | 1 |
| `src/engine/archive/` | 1 |
| `src/hwr/` | 1 |
| `src/large/` | 1 |
| `src/sdk/fs/` | 1 |
| `src/sdk/math/` | 1 |
| `src/sdk/misc/` | 1 |
| `src/wave15/` | 1 |
| `src/wave20/` | 1 |
| `src/wave6/` | 1 |
| **Total** | **355** |

### Known naming limits

- `Display_SetRotation` (`0x181700`) and `Display_SetPosition` (`0x1816c0`) are accepted names; the type-6 position path
  (`DictionaryControl_SetSlotPosition`, `W6ListController_SetItemPosition`, `WidgetSlot_SetPositionXY`) passes the x/y/z
  position to `Display_SetRotation`, and `Scene_FlushPendingDisplayUpdate` passes position to `0x181700` and rotation to
  `0x1816c0`. The two accepted names look swapped; the evidence here states what is passed, and the accepted names are left
  for a later names pass.
- A few names stay mechanical because the source shows no purpose for the field they set:
  `CharacterPanel_UpdateSlot9FlagBit0`, `W11jItemController_UpdateRecordFlagBit0`, `CharacterPanel_UpdateSlot7FlagAndZ`,
  `W11jItemController_IsRecordInState4` (no credited reader gives the bit or state a meaning).
- Two accepted names from earlier checkpoints, `_ZN15EventDispatcher8dispatchEP11RoutedEvent` (`0x1f1800`) and
  `_ZN10EventRoute8dispatchEP11RoutedEvent` (`0x1f4dd8`), sit in the vtable block of `nw::snd::SoundDataManager` named by
  c043-r3, so they are probably NintendoWare members too. They are not changed here.

## Reopened Removed-Helper (R1) Callers

None. No header changes, so `accept.linker_review_summary` reopens no R1 caller; no moved unit is an R1 caller (the two R1
callers that would have been moved were left in place, above).

## Explicit Dispatch / Callback Tables (`docs/rulings/2026-10-25-explicit-dispatch-tables.md`)

No moved function defines, installs or calls through an explicit dispatch table (the six units that do were left in place,
above). No new or revised function exists.

## Documented ARMCC Compiler Extensions (`docs/rulings/2026-10-17-armcc-extensions.md`)

Checked by scanning every moved source (comments and strings stripped) for `__forceinline`, `__inline`, `__declspec`,
`__schedule_barrier`, `__svc`, `__current_pc`, `__return_address`, `__asm`, `__packed`, `__weak`, `__attribute__`,
`NW_FORCE_INLINE` and `__value_in_regs`, and for calls of header functions declared `__forceinline`, `static __inline` or
`__svc` in `include/`. All are carried unchanged from the accepted text; each listed function requires a `QUALIFIED` row.
The other `101` moved units use no extension.

| Function(s) | Source (after move) | Extension use |
| --- | --- | --- |
| `func_001351bc` | `src/engine/layout/resource_event_pool_destroy.c` | direct `__inline` helper(s) `release_event` |
| `func_0016e3e0` | `src/game/common/character_panel_apply_slot_name_table.cpp` | header-inlined `__forceinline` `widget_display` (`include/game/screen.h`) |
| `func_0014b5d8` | `src/engine/audio/deferred_queue_insert_entry.cpp` | direct `__forceinline` helper(s) `enqueueEntry`, `entryLink`, `listEnd`, `setOwner` |
| `func_001b7308` | `src/engine/system/joined_handle_owner14_dtor.cpp` | direct `__inline` helper(s) `joined_completion`; `__svc` declarations `svcCloseHandle` (`0x23`) (`include/ctr/svc.h`) |
| `func_001bba58` | `src/engine/system/joined_handle_owner18_dtor.cpp` | direct `__inline` helper(s) `joined_completion`; `__svc` declarations `svcCloseHandle` (`0x23`) (`include/ctr/svc.h`) |
| `func_00148304` | `src/engine/system/service_workers_dtor.cpp` | direct `__forceinline` destructor definition `ThreadHandle::~ThreadHandle` (class declared in its header); `__svc` declarations `svcCloseHandle` (`0x23`) (`include/ctr/svc.h`) |
| `func_00120eb8` | `src/sdk/fs/fs_is_sdmc_detected.cpp` | direct `__forceinline` helper(s) `check_result`; direct `__current_pc()` |
| `func_001b54ec` | `src/game/common/character_panel_set_slots_active.cpp` | direct `__forceinline` helper(s) `widget_has_flag` |
| `func_001c3010` | `src/game/common/timed_display_controller_dtor.cpp` | direct `__inline` helper(s) `release_slot`, `reset_slot` |
| `func_0020e32c` | `src/engine/system/service_runtime_init_result.cpp` | header-inlined `__forceinline` `new` (`include/game/command_state.h`) |
| `func_0010dd88` | `src/engine/graphics/renderer_state_init.cpp` | header-inlined `__forceinline` `matrix34Identity` (`include/game/matrix.h`) |
| `func_0010d418` | `src/sdk/apt/apt_set_screen_capture_post_permission.cpp` | header-inlined `__forceinline` `ctrGetThreadLocalStorage` (`include/ctr/cp15.h`); `__svc` declarations `svcSendSyncRequest` (`0x32`) (`include/ctr/svc.h`) |
| `func_00115a98` | `src/sdk/apt/apt_prepare_to_close_application.cpp` | header-inlined `__forceinline` `ctrGetThreadLocalStorage` (`include/ctr/cp15.h`); `__svc` declarations `svcSendSyncRequest` (`0x32`) (`include/ctr/svc.h`) |
| `func_001235f8` | `src/sdk/apt/apt_cancel_library_applet.cpp` | header-inlined `__forceinline` `ctrGetThreadLocalStorage` (`include/ctr/cp15.h`); `__svc` declarations `svcSendSyncRequest` (`0x32`) (`include/ctr/svc.h`) |
| `func_0012fa6c` | `src/sdk/gx/gspgpu_acquire_right.cpp` | header-inlined `__forceinline` `ctrGetThreadLocalStorage` (`include/ctr/cp15.h`); `__svc` declarations `svcSendSyncRequest` (`0x32`) (`include/ctr/svc.h`) |
| `func_0012ff20` | `src/sdk/apt/apt_reply_sleep_query.cpp` | header-inlined `__forceinline` `ctrGetThreadLocalStorage` (`include/ctr/cp15.h`); `__svc` declarations `svcSendSyncRequest` (`0x32`) (`include/ctr/svc.h`) |
| `func_00136878` | `src/sdk/snd/dsp_ipc_00200040_force_headphone_out.cpp` | header-inlined `__forceinline` `ctrGetThreadLocalStorage` (`include/ctr/cp15.h`); `__svc` declarations `svcSendSyncRequest` (`0x32`) (`include/ctr/svc.h`) |
| `func_0018269c`, `func_001851f0`, `func_001971a0` | `src/engine/archive/archive_get_entry_data.c` | direct `__declspec(noinline)` on `func_0018269c` and `func_001851f0` (same-unit callees of `func_001971a0`, output-shaping) |
| `func_0010b628` | `src/sdk/misc/ac_initialize.cpp` | direct `__forceinline` helper(s) `has_references` |
| `func_0010b804` | `src/sdk/misc/ac_finalize.cpp` | `__svc` declarations `svcCloseHandle` (`0x23`) (`include/ctr/svc.h`) |
| `func_0010b8b8` | `src/sdk/nim/nim_aoc_initialize.cpp` | direct `__forceinline` helper(s) `check_result`, `configure_client`, `initialize_client`; direct `__current_pc()` |
| `func_0019ebd0` | `src/engine/system/resource_publication_publish.cpp` | `__svc` declarations `svcCloseHandle` (`0x23`) (`include/ctr/svc.h`) |
| `func_00192a7c` | `src/sdk/fs/fs_get_user_session.cpp` | direct `__current_pc()` |
| `func_0013e260` | `src/sdk/misc/ac_connect_async.cpp` | header-inlined `__forceinline` `ctrIpcCommandBuffer` (`include/ctr/ipc.h`), `ctrIpcHeader` (`include/ctr/ipc.h`), `ctrIpcTransportFailure` (`include/ctr/ipc.h`); header `static __inline` `ctrIpcStaticBufferDescriptor` (`include/ctr/ipc.h`); `__svc` declarations `svcSendSyncRequest` (`0x32`) (`include/ctr/svc.h`) |
| `func_0010af8c` | `src/engine/archive/save_fs_worker_thread_main.cpp` | direct `__current_pc()` |

## Linker & Literal Model Uses (`armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`)

- Nine moved functions have ten `inline_nop` / `branchnop` rows: `func_00193620`, `func_0016dae8`, `func_0010dd88`, `func_001b695c` (two), `func_001852f4`, `func_0015e948`, `func_001071cc`, `func_0015e684`, `func_0010bed4`. Every moved unit's rewrite records in `pk-c040-names-rehome-r2-try3` equal its seq 35 receipt records. No moved unit owns a removed helper, U1 removal, section rewrite or literal rebinding.
- Whole candidate: `51` removed-callee records, `22` U1 removals, `22` section rewrites, `1` literal rebinding (`49` records); the same counts and model selections as seq 35.

## Caller-Contract Audit (`tools/argcheck.py`)

Compared the flocked composed-ledger audit against the retained seq 35 `claude-c041-b` audit: `3,191` functions, `166` rewrite sites, `58` flagged functions, `100` issues, `640` notes; no new findings. Exit `2` reflects unchecked coverage (`740` functions), not a clean C++ prototype audit. All function records agree after mapping destination paths to their seq 35 owners, ignoring record order and the representative including unit for declarations from shared headers. Declaration locations, lines, types, and the declaring/defining distinction are preserved in the comparison.

Thirty moved functions carry `58` inherited issues; twelve carry `15` inherited notes. These rows do not introduce new contracts:

- `missing_core_parameters`: `00103258`, `00103978`, `00104dd8`, `00104f90`, `0015e684`, `0015e948`, `0016c9f0`, `00175838`, `00181448`, `001816e0`, `00181700`, `001826fc`, `001852f4`, `001852f8`, `00186944`, `00190688`, `00191134`, `00192afc`, `00195a08`, `00195ad0`, `00195ec4`.
- `void_result_consumed`: `00103978`, `00104d30`, `00104d58`, `00105084`, `00106120`, `001071cc`, `001074d0`, `0010bed4`, `0018d074`, `00192afc`.
- `missing_float_parameters`: `001971a0`.
- Notes on moved functions: `0012ff20`, `00136878`, `001677a4`, `00169878`, `001721d8`, `001748ac`, `00174cb0`, `0017a9b4`, `001bbdd4`, `001c1600`, `001c16e8`, `001eb1cc`.

## Preserved `ORIGINAL BUG:` Comments

No `ORIGINAL BUG:` comment is added or changed. The moved units carry their accepted comments unchanged:

- `func_00170234` (`src/engine/audio/audio_manager_is_channel_active.cpp`): `ORIGINAL BUG: non-sentinel channel values are not range-checked before indexing the four resource records.`
- `func_00104abc` (`src/engine/graphics/renderer_shutdown_state_cleanup.cpp`): `ORIGINAL BUG: shutdown is unconditional even if the second client is null.`
- `func_00167860` (`src/game/common/item_page_set_init.cpp`): `ORIGINAL BUG: the entry array allocation is not checked before it is filled.`
- `func_001b7d50` (`src/game/common/name_table_populate_names.cpp`): `ORIGINAL BUG: allocation failure is not checked before filling the table.`
- `func_00190c1c` (`src/game/common/question_bank_set_category_pattern_members.c`): `ORIGINAL BUG: counts above six overrun this record's value array.`
- `func_0017a9b4` (`src/game/common/top_bg_panel_set_all_slots_enabled.cpp`): `ORIGINAL BUG: the table pointer is used without a null check.`
- `func_0017a71c` (`src/game/common/top_bg_panel_set_slot_enabled.cpp`): `ORIGINAL BUG: the table pointer is used without a null check.`
- `func_0016c9f0` (`src/game/scenes/idiom_dictionary_scene_refresh_page.c`): `ORIGINAL BUG: negative page yields negative index, which passes both signed upper-bound checks and reads screen->indices[index] out of bounds.`
- `func_001b6c90` (`src/game/title/menu_option_group_create_top_displays.cpp`): `ORIGINAL BUG: label setup is not skipped if allocation fails.`
- `func_0016dbc4` (`src/hwr/bridge/drawing_input_begin_session.c`): `ORIGINAL BUG: the leading drawing display is used without a null check.`
- `func_0017d214` (`src/hwr/hwr_score_bucket_stroke_split.c`): `ORIGINAL BUG: node, node->left, node->right, and data_0024385c are not null-checked, and first_stroke + k is not bounds-checked against HwrWorkspace.offsets or bss_004dffdc.`
- `func_00120eb8` (`src/sdk/fs/fs_is_sdmc_detected.cpp`): `ORIGINAL BUG: a returning error reporter leaves value uninitialized after failed IPC.`
- `func_00148094` (`src/sdk/snd/dsp_convert_process_address_from_dsp_dram.cpp`): `ORIGINAL BUG: the service result is discarded; failure is returned even when the service has successfully populated the output.`

## Packager Gates (pre-prepare; `tools/accept.py` not run)

- `accept.compose_units` over `config/matches.json` at seq 35 and this manifest gives `3,122` units and `3,191` functions. `131` move rows retire `126` source paths. Every destination's source is byte-identical to its seq 35 owner.
- `tools/match.py` on each moved destination: `126/126` units, `131/131` functions MATCH at the frozen ledger profiles with v20 + `anonymous-string-records-v1`. The `16` units not moved in this revision also MATCH at their accepted paths.
- `tools/interfaces.py check --allow-unchecked-cpp` on the composed ledger: `2,133` C units checked; `989` C++ units ODR-checked only; zero disagreements and zero policy findings.
- `tools/readability_report.py --check` passes. With the composed ledger: `1,876 / 4,545` creditable functions named, `1,590 / 3,191` matched functions named, `2,330 / 3,122` units in semantic folders (`74.63%`), and `2,401 / 3,122` descriptive filenames (`76.91%`).
- `tools/argcheck.py` (machine-wide lock, composed ledger): see Caller-Contract Audit above.
- Candidate build `pk-c040-names-rehome-r2-try3` (`--fresh --jobs 6`, machine-wide heavy lock): **PASS**. All `3,191` credited functions (`435,172 B`) match; `code.bin` and ExeFS `.code` are identical to the originals. The receipt binds this names overlay and the composed ledger.
- `git diff --check` clean; no ROM bytes, keys, disassembly or compilers are committed (ledgers, argcheck JSON and
  builds stay in git-ignored `scratch/` and `build/`).
