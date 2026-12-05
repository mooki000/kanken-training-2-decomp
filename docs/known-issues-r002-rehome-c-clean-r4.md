# Known Issues — `r002-rehome-c-clean-r4`

Checkpoint `r002-rehome-c-clean-r4` is a verbatim (`git R100`, 0 source-byte edits, 0 header edits) readability rehoming of
**1651 pure `.c` units (1679 credited functions)** from legacy staging folders (`src/wave*`, `src/checkpoint*`,
`src/retries/`, `src/sdk2/`, `src/solo/`) into semantic subsystem directories (`src/{sdk,nw4c,hwr,engine,game}/`),
carrying full base ledger provenance/qualification metadata from finalized seq-16 (`8ace9d177`) and `673` `[INFERENCE]`-labeled
entries in `config/names.json`.

Every review-required unit is pure C, 100% checked by `tools/interfaces.py` (`0` disagreements, `0` unchecked among moved units)
and `tools/argcheck.py` (`0` issues, `0` unchecked among moved units). In addition to the 26 non-`game`-profiled units withdrawn in
`r002-rehome-c-clean-r3`, this revision withdraws 4 pre-existing pointer-provenance units (`func_001791e0`, `func_001eb694`,
`func_00186598`, `func_00178f5c`) for dedicated contract remediation in later checkpoints.

## 1. Documented ARMCC Extensions (`docs/rulings/2026-10-17-armcc-extensions.md`)

The following **124** review-required functions use documented ARMCC extensions declared once in shared headers
(`include/ctr/svc.h` `__svc(N)` declarations, `include/ctr/cp15.h` CP15 named-register bindings via `ctrGetThreadLocalStorage` /
`ctrIpcCommandBuffer` / barriers, and compiler intrinsics `__schedule_barrier`, `__ldrex`, `__strex`, `__clrex`, `__dmb`, `__nop`,
`__usat`, `__current_pc`, `__return_address`, and `__vfp_status`) — either directly or via shared header wrappers.
Per `docs/rulings/2026-10-17-armcc-extensions.md`, these are credited as C with `QUALIFIED` review rows (no `__asm` statements,
blocks, or embedded-assembler functions appear in any moved unit):

| Function | Source | Extensions |
|---|---|---|
| `func_0010ba4c` | `src/sdk/fs/fs_subscribe_card_notification_a.c` | indirect wrapper over shared ARMCC __svc / CP15 / intrinsic helper |
| `func_0010ba9c` | `src/sdk/fs/fs_subscribe_card_notification_b.c` | indirect wrapper over shared ARMCC __svc / CP15 / intrinsic helper |
| `func_0010bc9c` | `src/sdk/fs/fs_ipc_08620040_set_priority.c` | __schedule_barrier, ctrGetThreadLocalStorage, svcSendSyncRequest |
| `func_0010be14` | `src/sdk/os/os_mutex_try_lock.c` | ctrGetThreadLocalStorage |
| `func_0010bf74` | `src/sdk/os/os_init_main_thread_tls.c` | ctrGetThreadLocalStorage |
| `func_0010bf88` | `src/sdk/svc/svc_map_shared_memory.c` | svcMapMemoryBlock |
| `func_0010c444` | `src/sdk/srv/srv_ipc_00010002_register_client.c` | __schedule_barrier, ctrGetThreadLocalStorage, svcSendSyncRequest |
| `func_0010d454` | `src/sdk/apt/apt_enable_and_wait.c` | indirect wrapper over shared ARMCC __svc / CP15 / intrinsic helper |
| `func_00112494` | `src/sdk/misc/ac_ipc_00080004_close_async.c` | ctrGetThreadLocalStorage, svcSendSyncRequest |
| `func_001124dc` | `src/sdk/misc/ac_ipc_00090002_get_close_result.c` | __schedule_barrier, ctrGetThreadLocalStorage, svcSendSyncRequest |
| `func_00112518` | `src/sdk/misc/ac_ipc_00400042_set_client_version.c` | __schedule_barrier, ctrGetThreadLocalStorage, svcSendSyncRequest |
| `func_00113404` | `src/sdk/fs/fs_ipc_08610042_init_sdk_version.c` | __schedule_barrier, ctrGetThreadLocalStorage, svcSendSyncRequest |
| `func_00113c74` | `src/sdk/misc/nim_ipc_00210000_initialize.c` | __schedule_barrier, ctrGetThreadLocalStorage, svcSendSyncRequest |
| `func_00113da0` | `src/sdk/srv/srv_ipc_00020000_enable_notification.c` | ctrIpcCommandBuffer, svcSendSyncRequest |
| `func_00113ddc` | `src/sdk/srv/srv_ipc_00090040_subscribe.c` | __schedule_barrier, ctrGetThreadLocalStorage, svcSendSyncRequest |
| `func_0011516c` | `src/sdk/apt/apt_close_session.c` | svcCloseHandle |
| `func_00115998` | `src/sdk/apt/apt_ipc_00020080_initialize.c` | ctrIpcCommandBuffer, svcSendSyncRequest |
| `func_001159e8` | `src/sdk/apt/apt_ipc_00010040_get_lock_handle.c` | ctrIpcCommandBuffer, svcSendSyncRequest |
| `func_00115a44` | `src/sdk/apt/apt_ipc_00270044_close_application.c` | ctrIpcCommandBuffer, svcSendSyncRequest |
| `func_00115ad4` | `src/sdk/apt/apt_ipc_00030040_enable.c` | __schedule_barrier, ctrGetThreadLocalStorage, svcSendSyncRequest |
| `func_00121364` | `src/sdk/os/os_clear_tls_slots.c` | ctrGetThreadLocalStorage |
| `func_00121768` | `src/sdk/misc/cfg_ipc_00010082_get_config_info_blk2.c` | ctrIpcCommandBuffer, svcSendSyncRequest |
| `func_001217b8` | `src/sdk/misc/cfg_finalize.c` | svcCloseHandle |
| `func_0012192c` | `src/sdk/snd/dsp_finalize.c` | svcCloseHandle |
| `func_00121d28` | `src/sdk/hid/hid_ipc_000a0000_get_ipc_handles.c` | ctrIpcCommandBuffer, svcSendSyncRequest |
| `func_00121da4` | `src/sdk/misc/ndm_ipc_00060040_suspend_daemons.c` | ctrIpcCommandBuffer, svcSendSyncRequest |
| `func_00121de0` | `src/sdk/misc/ndm_ipc_00140040_override_default_daemons.c` | ctrIpcCommandBuffer, svcSendSyncRequest |
| `func_00122244` | `src/sdk/srv/srv_ipc_000b0000_receive_notification.c` | ctrIpcCommandBuffer, svcSendSyncRequest |
| `func_00122a30` | `src/sdk/gx/gsp_ipc_000b0040_set_lcd_force_black.c` | ctrIpcCommandBuffer, svcSendSyncRequest |
| `func_00122a6c` | `src/sdk/gx/gsp_finalize.c` | svcCloseHandle |
| `func_0012349c` | `src/sdk/apt/apt_ipc_00440000_get_shared_font.c` | ctrGetThreadLocalStorage, svcSendSyncRequest |
| `func_001234e4` | `src/sdk/apt/apt_ipc_002c0044_jump_to_home_menu.c` | ctrGetThreadLocalStorage, svcSendSyncRequest |
| `func_00123538` | `src/sdk/apt/apt_ipc_00050040_get_applet_man_info.c` | ctrIpcCommandBuffer, svcSendSyncRequest |
| `func_00123634` | `src/sdk/apt/apt_ipc_002b0000_prepare_to_jump_to_home_menu.c` | __schedule_barrier, ctrGetThreadLocalStorage, svcSendSyncRequest |
| `func_00123664` | `src/sdk/apt/apt_ipc_00190040_prepare_to_start_system_applet.c` | __schedule_barrier, ctrGetThreadLocalStorage, svcSendSyncRequest |
| `func_0012d0b8` | `src/sdk/os/os_func_0012d0b8.c` | __vfp_status |
| `func_0012d550` | `src/sdk/misc/am_ipc_10030142_list_dlc_content_infos.c` | ctrGetThreadLocalStorage, svcSendSyncRequest |
| `func_0012d5c4` | `src/sdk/misc/am_ipc_10050084_get_dlc_title_infos.c` | ctrIpcCommandBuffer, svcSendSyncRequest |
| `func_0012d630` | `src/sdk/misc/am_ipc_100100c0_get_dlc_content_info_count.c` | ctrIpcCommandBuffer, svcSendSyncRequest |
| `func_0012e528` | `src/sdk/fs/fs_ipc_08170000_is_sdmc_detected.c` | ctrIpcCommandBuffer, svcSendSyncRequest |
| `func_0012e638` | `src/sdk/os/os_tls_slot_get.c` | ctrGetThreadLocalStorage |
| `func_0012e7b4` | `src/sdk/svc/svc_close_handle_checked.c` | svcCloseHandle |
| `func_0012e8a4` | `src/sdk/snd/dsp_set_headphone_out_a.c` | indirect wrapper over shared ARMCC __svc / CP15 / intrinsic helper |
| `func_0012ec54` | `src/sdk/misc/err_ipc_00010800_throw.c` | ctrGetThreadLocalStorage, svcSendSyncRequest |
| `func_0012f170` | `src/sdk/misc/nim_ipc_00180000_get_balance.c` | ctrGetThreadLocalStorage, svcSendSyncRequest |
| `func_0012fa24` | `src/sdk/gx/gsp_ipc_00010082_write_hw_regs.c` | ctrGetThreadLocalStorage, svcSendSyncRequest |
| `func_0012fab0` | `src/sdk/gx/gsp_ipc_00190000_save_vram_sys_area.c` | __schedule_barrier, ctrGetThreadLocalStorage, svcSendSyncRequest |
| `func_0012fda0` | `src/sdk/apt/apt_is_registered_wrapper.c` | indirect wrapper over shared ARMCC __svc / CP15 / intrinsic helper |
| `func_0012fdd0` | `src/sdk/apt/apt_cancel_parameter_wrapper.c` | indirect wrapper over shared ARMCC __svc / CP15 / intrinsic helper |
| `func_0012fe8c` | `src/sdk/apt/apt_reply_sleep_notification_complete.c` | indirect wrapper over shared ARMCC __svc / CP15 / intrinsic helper |
| `func_0012feb0` | `src/sdk/apt/apt_ipc_00420080_sleep_system.c` | __schedule_barrier, ctrGetThreadLocalStorage, svcSendSyncRequest |
| `func_0012fee8` | `src/sdk/apt/apt_ipc_00430040_notify_to_wait.c` | __schedule_barrier, ctrGetThreadLocalStorage, svcSendSyncRequest |
| `func_0012ff64` | `src/sdk/apt/apt_ipc_000b0040_inquire_notification.c` | ctrIpcCommandBuffer, svcSendSyncRequest |
| `func_0013622c` | `src/sdk/misc/ac_ipc_003e0042_is_connected.c` | ctrIpcCommandBuffer, svcSendSyncRequest |
| `func_00136278` | `src/sdk/misc/ac_ipc_00050002_get_connect_result.c` | __schedule_barrier, ctrGetThreadLocalStorage, svcSendSyncRequest |
| `func_001362b4` | `src/sdk/misc/ac_ipc_000a0000_get_last_error_code.c` | ctrIpcCommandBuffer, svcSendSyncRequest |
| `func_00136340` | `src/sdk/misc/am_ipc_10020104_find_dlc_content_infos.c` | ctrGetThreadLocalStorage, svcSendSyncRequest |
| `func_001363b4` | `src/sdk/misc/am_ipc_100900c0_is_dlc_title_in_use.c` | ctrIpcCommandBuffer, svcSendSyncRequest |
| `func_00136408` | `src/sdk/misc/am_ipc_100a0000_reload_sd_title_database.c` | ctrIpcCommandBuffer, svcSendSyncRequest |
| `func_001365f8` | `src/sdk/fs/fs_ipc_08630000_get_priority.c` | ctrIpcCommandBuffer, svcSendSyncRequest |
| `func_00136754` | `src/sdk/svc/svc_map_memory_block.c` | svcMapMemoryBlock |
| `func_001368b0` | `src/sdk/snd/dsp_set_headphone_out_b.c` | indirect wrapper over shared ARMCC __svc / CP15 / intrinsic helper |
| `func_00137070` | `src/sdk/misc/nim_ipc_001d0000_get_customer_support_code.c` | ctrIpcCommandBuffer, svcSendSyncRequest |
| `func_0013763c` | `src/sdk/gx/gsp_cmd_header_encode_a.c` | __ldrex, __strex |
| `func_0013769c` | `src/sdk/gx/gsp_cmd_header_encode_b.c` | __ldrex, __strex |
| `func_00137b48` | `src/sdk/gx/gsp_relay_header_update.c` | __ldrex, __strex |
| `func_00137bf8` | `src/sdk/gx/gsp_ipc_00170000_release_right.c` | __schedule_barrier, ctrGetThreadLocalStorage, svcSendSyncRequest |
| `func_00137c20` | `src/sdk/gx/gsp_ipc_001f0082_store_data_cache.c` | __schedule_barrier, ctrGetThreadLocalStorage, svcSendSyncRequest |
| `func_00137c5c` | `src/sdk/gx/gsp_ipc_001a0000_restore_vram_sys_area.c` | __schedule_barrier, ctrGetThreadLocalStorage, svcSendSyncRequest |
| `func_00137cd4` | `src/sdk/gx/gsp_ipc_00140000_unregister_interrupt_relay_queue.c` | __schedule_barrier, ctrGetThreadLocalStorage, svcSendSyncRequest |
| `func_001380c8` | `src/sdk/apt/apt_ipc_000f0100_cancel_parameter.c` | ctrIpcCommandBuffer, svcSendSyncRequest |
| `func_0013823c` | `src/sdk/apt/apt_ipc_00160040_preload_library_applet.c` | __schedule_barrier, ctrGetThreadLocalStorage, svcSendSyncRequest |
| `func_00138274` | `src/sdk/apt/apt_ipc_00400042_send_capture_buffer_info.c` | ctrIpcCommandBuffer, svcSendSyncRequest |
| `func_001382c0` | `src/sdk/apt/apt_ipc_003f0040_reply_sleep_notification_complete.c` | __schedule_barrier, ctrGetThreadLocalStorage, svcSendSyncRequest |
| `func_001382f8` | `src/sdk/misc/cam_ipc_003c0000_get_sleep_camera.c` | ctrIpcCommandBuffer, svcSendSyncRequest |
| `func_00138334` | `src/sdk/misc/cam_ipc_003d0040_set_sleep_camera.c` | ctrIpcCommandBuffer, svcSendSyncRequest |
| `func_00138370` | `src/sdk/misc/cam_ipc_003b0000_get_activated_camera.c` | ctrIpcCommandBuffer, svcSendSyncRequest |
| `func_001383ac` | `src/sdk/misc/cam_ipc_00130040_activate.c` | ctrIpcCommandBuffer, svcSendSyncRequest |
| `func_0013e318` | `src/sdk/misc/ac_ipc_00270002_get_infra_priority.c` | ctrIpcCommandBuffer, svcSendSyncRequest |
| `func_0013e734` | `src/sdk/misc/cfg_ipc_00020000_secure_info_get_region.c` | ctrIpcCommandBuffer, svcSendSyncRequest |
| `func_0013e770` | `src/sdk/snd/dsp_ipc_001100c2_load_component.c` | ctrGetThreadLocalStorage, svcSendSyncRequest |
| `func_0013e7d4` | `src/sdk/misc/ndm_ipc_00020002_leave_exclusive_state.c` | ctrIpcCommandBuffer, svcSendSyncRequest |
| `func_0013e810` | `src/sdk/snd/ndsp_on_dsp_interrupt.c` | ctrDataSynchronizationBarrier |
| `func_0013e9d8` | `src/sdk/snd/ndsp_on_dsp_awake.c` | ctrDataSynchronizationBarrier |
| `func_0013ed08` | `src/sdk/gx/gsp_ipc_00080082_flush_data_cache.c` | ctrIpcCommandBuffer, svcSendSyncRequest |
| `func_00140fcc` | `src/sdk/crt/crt_user_perthread_libspace.c` | ctrGetThreadLocalStorage |
| `func_00142604` | `src/sdk/snd/dsp_ipc_00130082_flush_data_cache.c` | ctrIpcCommandBuffer, svcSendSyncRequest |
| `func_00142644` | `src/sdk/misc/ndm_ipc_00010042_enter_exclusive_state.c` | ctrIpcCommandBuffer, svcSendSyncRequest |
| `func_001426a8` | `src/sdk/misc/nim_ipc_00030042_set_application_id.c` | __schedule_barrier, ctrGetThreadLocalStorage, svcSendSyncRequest |
| `func_00142718` | `src/sdk/misc/nim_ipc_00040042_set_tin.c` | __schedule_barrier, ctrGetThreadLocalStorage, svcSendSyncRequest |
| `func_00142a2c` | `src/sdk/gx/gsp_ipc_000c0000_trigger_cmd_req_queue.c` | __schedule_barrier, ctrGetThreadLocalStorage, svcSendSyncRequest |
| `func_00142fd0` | `src/sdk/apt/apt_ipc_001e0084_start_library_applet.c` | ctrIpcCommandBuffer, svcSendSyncRequest |
| `func_00143020` | `src/sdk/apt/apt_ipc_00180040_prepare_to_start_library_applet.c` | __schedule_barrier, ctrGetThreadLocalStorage, svcSendSyncRequest |
| `func_00143ac8` | `src/nw4c/snd/snd_worker_thread_dtor.c` | svcCloseHandle |
| `func_00145fcc` | `src/sdk/snd/dsp_ipc_00150082_register_interrupt_events.c` | __schedule_barrier, ctrGetThreadLocalStorage, svcSendSyncRequest |
| `func_001480d4` | `src/sdk/snd/dsp_ipc_00020040_recv_data_is_ready.c` | ctrIpcCommandBuffer, svcSendSyncRequest |
| `func_00148150` | `src/sdk/snd/dsp_ipc_000d0082_write_process_pipe.c` | ctrIpcCommandBuffer, svcSendSyncRequest |
| `func_00148198` | `src/sdk/snd/dsp_ipc_00160000_get_semaphore_event_handle.c` | ctrIpcCommandBuffer, svcSendSyncRequest |
| `func_001481cc` | `src/sdk/snd/dsp_ipc_00010040_recv_data.c` | ctrIpcCommandBuffer, svcSendSyncRequest |
| `func_0014af70` | `src/sdk/snd/dsp_ipc_000c0040_convert_dsp_dram_addr.c` | ctrGetThreadLocalStorage, svcSendSyncRequest |
| `func_0014d298` | `src/nw4c/snd/snd_stream_manager_drain_queue.c` | ctrDataMemoryBarrier |
| `func_0014e078` | `src/sdk/snd/ndsp_worker_thread_step.c` | ctrDataSynchronizationBarrier |
| `func_0016bd7c` | `src/sdk/fs/fs_file_session_require_handle.c` | indirect wrapper over shared ARMCC __svc / CP15 / intrinsic helper |
| `func_001811b8` | `src/engine/archive/archive_queue_wait_idle.c` | svcSleepThread |
| `func_00182198` | `src/sdk/svc/svc_unmap_and_close_memory_block.c` | svcCloseHandle, svcUnmapMemoryBlock |
| `func_00185120` | `src/sdk/fs/fs_ipc_080e0080_close_archive.c` | ctrGetThreadLocalStorage, svcSendSyncRequest |
| `func_001863fc` | `src/sdk/snd/dsp_ipc_00120000_unload_component.c` | ctrGetThreadLocalStorage, svcSendSyncRequest |
| `func_0018f068` | `src/sdk/apt/apt_ipc_00090040_is_registered.c` | ctrGetThreadLocalStorage, svcSendSyncRequest |
| `func_0018f6c8` | `src/sdk/svc/svc_unmap_memory_block_checked.c` | svcCloseHandle, svcUnmapMemoryBlock |
| `func_00191d34` | `src/sdk/apt/apt_toggle_gsp_right.c` | indirect wrapper over shared ARMCC __svc / CP15 / intrinsic helper |
| `func_001923d4` | `src/sdk/apt/apt_reply_sleep_query.c` | indirect wrapper over shared ARMCC __svc / CP15 / intrinsic helper |
| `func_00192bd8` | `src/sdk/os/os_mutex_lock.c` | ctrGetThreadLocalStorage |
| `func_0019ec64` | `src/sdk/apt/apt_notify_to_wait.c` | indirect wrapper over shared ARMCC __svc / CP15 / intrinsic helper |
| `func_0019ecf8` | `src/sdk/svc/svc_wait_apt_lock_handle.c` | svcWaitSynchronization1 |
| `func_001c4558` | `src/sdk/misc/err_throw_not_implemented.c` | indirect wrapper over shared ARMCC __svc / CP15 / intrinsic helper |
| `func_001c4f80` | `src/sdk/fs/fs_file_ipc_08080000_close.c` | ctrGetThreadLocalStorage, svcSendSyncRequest |
| `func_001c500c` | `src/sdk/fs/fs_file_ipc_08040000_get_size.c` | ctrIpcCommandBuffer, svcSendSyncRequest |
| `func_001c5044` | `src/sdk/fs/fs_file_ipc_08050080_set_size.c` | ctrIpcCommandBuffer, svcSendSyncRequest |
| `func_001c51a4` | `src/sdk/os/os_mapped_memory_block_dtor.c` | svcCloseHandle |
| `func_001c526c` | `src/sdk/apt/apt_handle_owner_dtor.c` | svcCloseHandle |
| `func_001c5294` | `src/sdk/apt/apt_lock_handle_dtor.c` | svcCloseHandle |
| `func_001c5738` | `src/sdk/os/os_kernel_handle_dtor.c` | svcCloseHandle |
| `func_001d007c` | `src/nw4c/snd/snd_func_001d007c.c` | indirect wrapper over shared ARMCC __svc / CP15 / intrinsic helper |
| `func_001d4410` | `src/nw4c/snd/snd_func_001d4410.c` | indirect wrapper over shared ARMCC __svc / CP15 / intrinsic helper |

## 2. Linker `inline_nop` Rewrites (`armlink5-inline-branchnop-v6`)

The following **14** review-required functions contain **19**
`inline_nop` call sites (plus `branchnop` tail/call rewrites with no callee ambiguity). Each `inline_nop` site proves only that
the original callee was a return-only function; the chosen callee identity is `[INFERENCE]` and is annotated in source comments
(verbatim from finalized seq-16 base). All `14` rows are `QUALIFIED`. Zero `removed_callee` (`R1`) or `L1` rebindings occur
inside the `1651` moved units.

| Function | Source | `inline_nop` sites |
|---|---|---:|
| `func_0010dd58` | `src/engine/layout/layout_init_allocator_and_drawer.c` | 1 |
| `func_00124a20` | `src/nw4c/snd/snd_SoundSystem_Finalize.c` | 1 |
| `func_0013db40` | `src/engine/system/engine_start_main_loop_step.c` | 1 |
| `func_00141944` | `src/engine/system/startup_command_pool_init.c` | 2 |
| `func_0014db18` | `src/hwr/hwr_init_candidate_workspace.c` | 1 |
| `func_001533e0` | `src/nw4c/snd/snd_prefetch_helper_001533e0.c` | 1 |
| `func_00176e24` | `src/engine/scene/scene_release_components.c` | 2 |
| `func_0017e7c4` | `src/nw4c/snd/snd_DisposeCallbackManager_GetInstance.c` | 1 |
| `func_00185cc0` | `src/nw4c/snd/snd_ChannelManager_GetInstance.c` | 1 |
| `func_00194504` | `src/nw4c/gfx/gfx_func_00194504.c` | 1 |
| `func_00195168` | `src/engine/system/engine_init_subsystems.c` | 1 |
| `func_001d1c10` | `src/nw4c/snd/snd_SoundArchivePlayer_SequenceNoteOnCallback_NoteOn.c` | 2 |
| `func_001e8810` | `src/engine/layout/layout_resource_runtime_001e8810.c` | 3 |
| `func_00216670` | `src/nw4c/lyt/lyt_func_00216670.c` | 1 |

## 3. Code-Generation-Shaped Counted Loops (Verbatim from Seq-16 Base)

The following **17** review-required functions retain empty counted loops / counter-return shapes carried verbatim
from finalized seq-16 to preserve ARMCC register/branch code generation (replacing each with straight-line C changes emitted
code); their review rows are `QUALIFIED`:

| Function | Source | Note |
|---|---|---|
| `func_0015eb90` | `src/game/unsorted/scene_component_slot54_tick.c` | Empty counted loop / counter-return preserves ARMCC codegen shape (verbatim from accepted seq-16 base). |
| `func_001acc1c` | `src/game/common/mascot_widget_tick.c` | Empty counted loop / counter-return preserves ARMCC codegen shape (verbatim from accepted seq-16 base). |
| `func_001acebc` | `src/game/unsorted/scene_component_slot74_tick.c` | Empty counted loop / counter-return preserves ARMCC codegen shape (verbatim from accepted seq-16 base). |
| `func_001ad134` | `src/game/common/objects_widget_tick.c` | Empty counted loop / counter-return preserves ARMCC codegen shape (verbatim from accepted seq-16 base). |
| `func_001adff8` | `src/game/record/record_radar_panel_tick.c` | Empty counted loop / counter-return preserves ARMCC codegen shape (verbatim from accepted seq-16 base). |
| `func_001af244` | `src/game/record/record_mountain_tick.c` | Empty counted loop / counter-return preserves ARMCC codegen shape (verbatim from accepted seq-16 base). |
| `func_001b4718` | `src/game/common/windows_widget_tick.c` | Empty counted loop / counter-return preserves ARMCC codegen shape (verbatim from accepted seq-16 base). |
| `func_001b6b88` | `src/game/common/headers_widget_tick.c` | Empty counted loop / counter-return preserves ARMCC codegen shape (verbatim from accepted seq-16 base). |
| `func_001b7c88` | `src/game/question/question_ui_tick.c` | Empty counted loop / counter-return preserves ARMCC codegen shape (verbatim from accepted seq-16 base). |
| `func_001c1080` | `src/game/exam/exam_result_icons_tick.c` | Empty counted loop / counter-return preserves ARMCC codegen shape (verbatim from accepted seq-16 base). |
| `func_001c32e0` | `src/game/user/user_select_top_count.c` | Empty counted loop / counter-return preserves ARMCC codegen shape (verbatim from accepted seq-16 base). |
| `func_001c3748` | `src/game/user/user_select_bottom_count.c` | Empty counted loop / counter-return preserves ARMCC codegen shape (verbatim from accepted seq-16 base). |
| `func_001c3974` | `src/game/user/user_setup_top_count.c` | Empty counted loop / counter-return preserves ARMCC codegen shape (verbatim from accepted seq-16 base). |
| `func_001c3d00` | `src/game/user/user_grade_badges_count.c` | Empty counted loop / counter-return preserves ARMCC codegen shape (verbatim from accepted seq-16 base). |
| `func_001c4408` | `src/game/user/user_setup_bottom_count.c` | Empty counted loop / counter-return preserves ARMCC codegen shape (verbatim from accepted seq-16 base). |
| `func_001eaaac` | `src/game/common/numeric_digits_tick.c` | Empty counted loop / counter-return preserves ARMCC codegen shape (verbatim from accepted seq-16 base). |
| `func_001eaf70` | `src/game/common/style_owner_tick.c` | Empty counted loop / counter-return preserves ARMCC codegen shape (verbatim from accepted seq-16 base). |

## 4. Compiler Profiles, Runtime Helpers & Out-of-Scope Pre-Existing Items

- `235` moved units use non-`game` compiler profiles (`sdk` / `middleware`), ALL located in third-party library
  directories (`src/sdk/`, `src/nw4c/`, or PUX HWR 2.0.1 core `src/hwr/hwr_*.c`). Zero non-`game`-profiled units remain under
  `src/game/`, `src/engine/`, or `src/hwr/bridge/`. Subsystem directory placement is organisational `[INFERENCE]` naming; compiler
  profile selection is preserved verbatim from finalized seq-16 `config/matches.json`.
- Compiler-generated runtime helper `__ARM_common_memset4_5` emitted in `src/game/common/category_config_finalize.c` is classified
  `runtime` and is not credited as C.
- Container-of inverse offset in `src/sdk/os/os_mapped_memory_block_dtor.c` (`func_001c51a4`, `[INFERENCE]`) starts from a real
  member of the supplied `MappedMemoryBlock` (verbatim from finalized seq-16 base).
- Pre-existing unchanged units from seq-16 (`767` C++ units unchecked by `interfaces.py`, `57` untouched base functions with `97`
  pre-existing `argcheck` candidates under the checkpoint's rewrite receipt / `58` under all-receipts default, and `1` unchanged
  `L1` literal-pool unit) are outside this checkpoint's diff and remain byte-identical to finalized seq-16 (`8ace9d177`).
- Pre-existing source/contract items withdrawn during `r002-rehome-c-clean` review (`func_001dbaac`, `func_001dc844`,
  `func_001791e0`, `func_001eb694`, `func_00186598`, `func_00178f5c`, plus 24 non-`game`-profiled `src/{game,engine,hwr/bridge}/`
  units) remain at their finalized seq-16 paths and are queued for dedicated remediation.
