# Known Issues — `c040-names-rehome`

## Scope & Summary

`c040-names-rehome` is staged on main `715f0227d` (finalized seq 33, `c039-small-wave-names-r2`). It is the second
readability round from the native-port work (ArmDecoder): descriptive names for credited functions and rehomes of
accepted units out of legacy intake folders. It adds no function, changes no source text, header, profile or author,
and is composed and gated over `config/matches.json` (seq 33: `3,160` functions / `421,812 B`) plus this checkpoint's
candidates, under the live models **`armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`**.

- **`0`** new functions; credited totals stay **`3,160 / 4,545`** functions and **`421,812 / 1,120,082 B`**.
- **`142`** moves of accepted units (**`147`** functions, **`15,964 B`**): git renames with identical text
  (`100%` similarity) from legacy folders (`src/checkpoint*`, `src/wave*`, `src/retries`, `src/sdk`, `src/sdk2`,
  `src/pilot`, `src/large`, `src/hwr`) into `src/{engine,game,sdk}/<area>/` and `src/hwr/bridge/`. Each unit keeps its
  profile, author and any other ledger fields; only `source` and `reason` change. Every moved unit re-MATCHes at
  its new path.
- **`config/names.json`: `+374`** `[INFERENCE]` names, all kind `function` (every named function is credited),
  `0` renames, `0` removals, `0` kind changes. No source or header refers to a new name; credited units keep their
  `func_XXXXXXXX` definitions. The longer behaviour statements are in `docs/names/c040-evidence.md`.
- **Headers:** none changed. No `include/nw/...` header, no `src/nw4c` or `src/models` unit is touched.
- **Projected readability** (`tools/readability_report.py`, LIVE seq 33 -> after this checkpoint; not LIVE): semantic
  names for creditable functions `1,132` -> **`1,506 / 4,545`** (`24.91%` -> `33.14%`); within credited matches
  `949 / 3,160` -> **`1,323 / 3,160`** (`30.03%` -> `41.87%`).

**Review footprint: `147` moved function rows** (no new, revised or reopened function; no header change, so no R1
caller is reopened) plus the `374` name entries (evidence).

## Moves (`142` units, `147` functions)

Destination: the subsystem folder that already holds most accepted units with the same name prefix, else the area
named by the unit's callers and data. File names describe the unit's functions, mostly as the snake-case overlay name of its first function (SDK IPC
wrappers keep their command id). `Overlay name` is the name at that address after this checkpoint (`new` = added here).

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
| `func_001c4484` | 12 B | `game` | `src/wave12/func_001c4484.cpp` | `src/engine/audio/handle_set_slot_to_minus_one.cpp` | `Handle_SetSlotToMinusOne` (new) | none (git rename) |
| `func_001685c0` | 88 B | `game` | `src/checkpoint10/func_001685c0.cpp` | `src/engine/graphics/display_handle_release_objects_and_descriptor_table.cpp` | `DisplayHandle_ReleaseObjectsAndDescriptorTable` (new) | none (git rename) |
| `func_00168618` | 88 B | `game` | `src/checkpoint10/func_00168618.cpp` | `src/engine/graphics/display_handle_release_six_objects.cpp` | `DisplayHandle_ReleaseSixObjects` (new) | none (git rename) |
| `func_00103978` | 52 B | `game` | `src/checkpoint10/func_00103978.c` | `src/engine/graphics/font_sheet_init.c` | `FontSheet_Init` | none (git rename) |
| `func_0012f84c` | 72 B | `game` | `src/checkpoint10/func_0012f84c.cpp` | `src/engine/graphics/graphics_context_wait_for_completion.cpp` | `GraphicsContext_WaitForCompletion` (new) | none (git rename) |
| `func_001d2204` | 40 B | `middleware` | `src/checkpoint15/func_001d2204.cpp` | `src/engine/graphics/render_complete_lifetime_deleting_dtor.cpp` | `RenderCompleteLifetime_DeletingDtor` (new) | none (git rename) |
| `func_00104abc` | 140 B | `game` | `src/wave18/func_00104abc.cpp` | `src/engine/graphics/renderer_shutdown_state_cleanup.cpp` | `RendererShutdownState_Cleanup` (new) | none (git rename) |
| `func_0010dd88` | 224 B | `game` | `src/checkpoint10/func_0010dd88.cpp` | `src/engine/graphics/renderer_state_init.cpp` | `RendererState_Init` (new) | none (git rename) |
| `func_00117684` | 92 B | `game` | `src/checkpoint11/func_00117684.cpp` | `src/engine/graphics/shader_configuration_release_resources.cpp` | `ShaderConfiguration_ReleaseResources` (new) | none (git rename) |
| `func_0010de68` | 556 B | `game` | `src/large/func_0010de68.c` | `src/engine/graphics/shader_resource_setup_by_kind.c` | `ShaderResource_SetupByKind` (new) | none (git rename) |
| `func_00106120` | 20 B | `game` | `src/wave16/func_00106120.c` | `src/engine/graphics/texture_registry_init.c` | `TextureRegistry_Init` | none (git rename) |
| `func_00104f90` | 52 B | `game` | `src/wave6/func_00104f90.c` | `src/engine/graphics/texture_registry_release.c` | `TextureRegistry_Release` | none (git rename) |
| `func_0010d644` | 148 B | `middleware` | `src/checkpoint10/func_0010d644.cpp` | `src/engine/graphics/viewport_build_and_pass_target_sized_rect.cpp` | `Viewport_BuildAndPassTargetSizedRect` (new) | none (git rename) |
| `func_001543b8` | 128 B | `game` | `src/checkpoint12/intake-r22/final_func_001543b8/func_001543b8.cpp` | `src/engine/input/input_session_dispatch_block_callback.cpp` | `InputSession_DispatchBlockCallback` (new) | none (git rename) |
| `func_00191134` | 16 B | `game` | `src/wave8/func_00191134.c` | `src/engine/layout/animation_get_interval.c` | `Animation_GetInterval` | none (git rename) |
| `func_00170f6c` | 88 B | `game` | `src/wave18/func_00170f6c.cpp` | `src/engine/layout/display_collection_release_objects.cpp` | `DisplayCollection_ReleaseObjects` (new) | none (git rename) |
| `func_0016de90` | 124 B | `sdk` | `src/sdk2/func_0016de90.cpp` | `src/engine/layout/display_deactivate_collection_entry.cpp` | `Display_DeactivateCollectionEntry` (new) | none (git rename) |
| `func_001ebca0` | 260 B | `game` | `src/checkpoint10/func_001ebca0_canonical.cpp` | `src/engine/layout/display_flush_pending_update.cpp` | `Display_FlushPendingUpdate` (new) | none (git rename) |
| `func_00181448` | 160 B | `game` | `src/wave11/func_00181448.c` | `src/engine/layout/display_queue_enqueue.c` | `DisplayQueue_Enqueue` | none (git rename) |
| `func_0015e948` | 12 B | `game` | `src/wave6/func_0015e948.c` | `src/engine/layout/display_set_link_active.c` | `Display_SetLinkActive` | none (git rename) |
| `func_0015e830` | 148 B | `game` | `src/checkpoint11/alignment_vertical-r15.cpp` | `src/engine/layout/display_set_pane_text_and_base_position_v.cpp` | `Display_SetPaneTextAndBasePositionV` (new) | none (git rename) |
| `func_001826fc` | 28 B | `game` | `src/wave6/func_001826fc.c` | `src/engine/layout/display_set_pane_visible.c` | `Display_SetPaneVisible` | none (git rename) |
| `func_0015e684` | 20 B | `game` | `src/retries/func_0015e684.c` | `src/engine/layout/display_set_position_3d.c` | `Display_SetPosition3D` | none (git rename) |
| `func_00181700` | 36 B | `game` | `src/wave7/func_00181700.c` | `src/engine/layout/display_set_rotation.c` | `Display_SetRotation` | none (git rename) |
| `func_001816e0` | 32 B | `game` | `src/wave7/func_001816e0.c` | `src/engine/layout/display_set_scale_2d.c` | `Display_SetScale2D` | none (git rename) |
| `func_0017a71c` | 200 B | `game` | `src/checkpoint10/collect-r2/func_0017a71c.cpp` | `src/engine/layout/display_set_slot_enabled.cpp` | `Display_SetSlotEnabled` (new) | none (git rename) |
| `func_0017a9b4` | 220 B | `game` | `src/checkpoint10/func_0017a9b4.cpp` | `src/engine/layout/display_set_slots_active_with_names.cpp` | `Display_SetSlotsActiveWithNames` (new) | none (git rename) |
| `func_0015e4a8` | 96 B | `game` | `src/wave20/func_0015e4a8.cpp` | `src/engine/layout/display_set_text_spacing.cpp` | `Display_SetTextSpacing` (new) | none (git rename) |
| `func_00195a08` | 72 B | `game` | `src/wave6/func_00195a08.c` | `src/engine/layout/display_update_slot_flag.c` | `Display_UpdateSlotFlag` | none (git rename) |
| `func_001f0000` | 8 B | `game` | `src/wave8/func_001f0000.cpp` | `src/engine/layout/layout_get_animation_status_flags.cpp` | `Layout_GetAnimationStatusFlags` (new) | none (git rename) |
| `func_001cf1cc` | 16 B | `game` | `src/wave12/func_001cf1cc.c` | `src/engine/layout/layout_set_color_entry.c` | `Layout_SetColorEntry` (new) | none (git rename) |
| `func_001ad6ec` | 28 B | `game` | `src/wave7/func_001ad6ec.cpp` | `src/engine/layout/message_layout_set_entry2_animation_pos.cpp` | `MessageLayout_SetEntry2AnimationPos` (new) | none (git rename) |
| `func_0016ec28` | 68 B | `middleware` | `src/wave11/func_0016ec28.c` | `src/engine/layout/motion_state_play.c` | `MotionState_Play` | none (git rename) |
| `func_0016ec6c` | 24 B | `sdk` | `src/wave11/func_0016ec6c.c` | `src/engine/layout/motion_state_set_looping.c` | `MotionState_SetLooping` | none (git rename) |
| `func_00169878` | 124 B | `middleware` | `src/wave19/func_00169878.c` | `src/engine/layout/packed_record_set_find.c` | `PackedRecordSet_Find` | none (git rename) |
| `func_001f281c` | 120 B | `sdk` | `src/retries/func_001f281c.cpp` | `src/engine/layout/packed_record_set_read_record.cpp` | `PackedRecordSet_ReadRecord` (new) | none (git rename) |
| `func_0015dc14` | 92 B | `game` | `src/wave14/func_0015dc14.cpp` | `src/engine/layout/text_format_container_set_formatted_text.cpp` | `TextFormatContainer_SetFormattedText` (new) | none (git rename) |
| `func_00177b10` | 24 B | `game` | `src/wave10/func_00177b10.cpp` | `src/engine/scene/scene_set_deferred_callback.cpp` | `Scene_SetDeferredCallback` | none (git rename) |
| `func_0014793c` | 88 B | `sdk` | `src/checkpoint10/func_0014793c.c` | `src/engine/scene/transition_curtain_reset.c` | `TransitionCurtain_Reset` | none (git rename) |
| `func_001071cc` | 32 B | `game` | `src/wave9/func_001071cc.c` | `src/engine/system/engine_boot_initialize.c` | `Engine_BootInitialize` | none (git rename) |
| `func_001852f4` | 4 B | `game` | `src/wave4/func_001852f4.c` | `src/engine/system/engine_delete_wrapper.c` | `Engine_DeleteWrapper` | none (git rename) |
| `func_001351bc` | 116 B | `sdk` | `src/wave15/func_001351bc.c` | `src/engine/system/engine_destroy_resource_event_pool.c` | `Engine_DestroyResourceEventPool` (new) | none (git rename) |
| `func_0019dd28` | 40 B | `game` | `src/wave17/func_0019dd28.cpp` | `src/engine/system/heap_arena_call_heap_helper_and_clear_signature_if_nonzero.cpp` | `HeapArena_CallHeapHelperAndClearSignatureIfNonzero` (new) | none (git rename) |
| `func_001d99cc` | 64 B | `game` | `src/wave8/func_001d99cc.cpp` | `src/engine/system/heap_storage_destroy.cpp` | `HeapStorage_Destroy` (new) | none (git rename) |
| `func_001b7308` | 52 B | `game` | `src/retries/func_001b7308.cpp` | `src/engine/system/joined_handle_owner14_close_completion_handle.cpp` | `JoinedHandleOwner14_CloseCompletionHandle` (new) | none (git rename) |
| `func_001bba58` | 52 B | `game` | `src/retries/func_001bba58.cpp` | `src/engine/system/joined_handle_owner18_close_completion_handle.cpp` | `JoinedHandleOwner18_CloseCompletionHandle` (new) | none (git rename) |
| `func_00105084` | 64 B | `game` | `src/pilot/loop_resources.c` | `src/engine/system/loop_resources_free_record_allocations.c` | `LoopResources_FreeRecordAllocations` (new) | none (git rename) |
| `func_001d5c10` | 64 B | `sdk` | `src/retries/func_001d5c10.c` | `src/engine/system/operation_stop.c` | `Operation_Stop` (new) | none (git rename) |
| `func_0019ebd0` | 68 B | `game` | `src/checkpoint10/func_0019ebd0.cpp` | `src/engine/system/resource_publication_publish.cpp` | `ResourcePublication_Publish` | none (git rename) |
| `func_0020e32c` | 24 B | `game` | `src/checkpoint10/func_0020e32c.cpp` | `src/engine/system/service_runtime_init_result.cpp` | `ServiceRuntime_InitResult` (new) | none (git rename) |
| `func_00148304` | 84 B | `game` | `src/retries/func_00148304.cpp` | `src/engine/system/service_workers_destroy_thread_members.cpp` | `ServiceWorkers_DestroyThreadMembers` (new) | none (git rename) |
| `func_00215eac` | 8 B | `game` | `src/wave8/func_00215eac.cpp` | `src/engine/system/signal_callback_signal_event.cpp` | `SignalCallback_SignalEvent` (new) | none (git rename) |
| `func_0015dc70` | 236 B | `game` | `src/wave12/func_0015dc70.cpp` | `src/engine/system/system_get_date_time.cpp` | `System_GetDateTime` | none (git rename) |
| `func_00195ad0` | 156 B | `game` | `src/wave16/func_00195ad0.c` | `src/engine/system/task_scheduler_remove_task.c` | `TaskScheduler_RemoveTask` | none (git rename) |
| `func_001074d0` | 32 B | `game` | `src/wave9/func_001074d0.c` | `src/engine/system/task_scheduler_remove_task2_if_enabled.c` | `TaskScheduler_RemoveTask2IfEnabled` (new) | none (git rename) |
| `func_00190688` | 32 B | `sdk` | `src/wave17/func_00190688.c` | `src/engine/system/task_scheduler_set_callback.c` | `TaskScheduler_SetCallback` | none (git rename) |
| `func_00186944` | 24 B | `game` | `src/wave17/func_00186944.c` | `src/engine/system/task_scheduler_set_wait.c` | `TaskScheduler_SetWait` | none (git rename) |
| `func_00175838` | 16 B | `game` | `src/wave11/func_00175838.c` | `src/game/common/app_selection_get_screen.c` | `AppSelection_GetScreen` | none (git rename) |
| `func_00174cb0` | 24 B | `game` | `src/wave11/func_00174cb0.cpp` | `src/game/common/array_owner_init.cpp` | `ArrayOwner_Init` (new) | none (git rename) |
| `func_0016e3e0` | 156 B | `game` | `src/wave10/func_0016e3e0.cpp` | `src/game/common/character_panel_apply_slot_name_table.cpp` | `CharacterPanel_ApplySlotNameTable` (new) | none (git rename) |
| `func_001b54ec` | 268 B | `game` | `src/checkpoint10/func_001b54ec.cpp` | `src/game/common/character_panel_set_slots_active.cpp` | `CharacterPanel_SetSlotsActive` (new) | none (git rename) |
| `func_001b376c` | 344 B | `game` | `src/checkpoint11/choice_activation-r8.cpp` | `src/game/common/choice_grid_activate_entry_objects.cpp` | `ChoiceGrid_ActivateEntryObjects` (new) | none (git rename) |
| `func_001d995c` | 112 B | `sdk` | `src/retries/func_001d995c.cpp` | `src/game/common/cleanup_registry_alloc_with_callback.cpp` | `CleanupRegistry_AllocWithCallback` (new) | none (git rename) |
| `func_001d2fe8` | 184 B | `game` | `src/checkpoint10/func_001d2fe8.c` | `src/game/common/extended_timed_state_tick.c` | `ExtendedTimedState_Tick` (new) | none (git rename) |
| `func_001f4d38` | 36 B | `game` | `src/wave16/func_001f4d38.cpp` | `src/game/common/indexed_slots_exchange_slot.cpp` | `IndexedSlots_ExchangeSlot` (new) | none (git rename) |
| `func_00167860` | 96 B | `game` | `src/wave8/func_00167860.cpp` | `src/game/common/item_page_set_init.cpp` | `ItemPageSet_Init` (new) | none (git rename) |
| `func_00178f84` | 44 B | `game` | `src/wave8/func_00178f84.cpp` | `src/game/common/list_controller_get_selected_value.cpp` | `ListController_GetSelectedValue` (new) | none (git rename) |
| `func_001b7d50` | 92 B | `game` | `src/checkpoint10/resume_names_varargs.cpp` | `src/game/common/name_table_populate_names.cpp` | `NameTable_PopulateNames` | none (git rename) |
| `func_0017e634` | 12 B | `game` | `src/wave8/func_0017e634.c` | `src/game/common/object_manager_unlink_active_entry.c` | `ObjectManager_UnlinkActiveEntry` (new) | none (git rename) |
| `func_001f1890` | 24 B | `game` | `src/wave13/func_001f1890.cpp` | `src/game/common/optional_voice_mode_get_active_mode.cpp` | `OptionalVoiceMode_GetActiveMode` (new) | none (git rename) |
| `func_001d2be8` | 64 B | `game` | `src/wave18/func_001d2be8.c` | `src/game/common/progress_counters_step_all.c` | `ProgressCounters_StepAll` (new) | none (git rename) |
| `func_001c1600` | 104 B | `game` | `src/checkpoint10/func_001c1600.cpp` | `src/game/common/prompt_manager_release_handle0_objects_and_descriptor_table.cpp` | `PromptManager_ReleaseHandle0ObjectsAndDescriptorTable` (new) | none (git rename) |
| `func_001c1700` | 148 B | `game` | `src/wave12/func_001c1700.cpp` | `src/game/common/prompt_manager_tick_delay.cpp` | `PromptManager_TickDelay` (new) | none (git rename) |
| `func_00190c1c` | 240 B | `game` | `src/checkpoint10/func_00190c1c.c` | `src/game/common/question_bank_set_category_pattern_members.c` | `QuestionBank_SetCategoryPatternMembers` (new) | none (git rename) |
| `func_001b695c` | 176 B | `game` | `src/checkpoint11/scalar_collection.cpp` | `src/game/common/scalar_collection_get_instance.cpp` | `ScalarCollection_GetInstance` (new) | none (git rename) |
| `func_001b6904` | 88 B | `game` | `src/checkpoint11/func_001b6904.cpp` | `src/game/common/selection_collections_destroy.cpp` | `_ZN14PairCollectionD1Ev` | none (git rename) |
| `func_001b6b9c` | 88 B | `game` | `src/checkpoint11/func_001b6904.cpp` | `src/game/common/selection_collections_destroy.cpp` | `_ZN16ScalarCollectionD1Ev` | none (git rename) |
| `func_001b7cf8` | 88 B | `game` | `src/checkpoint11/func_001b6904.cpp` | `src/game/common/selection_collections_destroy.cpp` | `ChoiceCollection_ClearEntries` (new) | none (git rename) |
| `func_001aced0` | 88 B | `game` | `src/checkpoint11/slot_teardown.cpp` | `src/game/common/selection_set2_clear_cells.cpp` | `SelectionSet2_ClearCells` (new) | none (git rename) |
| `func_001c3010` | 88 B | `game` | `src/checkpoint10/func_001c3010.cpp` | `src/game/common/timed_display_controller_clear_slots.cpp` | `TimedDisplayController_ClearSlots` (new) | none (git rename) |
| `func_001677a4` | 188 B | `game` | `src/wave14/func_001677a4.cpp` | `src/game/menu/item_page_init.cpp` | `ItemPage_Init` (new) | none (git rename) |
| `func_00178f5c` | 40 B | `game` | `src/checkpoint11/text_table_lookup-r9.c` | `src/game/menu/menu_item_get_table1_entry.c` | `MenuItem_GetTable1Entry` (new) | none (git rename) |
| `func_001eb694` | 40 B | `game` | `src/wave12/func_001eb694.c` | `src/game/menu/menu_item_get_table2_entry.c` | `MenuItem_GetTable2Entry` (new) | none (git rename) |
| `func_001b6c90` | 156 B | `game` | `src/checkpoint15/func_001b6c90.cpp` | `src/game/menu/menu_option_group_init_displays.cpp` | `MenuOptionGroup_InitDisplays` (new) | none (git rename) |
| `func_001c16e8` | 24 B | `game` | `src/wave17/func_001c16e8.cpp` | `src/game/scenes/credits_scene_request_descriptor_table.cpp` | `CreditsScene_RequestDescriptorTable` (new) | none (git rename) |
| `func_001c1dc4` | 24 B | `game` | `src/wave17/func_001c1dc4.cpp` | `src/game/scenes/exam_scene_request_descriptor_table.cpp` | `ExamScene_RequestDescriptorTable` (new) | none (git rename) |
| `func_0016c9f0` | 272 B | `game` | `src/wave15/func_0016c9f0.c` | `src/game/scenes/idiom_dictionary_scene_refresh_page.c` | `IdiomDictionaryScene_RefreshPage` (new) | none (git rename) |
| `func_0016dae8` | 220 B | `game` | `src/wave19/func_0016dae8.c` | `src/game/scenes/idiom_dictionary_scene_set_input_mode.c` | `IdiomDictionaryScene_SetInputMode` (new) | none (git rename) |
| `func_001bbdd4` | 496 B | `game` | `src/checkpoint10/collect-r2/func_001bbdd4.cpp` | `src/game/scenes/idiom_dictionary_scene_update_options_state.cpp` | `IdiomDictionaryScene_UpdateOptionsState` (new) | none (git rename) |
| `func_0016d600` | 220 B | `game` | `src/wave19/func_0016d600.c` | `src/game/scenes/kanji_dictionary_scene_set_input_mode.c` | `KanjiDictionaryScene_SetInputMode` (new) | none (git rename) |
| `func_001c2d74` | 92 B | `game` | `src/wave17/func_001c2d74.cpp` | `src/game/scenes/main_menu_scene_release_resource_handles.cpp` | `MainMenuScene_ReleaseResourceHandles` (new) | none (git rename) |
| `func_001e3050` | 80 B | `game` | `src/wave19/func_001e3050.cpp` | `src/game/scenes/question_handwriting_scene_init_entry_table.cpp` | `QuestionHandwritingScene_InitEntryTable` (new) | none (git rename) |
| `func_001d5c50` | 60 B | `game` | `src/wave18/func_001d5c50.cpp` | `src/game/scenes/scene_toggle_set_enabled.cpp` | `SceneToggle_SetEnabled` (new) | none (git rename) |
| `func_001e807c` | 384 B | `game` | `src/wave11/func_001e807c.cpp` | `src/game/scenes/title_screen_scene_prepare.cpp` | `TitleScreenScene_Prepare` | none (git rename) |
| `func_001e387c` | 224 B | `game` | `src/wave19/func_001e387c.cpp` | `src/game/scenes/title_splash_scene_prepare.cpp` | `TitleSplashScene_Prepare` | none (git rename) |
| `func_0016c0f8` | 88 B | `game` | `src/checkpoint11/func_0016c0f8.cpp` | `src/game/scenes/user_setup_scene_apply_action_list.cpp` | `UserSetupScene_ApplyActionList` (new) | none (git rename) |
| `func_001c13f4` | 88 B | `game` | `src/wave18/func_001c13f4.cpp` | `src/game/scenes/w18_wide_display_collection_release_handle_objects.cpp` | `W18WideDisplayCollection_ReleaseHandleObjects` (new) | none (git rename) |
| `func_001c29ac` | 136 B | `game` | `src/wave17/func_001c29ac.cpp` | `src/game/scenes/w6_display_collection_release_and_clear_group0_objects.cpp` | `W6DisplayCollection_ReleaseAndClearGroup0Objects` (new) | none (git rename) |
| `func_001721d8` | 12 B | `game` | `src/wave11/func_001721d8.cpp` | `src/game/unsorted/w11_handle_a_set_id_to_minus_one.cpp` | `W11HandleA_SetIdToMinusOne` (new) | none (git rename) |
| `func_001748ac` | 12 B | `game` | `src/wave11/func_001748ac.cpp` | `src/game/unsorted/w11_handle_b_reset_id.cpp` | `W11HandleB_ResetId` (new) | none (git rename) |
| `func_001c1abc` | 88 B | `game` | `src/wave17/func_001c1abc.cpp` | `src/game/unsorted/w17_small_collection_clear_handle_objects.cpp` | `W17SmallCollection_ClearHandleObjects` (new) | none (git rename) |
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
| **Total (147)** | **15,964 B** | | | | | |

### Moves considered and not made (`17` units)

- **R1 removed-helper callers (`2`):** `src/wave18/func_001819f4.c` (`func_001819f4`, `register_drawing_input_cleanup`)
  and `src/wave18/func_001eade0.cpp` (`func_001eade0`, `register_style_owner_cleanup`). Their helpers live in
  `src/models/object_registration/`; they stay put so no R1 row is reopened. Their names are still added.
- **Explicit dispatch tables (`6`):** units that install or call through an explicit typed table stay put, so no
  explicit-table row is reopened (their names are still added where new): `src/wave8/func_00185ba0.cpp`,
  `src/wave15/func_00216130.cpp`, `src/wave17/func_00183234.cpp`, `src/checkpoint10/func_0018d894.cpp`,
  `src/checkpoint10/func_0016cb6c.cpp`, `src/wave17/func_001c5b68.cpp`.
- **Names dropped (`9`):** a unit moves only when every function in it has an overlay name; these lost a drafted name
  in the independent check (below): `src/checkpoint10/func_00116c1c.c`, `src/checkpoint10/func_00193168.cpp`, `src/checkpoint11/pair_collection.cpp`, `src/checkpoint15/recon-small/category_variadic.c`, `src/sdk2/func_001267c0.c`, `src/wave1/func_00102cb0.c`, `src/wave10/func_00179724.cpp`, `src/wave14/func_001e37e0.c`, `src/wave14/func_001f15e0.cpp`.
- Not proposed at all: `src/models*` units and companions, `src/nw4c` destinations, units with local
  struct/union/class definitions, users of the interior symbols `data_00242d8c` / `bss_00280af8`, and every unit
  touched by c039-r2 (its `21` rehomes, `4` new and `4` revised units).

## `config/names.json` (`+374`)

Every entry: `{address, kind: "function", evidence}`; the evidence is one line, `[INFERENCE] <behaviour clause>;
<call sites>; <source path>.` (`239` characters on average, at most `333`). Call sites and pool cells come from
`config/catalogue.json` and the image's literal pools, with caller names as of seq 33 (`func_XXXXXXXX` = unnamed at seq
33; several of those are named by this checkpoint). The path is the defining source after this checkpoint. Names are
descriptive readability labels, not recovered historical identifiers. Library internals (`nw::snd`, `nw::lyt`,
`nw::gfx`, `nw::font`, nngx and SDK service internals) are not named here; they are left for upstream NW4C names.

How each name was checked:

1. A drafted name and a long behaviour statement were written from the accepted source unit, its headers, its callers
   and its callees, and checked by a second model against that source (rejecting any false statement).
2. The one-line clause was condensed from the behaviour and checked the same way (`4` drafted names whose clause never
   passed were dropped). `22` long names were shortened in a clarity pass where the source shows the meaning
   (e.g. `DisplayCollection_ReleaseObjects`, `AllocatorBase_Destruct`, `MenuOptionGroup_SetActiveOption`); each
   shortened name was re-checked.
3. On this base, every remaining name and clause was checked again by an independent model given only the source,
   callers and callees. **Every name it questioned was dropped (`45`)**: `12` where it disputed the clause, `12` where
   it disputed both or returned no verdict (`5`), `21` where it found the name stronger than the code (mostly prefixes and global names taken from
   overlay/header names it could not see, e.g. `g_active_user_save`); `2` more were dropped because the addresses
   already carry mangled destructor names (`_ZN14PairCollectionD1Ev`, `_ZN16ScalarCollectionD1Ev`).

Dropped in step 3: `Animation_SetClockFlag29` (`func_00145b3c`), `Animation_SetClockFlagB` (`func_00145b4c`), `AppSelection_SetAttempts` (`func_001dc170`), `AppSelection_SetMode` (`func_00171a88`), `AttributeTable_InitCursorAtRecord` (`func_001267c0`), `AudioManager_GetChannelResource` (`func_00172994`), `BootTask_WaitAudioLoadStep` (`func_00135ae8`), `CategoryConfig_GetGroupCount` (`func_001dd388`), `CategoryConfig_GetItemKind` (`func_00171c58`), `DisplayCollection_InitMissingHandleObjects` (`func_001c2020`), `DisplayQueue_DisableCounter` (`func_0019eb24`), `DisplayQueue_IsCounterReady` (`func_00105408`), `Display_ApplyNameTableToVisualNodeFirstObject` (`func_001ea0cc`), `Display_GetAndConfigureObject` (`func_0016eea4`), `DrawingSystem_SetClearColorAndPassTargetHandle` (`func_0019f170`), `ExamScene_UpdateControls9And10ByXThresholds` (`func_0016337c`), `FormattedText_ComputeAdjustedBufferSize` (`func_001f15e0`), `GameInput_Finalize` (`func_00102cb0`), `HeapManager_FreeToGlobalExpHeap` (`func_001e37e0`), `ItemPageSet_SumResultsForKind` (`func_00173078`), `ListController_ResetGroupSelection` (`func_001e8934`), `MainMenuScene_SetCalendarDate` (`func_001c2280`), `MainMenuScene_SetState` (`func_0016fc1c`), `NameTable_InitBgUpEntries` (`func_00205380`), `PairCollection_GetInstance` (`func_001b6400`), `QuestionCategoryConfig_GetCount` (`func_00171d24`), `QuestionCategory_GetConfigValue` (`func_001dd61c`), `QuestionCategory_GetKindModeValue` (`func_001674e4`), `QuestionChoiceScene_StepLayerStates0To2` (`func_00161240`), `QuestionHandwriting_ActivateSessionCache` (`func_001dbc84`), `QuestionHandwriting_DeactivateSessionCache` (`func_00168dbc`), `QuestionUi_InitStartupDescriptors` (`func_00210964`), `Renderer_ProcessTwoBufferEntries` (`func_00116c1c`), `ScrollWidget_UpdateTouchDrag` (`func_001b3d48`), `TopBgPanel_ForwardPair` (`func_00176ae8`), `UserSave_GetTransformEntry` (`func_001db964`), `UserSave_IsFlag10Set` (`func_0016f9f0`), `UserSave_IsFlag40Set` (`func_00170e38`), `UserSave_ResetActivePayloadAndFirstFiveSlots` (`func_00181e44`), `UserSave_SetFlag10` (`func_0016fa38`), `UserSave_SetFlag20` (`func_0016fa18`), `UserSave_SetSelection` (`func_0016fccc`), `UserSave_TestResultFlags` (`func_0016992c`), `Utf16_ConvertFromCString` (`func_00193168`), `VramAllocator_GetNodes1SlotAddress` (`func_001177fc`).

Names by folder of the defining source (after this checkpoint):

| Folder | Names |
| --- | ---: |
| `src/engine/layout/` | 86 |
| `src/game/common/` | 63 |
| `src/engine/system/` | 26 |
| `src/game/question/` | 26 |
| `src/game/scenes/` | 21 |
| `src/game/user/` | 19 |
| `src/engine/graphics/` | 18 |
| `src/game/record/` | 18 |
| `src/game/menu/` | 11 |
| `src/checkpoint10/` | 8 |
| `src/game/exam/` | 8 |
| `src/game/dictionary/` | 7 |
| `src/sdk/snd/` | 7 |
| `src/engine/scene/` | 6 |
| `src/game/extra/` | 6 |
| `src/game/training/` | 6 |
| `src/wave17/` | 6 |
| `src/game/title/` | 5 |
| `src/engine/audio/` | 3 |
| `src/game/mykanken/` | 3 |
| `src/game/unsorted/` | 3 |
| `src/wave14/` | 2 |
| `src/wave18/` | 2 |
| `src/checkpoint15/` | 1 |
| `src/engine/archive/` | 1 |
| `src/engine/input/` | 1 |
| `src/game/ability/` | 1 |
| `src/hwr/` | 1 |
| `src/large/` | 1 |
| `src/sdk/fs/` | 1 |
| `src/sdk/math/` | 1 |
| `src/sdk/misc/` | 1 |
| `src/wave15/` | 1 |
| `src/wave20/` | 1 |
| `src/wave5/` | 1 |
| `src/wave6/` | 1 |
| `src/wave8/` | 1 |
| **Total** | **374** |

## Reopened Removed-Helper (R1) Callers

None. No header changes, so `accept.linker_review_summary` reopens no R1 caller; no moved unit is an R1 caller (the
two R1 callers that would have been moved were left in place, above) and none has a `removed_callees` record in
`pk-c040-names-rehome-try3`.

## Explicit Dispatch / Callback Tables (`docs/rulings/2026-10-25-explicit-dispatch-tables.md`)

No moved function defines, installs or calls through an explicit dispatch table (the six units that do were left in
place, above). No new or revised function exists.

## Documented ARMCC Compiler Extensions (`docs/rulings/2026-10-17-armcc-extensions.md`)

Checked by grepping every moved source (comments stripped) for `__forceinline`, `__inline`, `__declspec`,
`__schedule_barrier`, `__svc`, `__current_pc`, `__return_address`, `__asm`, `__packed`, `__weak`, `__attribute__`,
`NW_FORCE_INLINE` and `__value_in_regs`, and for calls of header-inlined `__forceinline` functions and `__svc`
declarations from `include/`. All are carried unchanged from the accepted text; each listed function requires a
`QUALIFIED` row. The other `115` moved units use no extension.

| Function(s) | Source (after move) | Extension use |
| --- | --- | --- |
| `func_001351bc` | `src/engine/system/engine_destroy_resource_event_pool.c` | direct `__inline` helper(s) `release_event` |
| `func_001d2fe8` | `src/game/common/extended_timed_state_tick.c` | direct `__forceinline` helper(s) `advance_counter` |
| `func_0016e3e0` | `src/game/common/character_panel_apply_slot_name_table.cpp` | header-inlined `__forceinline` `widget_display` (`include/game/screen.h`) |
| `func_0014b5d8` | `src/engine/audio/deferred_queue_insert_entry.cpp` | direct `__forceinline` helper(s) `enqueueEntry`, `entryLink`, `listEnd`, `setOwner` |
| `func_001b7308` | `src/engine/system/joined_handle_owner14_close_completion_handle.cpp` | direct `__inline` helper(s) `joined_completion`; `__svc` declarations `svcCloseHandle` (`0x23`) (`include/ctr/svc.h`) |
| `func_001bba58` | `src/engine/system/joined_handle_owner18_close_completion_handle.cpp` | direct `__inline` helper(s) `joined_completion`; `__svc` declarations `svcCloseHandle` (`0x23`) (`include/ctr/svc.h`) |
| `func_00148304` | `src/engine/system/service_workers_destroy_thread_members.cpp` | direct `__forceinline` destructor definition `ThreadHandle::~ThreadHandle` (class declared in its header); `__svc` declarations `svcCloseHandle` (`0x23`) (`include/ctr/svc.h`) |
| `func_001d995c` | `src/game/common/cleanup_registry_alloc_with_callback.cpp` | header-inlined `__forceinline` `new` (`include/game/command_state.h`) |
| `func_00120eb8` | `src/sdk/fs/fs_is_sdmc_detected.cpp` | direct `__forceinline` helper(s) `check_result`; direct `__current_pc()` |
| `func_001b54ec` | `src/game/common/character_panel_set_slots_active.cpp` | direct `__forceinline` helper(s) `widget_has_flag` |
| `func_001c3010` | `src/game/common/timed_display_controller_clear_slots.cpp` | direct `__inline` helper(s) `release_slot`, `reset_slot` |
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
| `func_0013e260` | `src/sdk/misc/ac_connect_async.cpp` | header-inlined `__forceinline` `ctrIpcCommandBuffer` (`include/ctr/ipc.h`), `ctrIpcHeader` (`include/ctr/ipc.h`), `ctrIpcTransportFailure` (`include/ctr/ipc.h`); `__svc` declarations `svcSendSyncRequest` (`0x32`) (`include/ctr/svc.h`) |
| `func_0010af8c` | `src/engine/archive/save_fs_worker_thread_main.cpp` | direct `__current_pc()` |

## Linker & Literal Model Uses (`armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`)

- **Moved functions:** `9` carry non-R1 linker rewrite rows (`inline_nop` or `branchnop` onto bound targets); each
  row (offset, rule, target, word) is identical to the same function's row in `pk-c039-small-wave-names-r2-try1`
  (seq 33), so moving the source does not change its object's rewrites: `func_00193620`, `func_0016dae8`,
  `func_0010dd88`, `func_001b695c` (2 rows), `func_001852f4`, `func_0015e948`, `func_001071cc`, `func_0015e684`,
  `func_0010bed4`. No moved function has a removed-helper record, `U1` removal, section rewrite or literal rebinding.
- **Full-ledger model uses in `pk-c040-names-rehome-try3`:** `50` removed-helper records over the R1 callers, `21`
  U1 deleting-destructor removals, `21` section rewrites and `1` literal rebinding, the seq 33 counts. No model
  transition, so no `model_reviews` rows.

## Caller-Contract Audit (`tools/argcheck.py`)

Whole-ledger argcheck on the composed ledger (flock'd) exits `2` solely for inherited outside-scope findings: `57`
flagged functions / `98` issue records / `632` notes (`3,160` functions; `163` rewrite sites), the seq 33 counts.
Compared function by function with the c039-r2 packager's composed-ledger run (seq 33 ledger), ignoring source paths,
line numbers, receipt lists and prototype order, all `3,160` records are identical: the moves change no row.

## Preserved `ORIGINAL BUG:` Comments

No `ORIGINAL BUG:` comment is added or changed. The moved units carry their accepted comments unchanged:

- `func_00170234` (`src/engine/audio/audio_manager_is_channel_active.cpp`): `ORIGINAL BUG: non-sentinel channel values are not range-checked before indexing the four resource records.`
- `func_00104abc` (`src/engine/graphics/renderer_shutdown_state_cleanup.cpp`): `ORIGINAL BUG: shutdown is unconditional even if the second client is null.`
- `func_0017a71c` (`src/engine/layout/display_set_slot_enabled.cpp`): `ORIGINAL BUG: the table pointer is used without a null check.`
- `func_0017a9b4` (`src/engine/layout/display_set_slots_active_with_names.cpp`): `ORIGINAL BUG: the table pointer is used without a null check.`
- `func_00167860` (`src/game/common/item_page_set_init.cpp`): `ORIGINAL BUG: the entry array allocation is not checked before it is filled.`
- `func_001b7d50` (`src/game/common/name_table_populate_names.cpp`): `ORIGINAL BUG: allocation failure is not checked before filling the table.`
- `func_00190c1c` (`src/game/common/question_bank_set_category_pattern_members.c`): `ORIGINAL BUG: counts above six overrun this record's value array.`
- `func_001b6c90` (`src/game/menu/menu_option_group_init_displays.cpp`): `ORIGINAL BUG: label setup is not skipped if allocation fails.`
- `func_0016c9f0` (`src/game/scenes/idiom_dictionary_scene_refresh_page.c`): `ORIGINAL BUG: negative page yields negative index, which passes both signed upper-bound checks and reads screen->indices[index] out of bounds.`
- `func_0016dbc4` (`src/hwr/bridge/drawing_input_begin_session.c`): `ORIGINAL BUG: the leading drawing display is used without a null check.`
- `func_0017d214` (`src/hwr/hwr_score_bucket_stroke_split.c`): `ORIGINAL BUG: node, node->left, node->right, and data_0024385c are not null-checked, and first_stroke + k is not bounds-checked against`
- `func_00120eb8` (`src/sdk/fs/fs_is_sdmc_detected.cpp`): `ORIGINAL BUG: a returning error reporter leaves value uninitialized after failed IPC.`
- `func_00148094` (`src/sdk/snd/dsp_convert_process_address_from_dsp_dram.cpp`): `ORIGINAL BUG: the service result is discarded; failure is returned even when the service has successfully populated the output.`

## Packager Gates (pre-prepare; `tools/accept.py` not run)

- Ledger used for every gate: `config/matches.json` (seq 33) composed with `config/candidates/c040-names-rehome.json`
  (`accept.compose_units`): `3,091` units, `3,160` functions, `147` moves, `142` emptied old units removed.
- `tools/match.py` (v20 + `anonymous-string-records-v1`): all `142` moved units MATCH at their new paths under their
  ledger profile.
- `tools/interfaces.py check --allow-unchecked-cpp` on the composed ledger (`3,091` units): `0` disagreements, `0`
  policy findings (`2,120` checked; C++ units ODR-checked only).
- `tools/readability_report.py --check`: `config/names.json` passes (`0` validation errors); counters as in Scope.
- `tools/argcheck.py` (flock'd, composed ledger): as in the Caller-Contract Audit.
- Candidate build `pk-c040-names-rehome-try3` (`--fresh`, flock'd on the heavy lock, same models, composed seq 33
  ledger): **PASS**, `3,160 / 4,545` functions and `421,812 / 1,120,082 B` credited; `code.bin` and ExeFS `.code`
  identical. Every source hash it recorded and its `names.json` hash equal the committed tree. (`try1` was stopped and `try2`
  failed on a superseded move list while the moves were being narrowed; neither produced a result.)
- `git diff --check` clean; no ROM bytes, keys, disassembly or compilers are committed (ledgers, argcheck JSON and
  builds stay in git-ignored `scratch/` and `build/`).
