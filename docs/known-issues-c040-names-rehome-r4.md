# Known Issues — `c040-names-rehome-r4`

## Scope & Summary

`c040-names-rehome-r4` replaces `c040-names-rehome-r3` (staged as `524597c38`; blind reviews `claude-c040r3-a` and `claude-c040r3-b` both FAIL,
only on project names given to NintendoWare or CTR-SDK library internals; reverted by `47c2d6593`). It keeps r3's byte-identical rehomes
and names except the `26` names dropped here and the `10` moves undone with them. It is built on main `47c2d6593` and composed and gated over
`config/matches.json` (seq 35, `c041-drift-wave`: `3,191` functions / `435,172 B`) plus this candidate, under the models
**`armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`**. Answers to each r3 finding and the full r4 drop list are in
[Revisions from c040-r3](#revisions-from-c040-r3); the check that produced the drops is the
[Library-Internal Sweep](#library-internal-sweep-nintendoware-and-ctr-sdk). Answers to the r2 and c040 findings are carried in
[Revisions from c040-r2](#revisions-from-c040-r2) and [Revisions from c040](#revisions-from-c040-first-review-round), marked where r4 changes them.

- **`0`** new functions; credited totals stay **`3,191 / 4,545`** functions and **`435,172 / 1,120,082 B`**. No source
  text, header, profile or author changes.
- **`120`** moves of accepted units (**`125`** functions, **`13,912 B`**): git renames with identical text
  from legacy folders into `src/{engine,game,sdk}/<area>/` and `src/hwr/bridge/`, including `7` accepted units renamed or re-homed because a
  name on them was renamed here. Each unit keeps every ledger field except `source` and `reason`. Every moved unit re-MATCHes at its new path.
  c040 moved `142` units; `29` whose only name is dropped stay at their accepted paths (`19` from r2/r3 and `10` undone here).
- **`config/names.json`: `+315`** `[INFERENCE]` names (kind `function`, all credited): `170` keep their c040 spelling,
  `145` are renamed from c040 and `59` are dropped (`57` of them NintendoWare or CTR-SDK library internals, or functions in their
  code paths that are not clearly game logic, held for exact upstream names). **`6` accepted names are renamed** so that each receiver type
  has one prefix (old names removed, no alias kept). `7` other accepted entries change only in their evidence text: `6` cite a moved path,
  `1` cites a renamed name. The longer behaviour statements are in `docs/names/c040-evidence.md`. No definition or declaration changes.
- **Headers:** none changed. No `include/nw/...` header, `src/nw4c` or `src/models` unit is touched.
- **Projected readability** (`tools/readability_report.py`, composed ledger): semantic names for creditable
  functions `1,521` -> **`1,836 / 4,545`** (`33.47%` -> `40.40%`); within credited matches `1,235 / 3,191` ->
  **`1,550 / 3,191`** (`38.70%` -> `48.57%`).

**Review footprint: `125` moved function rows** (no new, revised or reopened function; no header change, so no R1
caller is reopened) plus `315` new and `6` renamed name entries.

## Revisions from c040-r3

Finding ids are the review records `accept/c040-names-rehome-r3/reviews/claude-c040r3-a.json` (r3 a-, FAIL: blockers F01-F02, minor
F03, notes F04-F11) and `claude-c040r3-b.json` (r3 b-, FAIL: blockers F01-F03, major F04, minor F05, notes F06-F12). Both failed only on
library internals; bytes, moves, ledger, argcheck and the game names held. r4 drops every name either reviewer called certain, probable or
possible library code, then repeats the sweep with the reviewers' signals added and drops every further name that touches NintendoWare or
CTR-SDK code and is not clearly game logic. The rule applied: NintendoWare (`nw::`) and CTR-SDK (`nn::`, `fnd`, `fs`, `am`, `gx`, the demo
library, math header inlines) internals get no project names and are not moved into `src/engine` or `src/game`; when in doubt the name is
dropped and the unit stays where it was.

**Reviewer a (`claude-c040r3-a`)**

- **r3 a-F01 (blocker):** `ServiceStartupState_InitResult` (`func_0020e32c`) is dropped and its unit is back at
  `src/checkpoint10/func_0020e32c.cpp`. The r4 sweep now follows every global a name touches into the functions that receive it as an
  argument (the gap the reviewer found: `bss_0049f000` reaches `src/sdk/fs/fs_aoc_*` only as a pointer argument).
- **r3 a-F02 (blocker):** `HeapArena_Finalize` (`func_0019dd28`) is dropped and its unit is back at `src/wave17/func_0019dd28.cpp`. A game
  caller no longer counts as evidence of game ownership.
- **r3 a-F03 (minor):** `Matrix34_GetIdentity` (`func_00193620`) is dropped and the unit is back at `src/wave9/func_00193620.c` (a move into
  `src/sdk/math/` would leave a project-style file name on it); held for the native `nn::math` name.
- **r3 a-F04 (note):** the file-name rule in [Moves](#moves-120-units-125-functions) now states the case: a unit is renamed when its accepted file name spells a
  removed accepted name or that name's prefix. `func_0016fa08`'s accepted file `src/game/user/user_settings_get_writing_mode.c` spells
  `UserSettings_`, the removed prefix of its setter's accepted name `UserSettings_SetWritingMode`, so it becomes
  `user_save_get_writing_mode.c` beside `user_save_set_writing_mode.c`.
- **r3 a-F05 (note):** `W11jVisualOwner_LayoutNodeRow` (`0x1ea6d8`) now states that it does nothing unless `formats[index].kind` is `0`;
  `TopBgPanel_Dtor` (`0x15eba4`) now states that each slot is freed through `Engine_DeleteWrapper` and `slots[index]` is nulled (in
  `config/names.json` and the appendix). `RenderResourceGroup_Initialize` (`0x19b988`) is dropped (r3 b-F06(b)), so its statement goes.
- **r3 a-F06 (note):** the r1 and r2 answers the reviewer re-checked are unchanged except where r4 drops a name; those bullets in
  [Revisions from c040-r2](#revisions-from-c040-r2) and [Revisions from c040](#revisions-from-c040-first-review-round) now say so.
- **r3 a-F07 (note):** the mechanical checks are repeated on the r4 tree ([Packager Gates](#packager-gates-pre-prepare-toolsacceptpy-not-run)):
  `120` git renames with identical blobs, `125` move rows (`13,912 B`), composed ledger equal to seq 35 apart from the
  `source`/`reason` of the moved units, `0` interface disagreements or policy findings.
- **r3 a-F08 (note):** argcheck re-run on the r4 ledger: the same `3,191` functions, `58` flagged, `100`
  issues, `640` notes; every record equals r3's once the undone path `src/checkpoint11/fatal_header.c` is mapped
  ([Caller-Contract Audit](#caller-contract-audit-toolsargcheckpy)).
- **r3 a-F09 (note):** the ARMCC inventory is re-derived over the `120` r4 destinations: `20` units / `22` functions. `func_0020e32c`
  (the reviewer's failed row), `func_0010dd88`, `func_001b7308` and `func_001bba58` leave it with their undone moves.
- **r3 a-F10 (note):** both names counted wrong (F01, F02) and the borderline one (F03) are dropped; F05 is fixed.
- **r3 a-F11 (note):** the inherited header bodies (`include/game/service_runtime.h`, `include/game/exp_heap.h`,
  `include/game/sound.h`, `include/game/selection_collections.h`) stay; no header changes here. The two flagged names the reviewer
  did not investigate are dropped: `RuntimeFinalizer_Ctor` (r3 b-F01) and `Renderer_End` (r4 sweep).

**Reviewer b (`claude-c040r3-b`)**

- **r3 b-F01 (blocker):** `RuntimeFinalizer_Ctor` (`func_00216130`) is dropped; the unit was never moved (`src/wave15/func_00216130.cpp`).
- **r3 b-F02 (blocker):** as r3 a-F02.
- **r3 b-F03 (blocker):** as r3 a-F01.
- **r3 b-F04 (major):** `FileHandle_Release` (`func_00194d58`) and `ReadResultState_Init` (`func_001950ec`) are dropped; neither unit was
  moved here (`src/wave17/func_00194d58.cpp`; `src/engine/system/sys_func_001950ec.c` is its path from an earlier checkpoint).
- **r3 b-F05 (minor):** as r3 a-F03.
- **r3 b-F06 (note):** (a) `PackageView_GetFilePathLength`, `SizedBufferHandle_GetSize` and `AttributeCursor_GetRecordChildCount` are
  dropped: game ownership could not be shown (their callers are AddOnContent worker code, their neighbours `src/sdk/fs` and `src/sdk2` units).
  (b) `RenderResourceGroup_Initialize` and `RenderResourceGroup_Dtor` are dropped (CTR-SDK demo `DisplayBuffers` shape). (c)
  `Layout_SetParameterColorRgba` is dropped too (r4 sweep). The `LayoutParameterBase` header body is inherited and unchanged.
- **r3 b-F07 (note):** the two answers the reviewer found cosmetic are now drops: r2 a-F05 (`func_0020e32c`) and the r2 b-F04
  `RuntimeFinalizer` item (`func_00216130`).
- **r3 b-F08 (note):** the mechanical checks are repeated on the r4 tree (see r3 a-F07).
- **r3 b-F09 (note):** destinations are unchanged for the units still moved; the two singleton-prefix exceptions the reviewer named
  (`func_0019dd28`, `func_0020e32c`) are no longer moved.
- **r3 b-F10 (note):** argcheck as r3 a-F08.
- **r3 b-F11 (note):** ARMCC extensions as r3 a-F09.
- **r3 b-F12 (note):** every signal the reviewer used is part of the r4 sweep (installed vtables and the classes of their slots, NW-typed
  callees, receiver types shared with `src/sdk*`/`src/nw4c` units, literal-loaded globals shared with SDK units followed through argument
  passing, upstream reachability through unnamed callers); see the next section.

**r4 drop list (`26`).** `11` names the r3 reviewers identified: `AttributeCursor_GetRecordChildCount` (`0x1267f4`), `RenderResourceGroup_Dtor` (`0x16cb6c`), `PackageView_GetFilePathLength` (`0x193120`), `SizedBufferHandle_GetSize` (`0x1932d8`), `Matrix34_GetIdentity` (`0x193620`), `FileHandle_Release` (`0x194d58`), `ReadResultState_Init` (`0x1950ec`), `RenderResourceGroup_Initialize` (`0x19b988`), `HeapArena_Finalize` (`0x19dd28`), `ServiceStartupState_InitResult` (`0x20e32c`), `RuntimeFinalizer_Ctor` (`0x216130`). `15` more from the r4 sweep: `Viewport_BindTargetWithFullViewport` (`0x10d644`), `RendererState_Init` (`0x10dd88`), `ShaderResource_SetupByKind` (`0x10de68`), `ShaderConfiguration_SetupProgram` (`0x116f40`), `ShaderConfiguration_Release` (`0x1175f4`), `ShaderConfiguration_Dtor` (`0x117684`), `OwnerIdentifierRegistry_Remove` (`0x11774c`), `Layout_SetParameterColorRgba` (`0x17a518`), `VramAllocator_AllocateSlot` (`0x18d280`), `Renderer_End` (`0x18d894`), `CTR_ERR_ThrowFatalResult` (`0x192afc`), `Mem_ZeroBytes` (`0x19df08`), `IdentifierRegistry_Remove` (`0x19f518`), `JoinedHandleOwner14_Dtor` (`0x1b7308`), `JoinedHandleOwner18_Dtor` (`0x1bba58`).
The one-line reason for each is in [Names dropped](#names-dropped-59) (rows marked `r3 a-`/`r3 b-` or `r4 sweep`). Moves undone (`10`), each
back at its accepted path and re-MATCHed there: `src/checkpoint10/func_0010d644.cpp`, `src/checkpoint10/func_0010dd88.cpp`, `src/checkpoint10/func_0020e32c.cpp`, `src/checkpoint11/fatal_header.c`, `src/checkpoint11/func_00117684.cpp`, `src/large/func_0010de68.c`, `src/retries/func_001b7308.cpp`, `src/retries/func_001bba58.cpp`, `src/wave17/func_0019dd28.cpp`, `src/wave9/func_00193620.c`.

## Library-Internal Sweep (NintendoWare and CTR-SDK)

r3 checked every r2 name with six signals (address neighbours, upstream reachability, vtable cells, shared globals, forwarders and evidence
text, reading). Both r3 reviews found names the sweep missed because their neighbours were unnamed, their callers were game code, they
installed rather than occupied a vtable, or a shared global reached SDK code only as a pointer argument. r4 re-ran the sweep over all
`347` r3 names (`341` new and `6` renamed accepted) with its own graph of the image (direct calls, tail branches, literal-pool loads of
function addresses, data cells holding function addresses, literal-loaded globals and their users) and these signals:

1. **Neighbours:** catalogue functions within ten entries that are NintendoWare- or SDK-named or defined in `src/sdk*` / `src/nw4c`.
2. **Callers and upstream:** callers and literal-pool references, followed upwards through unnamed callers to named or library roots.
3. **Callees:** NintendoWare/SDK callees, and unnamed callees whose own callers or callees are all library code.
4. **Globals:** every literal-loaded global the body touches, every other function that loads it, and what those functions call: a
   global is flagged when another user is a library unit, or when its other users are unnamed and call `src/sdk*` / `src/nw4c` code
   (the check that catches `bss_0049f000` of r3 a-F01: its six other users are unnamed and call `src/sdk/fs` units).
5. **Vtables:** cells that hold the function's address and their neighbours, and vtables the body installs (their slots and whether they lie in
   the NintendoWare vtable range `0x223D34`-`0x224E70` of `docs/SUBSYSTEMS.md`).
6. **Receiver type:** the header that declares the first parameter's type, whether `docs/subsystems/ctr-sdk.md` lists that header, and
   whether `src/sdk*` / `src/nw4c` units use the type.
7. **Reading:** the source, callers, callees and image context of every function a signal flagged (`74` of `347`), plus every
   `src/engine/` name.

A flagged name stays only when the body is clearly game logic: it works on a game global or game type whose other users are game code. The
`26` drops are listed in [Revisions from c040-r3](#revisions-from-c040-r3) and [Names dropped](#names-dropped-59). Every one of the `74` flagged names that
stays is in this table, with a few unflagged `src/engine/` names read beside them:

| Names | Signal | Why they stay |
| --- | --- | --- |
| `CTR_DSP_RecvDataIsReady`, `_WriteProcessPipe`, `_SetSemaphoreMask`, `_GetSemaphoreEventHandle`, `_RecvData`, `_SetSemaphore`, `_ConvertProcessAddressFromDspDram`, `CTR_FS_IsSdmcDetected` | SDK units (`src/sdk/snd/`, `src/sdk/fs/`) | not project names: each is a service wrapper whose whole body is the session check or lookup (and, for the FS one, the fatal report) around the one IPC command it is named after, in the accepted `CTR_<MODULE>_<Command>` convention of `CTR_DSP_Finalize`, `CTR_DSP_IsComponentLoaded` (`nn::dsp::CTR::Finalize`, `IsComponentLoaded`) and `CTR_FS_FormatSaveData`; homed under `src/sdk/`. `CTR_ERR_ThrowFatalResult`, which names no command, is dropped |
| `Engine_InstallSuspendModeCallbacks`, `Engine_InstallMainModeCallbacks`, `AppControl_TickSuspendCountdown`, `StartupCommandPool_ConditionalInit`, `Notification_Post`, `DisplayQueue_EnableCounter` | SDK neighbours (`CTR_SVC_*`, `CTR_OS_*`, `src/sdk/crt`, `src/sdk/apt`) | they work on game globals whose other users are the accepted game engine (`AppControl_*`, `TaskScheduler_*`, `AppBootInit`, `AppMainUpdate`, `SaveRequest_Update`, `DisplayQueue_*`) |
| `AllocationRecordTable_AllocateRecords`, `_FreeRecords`, `ResourceEventPool_Destroy`, `RendererShutdownState_Cleanup` (global signal); read with them: `AllocationRecordTable_FreeRecordsOnExit`, `TaggedBufferState_FreeRecords`, `_FreeRecordsOnExit`, `GraphicsResources_Init`, `_CreateResources`, `_FreeBuffer`, `DisplayLayer_InitPool` | SDK neighbours; for `RendererShutdownState_Cleanup`, unnamed users of `bss_0049d93c` that drive NintendoWare drawers | game globals set up and torn down by `nnMain` (directly or through `func_00104a28`), `Engine_EnterMainMode` / `_EnterSuspendMode` and `Engine_TeardownPools`, freed through the game's `HeapManager_Free` and `Engine_DeleteWrapper`. `bss_0049d93c` is set up by `func_00104b48`, which `nnMain` calls and which loads its shader through the game archive (`Archive_ReadFileSync`); `RendererShutdownState_Cleanup` is the matching step of `nnMain`'s exit sequence |
| `Display_SetTexCoords`, `Display_SetBindingTextureMode3`, `_SetBindingTextureMode2AndUnbind`, `_SetBindingSpeed`, `_AttachToLayer`, `DisplayObjectList_Clear`, `WidgetSlot_SetPositionXY`, `WidgetSlot_ApplyCountLayout`, `Layout_CreateFormattedText`, `TextFormatContainer_SetFormattedText` | NintendoWare or SDK neighbours (`nw::lyt::Picture`, `nw::lyt::Layout`, `nw::snd`, `src/sdk/snd`); SDK allocator callees | the receiver is the game's display wrapper (`BoundDisplayObject`, `DisplayObjectList`, `WidgetSlot **`, `TextFormatContainer`) or a game resource entry; where they reach NintendoWare it is through an accessor on a pane the game object holds; all callers are game code |
| `RecordScene_SetLayerState`, `UserSetupScene_ApplyActionList`, `UserSetupScene_ReleaseBottomResources`, `AbilityDetourScene_RefreshModeDisplay`, `TrainingScene_SelectDisplayForKind`, `IdiomDictionaryScene_UpdateOptionsMenu`, `IdiomDictionaryScene_UpdatePagedSelectionStates` | one NintendoWare or SDK neighbour | scene code on game scene types; every caller and callee is game code |
| `SaveFsWorker_SeekAndWriteChunk`, `QuestionBank_*` (`4`), `MenuCalendar_IsLeapYearBool`, `Hwr_ScoreBucketStrokeSplit` | SDK neighbours | the game save worker's helper (only caller `SaveFsWorker_WriteItem`), the game category table `bss_00290120`, the calendar, and the PUX HWR library (`src/hwr/`, not NintendoWare or CTR-SDK) |
| `ProgressPanel_ReleaseResources`, `AnimationState_ReleaseResources`, `TransitionController_ReleaseResources`, `RadarWidget_InitChartBuffers` | SDK callees (`CTR_FND_DefaultAlloc`/`Free`, GL buffer calls) | game components that release their game resource events and descriptor tables, or create the radar chart's buffers |
| `MenuCalendar_InitNameTables`, `QuestionScrollbar_InitNameTables`, `UserSelectScene_InitNameTables`, `WindowMotion_InitDescriptorTables` | SDK or NintendoWare static initializers as neighbours | they fill game descriptor tables with game layout names (`Mnu_Cal_*`, `Qst_Scb_*`, `Cmn_Num_Lv_*`, `Cmn_Win_*`) |

Names that stay and whose classification a native-name pass may still revisit are listed under [Known naming limits](#known-naming-limits).

## Revisions from c040-r2

Finding ids are the review records `accept/c040-names-rehome-r2/reviews/claude-c040r2-a.json` (r2 a-, PASS_WITH_QUALIFICATIONS: minor
F01-F03, notes F04-F13) and `claude-c040r2-b.json` (r2 b-, FAIL: blocker F01, minor F02-F04, notes F05-F12). Ids of the earlier c040
reviews carry `c040` in front. Carried from r3; where r4 changes an answer the bullet says so (r4 answers are in
[Revisions from c040-r3](#revisions-from-c040-r3)).

**Reviewer a (`claude-c040r2-a`)**

- **r2 a-F01 (minor, appendix):** the `DictionaryControl_SetSlotActive` statement in `docs/names/c040-evidence.md` now reads
  `type 3 calls Display_UpdateSlotFlag, type 5 calls Display_SetLinkActive and type 6 calls Display_SetPaneVisible`, as
  `set_object_active` dispatches (`func_00195a08`, `func_0015e948`, `func_001826fc`). Every type -> handler statement was then
  compared by script with the `case` labels of its source: the `12` evidence strings in `config/names.json` that spell a mapping
  and all `36` handler mentions in the appendix agree; no other mismatch.
- **r2 a-F02 (minor):** the five accepted units whose names were renamed are renamed and re-homed (git renames, text unchanged) under the
  destination rule with counts taken after this checkpoint: `src/engine/input/touch_group_enable_reset.c` ->
  `src/engine/layout/w6_list_controller_enable_preserve_selected_and_reset_items.c` and `touch_group_is_active.c` ->
  `src/engine/layout/w6_list_controller_is_list_moving.c` (`W6ListController_` has `22` units in `src/engine/layout/`);
  `src/engine/layout/widget_controller_set_slot_active.c` -> `src/game/common/character_panel_set_slot_active.c`
  (`CharacterPanel_`: `9` units in `src/game/common/`, `7` in `src/game/question/`);
  `widget_controller_destroy.c` -> `src/game/common/top_bg_panel_dtor.c` (the other two `TopBgPanel_` units are there);
  `src/engine/layout/text_table_get_entry.c` -> `src/game/question/menu_item_get_table0_entry.c` (`MenuItem_`: `6` units, all
  there). None of the five files spells a removed accepted name any more. Accepted units that only gained a new name
  stay where they are (their file names are earlier accepted paths, for example the `animation_owner_*` files of `W6ListController_` names).
- **r2 a-F03 (minor):** getter and setter of the active user save's writing mode share prefix and noun:
  `UserSave_GetMode` -> `UserSave_GetWritingMode` and the accepted `UserSettings_SetWritingMode` -> `UserSave_SetWritingMode`
  (`func_0016fa08`, `func_0016fca0`; units `src/game/user/user_save_get_writing_mode.c` and `user_save_set_writing_mode.c`). The
  one caller clause that cites the setter (`DrawingInput_GetInstance`) follows. Its `UserSave_` prefix agrees with the `24` units named
  `UserSave_` in `src/game/user/`.
- **r2 a-F04 (note):** one rule now covers a function that ignores its receiver argument: the prefix is that of the record, global or
  table whose data the body works on, and the receiver's family is kept only when the body works on no data of another owner.
  `W6ListController_ResetTransformEntry` zeroes the transform entry that `func_00174454` returns from the active user save, so it is
  `UserSave_ResetTransformEntry` (also r2 b-F03). The other ignored-receiver names follow the same rule:
  `TextChoices_GetEntryByCategoryAndKind` (global `bss_00290ec4`); `ExamScene_`, `MenuOptionGroup_`, `PromptManager_` and
  `UserSelectScene_Request...DescriptorTable` (the owner of the NameTable they request); `Scene_FlushPendingDisplayUpdate` (applies its
  `update` argument, no other owner's data) and
  `MyKankenScene_GetSelectionPlusOne` / `TrainingScene_GetSelectionPlusTwo` (each scene adds its own constant to the shared selection
  value) keep their receiver's family. Every statement already says which argument is unused. (r3 also listed `Renderer_End` here;
  r4 drops it.)
- **r2 a-F05 (note):** r3 renamed `ServiceRuntime_InitResult` to `ServiceStartupState_InitResult` (`func_0020e32c`) and moved
  it to `src/engine/system/`. r4 drops the name and the unit is back at `src/checkpoint10/func_0020e32c.cpp` (r3 a-F01, b-F03).
- **r2 a-F06 (note) and r2 b-F02 (minor):** the five `FileSession_` names are dropped (see [Names dropped](#names-dropped-59)): they are
  consecutive slots (`0x223b00`-`0x223b24`) of the vtable of `FileSessionObject`, a CTR-SDK `fs` object whose constructor and destructor
  are accepted under `src/sdk/`. Their units were never moved.
- **r2 a-F07 (note):** r3 kept `CTR_ERR_ThrowFatalResult` (`func_00192afc`). r4 drops it: it is a CTR-SDK `err` internal whose
  name is not an IPC command or an upstream spelling (see [Names dropped](#names-dropped-59)); the unit is back at
  `src/checkpoint11/fatal_header.c`.
- **r2 a-F08 (note):** `W6ListController_EnablePreserveSelected` -> `W6ListController_EnablePreserveSelectedAndResetItems`
  (`func_0016f930`): the name says both effects the evidence states (sets `preserve_selected`, then clears every item's countdown,
  value and flags `0x6`), as the accepted `TouchGroup_EnableReset` did.
- **r2 a-F09 (note):** the c040 findings were re-checked by the reviewer; nothing changed for them except as listed here
  ([Revisions from c040](#revisions-from-c040-first-review-round)).
- **r2 a-F10 (note):** mechanical checks repeated on the r4 files: `+315` new entries and `6` renames against main `47c2d6593`
  (seq 35 names), `7` evidence-only edits (`6` cite a moved path, `1` cites a renamed name); all added entries are kind `function`, start
  with `[INFERENCE]`, sit at credited addresses with no prior name, have no address or case-insensitive name collision, and cite the
  defining path of the composed ledger. The old names of the `6` renames survive only in historical ledger reasons. Evidence lengths:
  `260.8` characters on average, at most `439` (`MenuOptionGroup_ReleaseBottomResources`). The names-by-folder table equals the appendix.
- **r2 a-F11 (note):** `120` git renames with identical blobs; no source, header or profile change. The moves table (`125` rows,
  `13,912 B`) matches catalogue sizes, the candidate, overlay names and `(new)` flags. `120/120` units and `125/125`
  functions MATCH at their destinations at the frozen ledger profiles (v20 + `anonymous-string-records-v1`); no moved unit has removed
  callees or literal rebindings. The `29` units left at accepted paths also MATCH there.
- **r2 a-F12 (note):** argcheck re-run (see Caller-Contract Audit): exit `2`, `3,191` functions, `58` flagged, `100` issues, `640` notes,
  `166` rewrite sites, `740` unchecked; every record equals the seq 35 audit after mapping moved paths.
- **r2 a-F13 (note):** the ARMCC inventory is re-derived over the `120` r4 destinations: `20` units / `22` functions (below);
  r3 took out `func_0014b5d8` and `func_00148304` and added `func_0016e7e0`; r4's undone moves take out `func_0020e32c`, `func_0010dd88`,
  `func_001b7308` and `func_001bba58`.

**Reviewer b (`claude-c040r2-b`)**

- **r2 b-F01 (blocker):** `DeferredQueue_InsertEntry` (`func_0014b5d8`) is `nw::snd::SoundPlayer::detail_AppendPlayerHeap`. The name is
  dropped and the unit is back at its accepted path `src/retries/func_0014b5d8.cpp`. The reviewer's check covered moved game, engine
  and hwr functions; r3 swept all `355` r2 names (and the accepted renames) for NintendoWare and CTR-SDK functions with
  signals that do not depend on a neighbour carrying an `nw::` name ([Library-Internal Sweep](#library-internal-sweep-nintendoware-and-ctr-sdk)).
  It found `7` more library internals: `ServiceWorkers_Dtor`, `Layout_ResetDrawGeometry`, `Layout_SetScaleRelativeToSurfaceSize`,
  `AudioChannelState_MarkPendingSlotDirty`, `AllocatorBase_Dtor`, `Mem_CopyBytesIfNonZero` and `SignalCallback_SignalEvent`. All are dropped;
  the units that r2 had moved (`func_0014b5d8`, `func_00148304`, `func_00215eac`) are back at `src/retries/func_0014b5d8.cpp`,
  `src/retries/func_00148304.cpp` and `src/wave8/func_00215eac.cpp`. `func_00183234`, `func_00182744`, `func_001c599c`, `func_001da0e0`
  and `func_001da0fc` were never moved by r2. r4 widens the sweep again ([Library-Internal Sweep](#library-internal-sweep-nintendoware-and-ctr-sdk)).
- **r2 b-F02 (minor):** as r2 a-F06: the five `FileSession_` names are dropped.
- **r2 b-F03 (minor):** `UserSave_ResetTransformEntry`, as r2 a-F04. `Scene_FlushPendingDisplayUpdate` keeps its name under the same
  rule (its owner argument is unused and the body applies the `update` argument).
- **r2 b-F04 (minor):** `Widget_IsFirstDisplayObjectAnimPlaying` is dropped (generic prefix on the address-named type `Widget1ace94`,
  the ground on which `Handle_SetSlotToMinusOne` was dropped); `RuntimeFinalizer_SetVtable` was renamed `RuntimeFinalizer_Ctor`
  in r3 and is dropped in r4 (the `nw::font::TagProcessorBase<wchar_t>` constructor, r3 b-F01); `NameTable_InitCmnNumLv00Entries` -> `UserSelectScene_InitNameTables` (static-initializer
  siblings take the table owner; `UserSelectScene_Enter` requests `data_0023f014` through `func_001c3ce0`);
  `TextResource_GetEntryAttributes` -> `ArchiveJiten_GetEntryAttributes` (every other name on `W11TextResource` is `ArchiveJiten_`).
- **r2 b-F05 (note):** every destination was re-derived again with the rule (C-style names counted; mangled C++ names count by class). The
  file-name rule is now stated as it is applied (see [Moves](#moves-120-units-125-functions)): the four deviations the reviewer found are listed
  there instead of being renamed. `NameTable_PopulateNames` (`src/game/common/`) is the only `NameTable_` unit after the renames, so the
  fallback (the area of its callers and data) applies.
- **r2 b-F06 (note):** the mechanical names the reviewer lists (`MyKankenScene_GetSelectionPlusOne`, `TrainingScene_GetSelectionPlusTwo`,
  `W6ListController_SetRefreshingFromInvertedInput`, `CharacterPanel_SetSlot7State`, `ExamScene_SelectResourceAndApplyNumberFields`) are
  accurate and stay; they are added to [Known naming limits](#known-naming-limits).
- **r2 b-F07 (note):** the c040 findings were re-verified by the reviewer; the one detail it adds (`func_001e8934` also clears
  `controller->refreshing` when `mode != -1`) is not part of the `W6ListController_TakeSelected` statement, which only needs the reset of
  a set selection. No change.
- **r2 b-F08 (note):** all names changed here were re-read; the long state machines the reviewer read in part are unchanged.
- **r2 b-F09 (note):** moves, ledger, totals and docs re-derived for r4 (see Packager Gates). The `src/sdk/{font,misc,nim}` folders predate
  this checkpoint; they are not added to `docs/SUBSYSTEMS.md` here.
- **r2 b-F10 (note):** ARMCC extensions: as r2 a-F13.
- **r2 b-F11 (note):** argcheck: as r2 a-F12 (`54` inherited issues and `15` inherited notes on moved functions, none new; r3 had `58`
  issues, the `4` of `func_00192afc` left with its undone move).
- **r2 b-F12 (note):** inherited and not introduced here, left for a later header cleanup because no header changes in this checkpoint: the
  synthetic `DeferredQueue` / `DeferredEntry` bodies in `include/game/sound.h` shadow `nw::snd::SoundPlayer` / `internal::PlayerHeap`;
  `include/game/selection_collections.h` (c040 b-F11) is still open; `func_001c6af4` carries the c043 name
  `_ZN2nw3gfx23LookAtTargetViewUpdater11GetResourceEv` (a folded-body alias) although `QuestionChoiceScene_StepItem` /
  `_ApplyControlFlags` use it as the `ItemPage` count getter.

## Revisions from c040 (first review round)

Finding ids are the review records `accept/c040-names-rehome/reviews/claude-c040-a.json` (c040 a-) and
`claude-c040-b.json` (c040 b-). Every name was re-read by hand against its accepted source, its callees and its
`config/catalogue.json` callers (again in r2, r3 and r4); the per-name changes are listed in [Names renamed from c040](#names-renamed-from-c040-145) and [Names dropped](#names-dropped-59).
Carried from r3; where r4 changes an answer the bullet says so.

**Reviewer a (`claude-c040-a`, FAIL)**

- **c040 a-F01 (blocker, `func_001543b8`):** name dropped and move undone. The function is the NDSP AUX-bus callback dispatcher
  (`AuxCallback` field, only caller `src/sdk/snd/ndsp_aux_process_samples.c`); `InputSession` came from the legacy
  `InputSessionContext` header type. As an SDK sound-library internal it is held for native names like its
  `ndsp_aux_*` siblings, and the unit stays at `src/checkpoint12/intake-r22/final_func_001543b8/func_001543b8.cpp`.
- **c040 a-F02 (blocker, `func_00178f84`):** renamed `W6ListController_TakeSelected`; the evidence states that a set selection
  is reset through `func_001e8934` (a second call returns `-1`). File: `src/engine/layout/w6_list_controller_take_selected.cpp`,
  beside the other `W6ListController_` units (`22` in `src/engine/layout/`).
- **c040 a-F03 (blocker):** the eight `Animation_*` names on `W6ListController` are now `W6ListController_GetItemSavedFrame`,
  `_SetItemPosition`, `_IsListVisible`, `_GetListMode`, `_SetListInteractive`, `_GetListPosition`, `_GetListBase`,
  `_GetItemPosition` (flag bit `0x1` = visible and `0x2` = interactive, as the group setters in `func_00179600` use them).
  `Engine_FreeRenderEntryPool` (`0x135ab8`) is `TaggedBufferState_FreeRecords` (`bss_0049cbc0` is a `TaggedBufferState`); its
  byte-identical twin `0x104cd8` (only caller `nnMain`'s exit sequence) is `TaggedBufferState_FreeRecordsOnExit`.
- **c040 a-F04 (major):** one prefix per receiver type; see the [receiver-type table](#receiver-types-and-prefixes). All `29` names
  on `W6ListController` (27 new, 2 accepted renamed from `TouchGroup_`) use `W6ListController_`; the two start-motion names
  carry their axis: `W6ListController_StartListMotionY` (`0x16cf80`, flag `0x20`, `base[1]`) and `_StartListMotionX`
  (`0x1e96d4`, flag `0x10`, `base[0]`), with `_StartListMotionYRange` (`0x1e9754`). `W11jVisualOwner_SetNodeScale` /
  `_SetNumber`, `W11jItemController_SetRecordComponentFlag`, `DictionaryControl_SetEnabled` / `_SetSlotPosition`
  (`W11ControlScreen`), `ProgressPanel_SetSlotEnabled`, `MenuItem_GetTable3FirstEntry`, `ParameterRecord_Init`.
- **c040 a-F05 (major):** the eight teardown helpers share one style, `<Owner>_Release[Top|Bottom]Resources`, owner named by the
  type or descriptor table they release, each homed with its callers: `MenuOptionGroup_ReleaseBottomResources` /
  `_ReleaseTopResources` (`src/game/title/`, beside `MenuOptionGroup_CreateTopDisplays`, `_SelectTopOption` and their
  title-scene callers), `W18DisplayCollection_ReleaseResources` (`src/game/ability/`), `W18WideDisplayCollection_ReleaseResources`
  (`src/game/record/`), `W6DisplayCollection_ReleaseResources`, `W17WideCollection_ReleaseResources`,
  `W17SmallCollection_ReleaseResources` (`src/game/menu/`), `PromptManager_ReleaseResources` (`src/game/extra/`). The
  same style is used for `UserSelectScene_`/`UserSetupScene_Release{Top,Bottom}Resources`, `ExamResultIconSlots_ReleaseResources`,
  `AnimationState_ReleaseResources` and `TransitionController_ReleaseResources`. None remains in `src/engine/`.
- **c040 a-F06 (minor):** twins named in parallel and homed together: `AllocationRecordTable_FreeRecordsOnExit` (`0x105084`,
  `src/engine/graphics/allocation_record_table_free_records_on_exit.c`) / `AllocationRecordTable_FreeRecords` (`0x12d2e8`,
  same folder), named like their allocator `AllocationRecordTable_AllocateRecords`; `TaggedBufferState_FreeRecordsOnExit` /
  `_FreeRecords`; `W11HandleA_Ctor` / `W11HandleB_Ctor`; `ShaderConfiguration_Release` / `ShaderConfiguration_Dtor` (r3;
  both dropped in r4 as `nw::font` text-writer internals); `MenuOptionGroup_SelectBottomOption` / `_SelectTopOption`;
  `Display_SetBindingTextureMode3` / `Display_SetBindingTextureMode2AndUnbind`; `DisplaySet_SetPositionX` / `_SetPositionY`;
  `MyKankenScene_StartFadeOut` / `TrainingScene_StartFadeOut`.
- **c040 a-F07 (minor):** every evidence string that states a type -> handler mapping was re-checked against its source (`19`
  strings). All now read `3 Display_UpdateSlotFlag, 5 Display_SetLinkActive, 6 Display_SetPaneVisible` for activation and
  `5 Display_SetPosition3D, 6 Display_SetRotation` for position: `ProgressPanel_SetSlotEnabled`, `ScalarCollection_DeactivateEntry`
  (was `Display_DeactivateCollectionEntry`), `W6ListController_SetItemEnabled`, `DictionaryControl_SetSlotPosition`,
  `W6ListController_SetItemPosition` and `WidgetSlot_SetPositionXY` were corrected, in `config/names.json` and the appendix.
- **c040 a-F08 (minor):** the `6` accepted evidence strings and `4` docs (`docs/SUBSYSTEM_CITATIONS.md`,
  `docs/subsystems/archive-and-romfs.md`, `docs/subsystems/graphics-and-layout.md`, `docs/LINKER.md`) now cite the new paths;
  stale `src/` paths in `config/names.json` are back to the `8` present at seq 33 (still `8` at seq 35).
- **c040 a-F09 (note):** mechanics-only names now name the purpose the source shows: `Display_GetBindingFontSize`,
  `Display_SetPartFontSize`, `Display_SetTextTopColor`, `ArrayOwner_Dtor`, `HeapArena_Finalize` (dropped in r4),
  `AbilityDetourScene_RefreshModeDisplay`, `IdiomDictionaryScene_ShowCurrentItem`, `CharacterPanel_SelectAndSetCharacter`.
- **c040 a-F10 (note):** evidence lengths are measured on the committed file: `260.8` characters on average, at most `439`
  (`MenuOptionGroup_ReleaseBottomResources`).
- **c040 a-F11 (note):** argcheck re-run on the r4 composed ledger: `58` flagged functions, `100` issues and `640` notes; all issues and notes are inherited from seq 35 (see Caller-Contract Audit).
- **c040 a-F12 (note):** the extension inventory is re-derived over the r4 moved units (below), with c040 b-F06 added.

**Reviewer b (`claude-c040-b`, FAIL)**

- **c040 b-F01 (blocker):** as c040 a-F03/c040 a-F04: one prefix (`W6ListController_`) on the type; no `WidgetController_` name is on
  `W6ListController` (`WidgetController_StartListMotion` / `_UpdateListMotions` -> `W6ListController_StartListMotionY` /
  `_UpdateListMotions`); the axis is in both start-motion names; `TransformEntry_Reset` -> `UserSave_ResetTransformEntry` (its receiver is unused; r2 a-F04, r2 b-F03).
- **c040 b-F02 (major):** as c040 a-F02 (`W6ListController_TakeSelected`).
- **c040 b-F03 (minor):** as c040 a-F03/c040 a-F06 (`TaggedBufferState_` and `AllocationRecordTable_` twins, both pairs in `src/engine/graphics/`).
- **c040 b-F04 (minor):** the `bss_00290120` category table: `QuestionBank_` throughout (`QuestionBank_FindCategoryItemIndex`,
  `_FindCategoryMemberSelection`, `_GetCategoryItemLimit`; `QuestionBank_SetCategoryItemRect` -> `_SetCategoryItemValues`,
  since its readers multiply `values[mode][0] * values[mode][1]`); `W11jVisualOwner_DeactivateAllNodes`; on `CharacterPanel`
  `CharacterPanel_SetSlot7Active`, `_DeactivateModeSlots`, `_IsModeSlotAnimationPlaying`, `_SetSlots19To26Active` and the
  accepted `WidgetController_SetSlotActive` -> `CharacterPanel_SetSlotActive`; `MenuOptionGroup_CreateBottomDisplays` /
  `_CreateTopDisplays`, `MenuOptionGroup_RequestTopDescriptorTable`; `RadarWidget_GetVertexPosition`; `AnimationState_`
  (`_GetBoundState`, `_SetEnabled`, `_SetBarPosition`; `Animation_UpdateTrack` is dropped, see [Rebase onto seq 35](#rebase-onto-seq-35-carried-from-r2)), so `Animation_` stays with the
  animation clock. Siblings: `UserSelectScene_ReleaseTopResources` / `_ReleaseBottomResources`,
  `UserSetupScene_ReleaseTopResources` / `_ReleaseBottomResources`, `MyKankenScene_` / `TrainingScene_UpdateScrollControls`
  and `_StartFadeOut`, `UserSave_SetFlag01` / `UserSave_IsFlag01Set`, and the `-1` initializers as constructors
  (`W11HandleA_Ctor`, `W11HandleB_Ctor`, `ParameterValue_Ctor`, `ParameterRecord_Ctor`; `Handle_SetSlotToMinusOne` is
  dropped, its receiver being an address-named type). Mechanics-only: `ChoiceCollection_DeactivateAllChoices`,
  `W6ListController_UpdateAllLists`, `RadarWidget_ReleaseChartBuffers`, `AbilityDetourScene_RefreshModeDisplay`.
- **c040 b-F05 (minor):** every destination was re-derived with the rule below. `MenuItem_GetTable1Entry` / `_GetTable2Entry` and
  `ItemPage_Init` -> `src/game/question/`; `MenuOptionGroup_CreateTopDisplays` and both `MenuOptionGroup_Release*Resources`
  -> `src/game/title/`; both `PromptManager_` units -> `src/game/extra/`.
- **c040 b-F06 (minor):** `func_0013e260` (`src/sdk/misc/ac_connect_async.cpp`) also lists the header `static __inline`
  `ctrIpcStaticBufferDescriptor` (`include/ctr/ipc.h`); no other moved unit calls a header `static __inline` function.
- **c040 b-F07 (note):** lengths as in c040 a-F10; the not-moved list below names, per unit, the function that has no name.
- **c040 b-F08 (note):** totals, moves and build re-derived for r4 ([Packager Gates](#packager-gates-pre-prepare-toolsacceptpy-not-run)).
- **c040 b-F09 (note):** mechanical checks repeated on r4: all `315` new entries are kind `function` at credited addresses with
  no prior name, no address or case-insensitive name collision, and every evidence path equals the defining source in the
  composed ledger. Call-site clauses are c040's (re-derived by both reviewers), with renamed callers substituted.
- **c040 b-F10 (note):** argcheck as in c040 a-F11.
- **c040 b-F11 (note):** `include/game/selection_collections.h` (C++ view and C body of the same structs) is inherited and
  unchanged; still open for a later header cleanup.

## Rebase onto seq 35 (carried from r2)

r2 was first staged on the c043 stage that was later reverted and then cherry-picked onto main `93501aa64` (seq 35: `c043-nw4c-names-r3`
seq 34, `c041-drift-wave` seq 35); nothing from the reverted c043 stage is carried. r3 and r4 repeat the rebase checks on their own trees.

- **`config/names.json`:** all 431 names added in seq 34 and all seven spellings introduced in seq 35 retain their exact
  entries. None of the 315 new addresses had a seq 35 name; none of their spellings collides case-insensitively with any other
  entry. No c041 candidate unit shares a move destination. Historical ledgers and receipts keep their recorded paths.
  Three call-site clauses cite `_ZN9ExamScene6onInitEv`, which replaced the caller name `ExamScene_Prepare`.
- **NW4C internals found through the c043-r3 names (`13` names dropped in r2):** c043-r3 named the NintendoWare vtables and
  many library functions. Re-checking every name against them showed `13` c040 names on NintendoWare library
  functions: nine are slots of NintendoWare vtables (`nw::lyt::Picture`, `nw::font::ResFontBase`, the `nw::snd` sound
  vtables, `WaveSoundPlayer`, the `SoundDataManager` block, `internal::Task`), one is only called by `nw::snd::SoundHeap::Alloc`,
  one tears down the frame heap it allocates from, and one is the `nw::snd` sequence-track tick. One more reads the
  `nw::lyt::AnimTransform` frame size. They are dropped and held for native names like the other library internals;
  the `10` of them that c040 moved stay at their accepted paths. Each is listed under [Names dropped](#names-dropped-59).
  The [Library-Internal Sweep](#library-internal-sweep-nintendoware-and-ctr-sdk) extends that check to every name here.
- **c041 retyped two receivers:** `func_001c0f5c` takes `struct ExamResultIconSlots *` (was `struct WidgetSlot **`); its
  name is `ExamResultIconSlots_ReleaseResources` and its statement follows the revised source (each `PairHandle` is
  zeroed whole). `func_00177bcc` takes the unused `struct L041PromptTable *`; `TextChoices_GetEntryByCategoryAndKind`
  keeps its name (the prefix is the owner of the global `bss_00290ec4` it reads) and its statement names the argument.
  c041 also changed the text of one moved unit (`src/wave14/func_001677a4.cpp`, a `signed char` cast); the move carries
  the seq 35 text unchanged. No c041 unit is created at or moved to a destination used here.
- **Ledger:** every moved unit's seq 35 ledger entry equals its seq 33 entry apart from `source` and `reason`, so the
  candidate units are unchanged except for the removed moves. All gates were re-run on the seq 35 ledger.

## Moves (`120` units, `125` functions)

Destination rule: the folder that already holds most accepted units whose names share the unit's prefix (after the
renames here); with no such folder or a tie, the area of the unit's callers and data. File names are the snake-case
name of the unit's first function, with these deviations: SDK wrappers drop their `CTR_` / `nn_` prefix (and, where the folder already names
the module, the module: `src/sdk/font/char_writer_print_glyph.cpp`; `src/sdk/fnd/ctr_fnd_default_free.cpp` keeps its `ctr_`), IPC wrappers
keep their command id, units defining mangled C++ members keep c040's descriptive file name, and two archive units hold several functions:
`archive_get_entry_data.c` is named for its entry point `Archive_GetEntryData` (its first function by address is `Archive_LookupEntryOffset`)
and `archive_term_cache_and_toc_tables.c` for the pair it holds. `Overlay name` is the name at that address after this checkpoint
(`new` = added here, `renamed` = accepted name renamed here).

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
| `func_00105084` | 64 B | `game` | `src/pilot/loop_resources.c` | `src/engine/graphics/allocation_record_table_free_records_on_exit.c` | `AllocationRecordTable_FreeRecordsOnExit` (new) | none (git rename) |
| `func_00103978` | 52 B | `game` | `src/checkpoint10/func_00103978.c` | `src/engine/graphics/font_sheet_init.c` | `FontSheet_Init` | none (git rename) |
| `func_00104abc` | 140 B | `game` | `src/wave18/func_00104abc.cpp` | `src/engine/graphics/renderer_shutdown_state_cleanup.cpp` | `RendererShutdownState_Cleanup` (new) | none (git rename) |
| `func_00106120` | 20 B | `game` | `src/wave16/func_00106120.c` | `src/engine/graphics/texture_registry_init.c` | `TextureRegistry_Init` | none (git rename) |
| `func_00104f90` | 52 B | `game` | `src/wave6/func_00104f90.c` | `src/engine/graphics/texture_registry_release.c` | `TextureRegistry_Release` | none (git rename) |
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
| `func_0016f930` | 120 B | `game` | `src/engine/input/touch_group_enable_reset.c` | `src/engine/layout/w6_list_controller_enable_preserve_selected_and_reset_items.c` | `W6ListController_EnablePreserveSelectedAndResetItems` (renamed) | none (git rename) |
| `func_00178fd4` | 52 B | `game` | `src/engine/input/touch_group_is_active.c` | `src/engine/layout/w6_list_controller_is_list_moving.c` | `W6ListController_IsListMoving` (renamed) | none (git rename) |
| `func_00178f84` | 44 B | `game` | `src/wave8/func_00178f84.cpp` | `src/engine/layout/w6_list_controller_take_selected.cpp` | `W6ListController_TakeSelected` (new) | none (git rename) |
| `func_001ebca0` | 260 B | `game` | `src/checkpoint10/func_001ebca0_canonical.cpp` | `src/engine/scene/scene_flush_pending_display_update.cpp` | `Scene_FlushPendingDisplayUpdate` (new) | none (git rename) |
| `func_00177b10` | 24 B | `game` | `src/wave10/func_00177b10.cpp` | `src/engine/scene/scene_set_deferred_callback.cpp` | `Scene_SetDeferredCallback` | none (git rename) |
| `func_0014793c` | 88 B | `sdk` | `src/checkpoint10/func_0014793c.c` | `src/engine/scene/transition_curtain_reset.c` | `TransitionCurtain_Reset` | none (git rename) |
| `func_001071cc` | 32 B | `game` | `src/wave9/func_001071cc.c` | `src/engine/system/engine_boot_initialize.c` | `Engine_BootInitialize` | none (git rename) |
| `func_001852f4` | 4 B | `game` | `src/wave4/func_001852f4.c` | `src/engine/system/engine_delete_wrapper.c` | `Engine_DeleteWrapper` | none (git rename) |
| `func_0019ebd0` | 68 B | `game` | `src/checkpoint10/func_0019ebd0.cpp` | `src/engine/system/resource_publication_publish.cpp` | `ResourcePublication_Publish` | none (git rename) |
| `func_0015dc70` | 236 B | `game` | `src/wave12/func_0015dc70.cpp` | `src/engine/system/system_get_date_time.cpp` | `System_GetDateTime` | none (git rename) |
| `func_00195ad0` | 156 B | `game` | `src/wave16/func_00195ad0.c` | `src/engine/system/task_scheduler_remove_task.c` | `TaskScheduler_RemoveTask` | none (git rename) |
| `func_001074d0` | 32 B | `game` | `src/wave9/func_001074d0.c` | `src/engine/system/task_scheduler_remove_task2_if_enabled.c` | `TaskScheduler_RemoveTask2IfEnabled` (new) | none (git rename) |
| `func_00190688` | 32 B | `sdk` | `src/wave17/func_00190688.c` | `src/engine/system/task_scheduler_set_callback.c` | `TaskScheduler_SetCallback` | none (git rename) |
| `func_00186944` | 24 B | `game` | `src/wave17/func_00186944.c` | `src/engine/system/task_scheduler_set_wait.c` | `TaskScheduler_SetWait` | none (git rename) |
| `func_00170f6c` | 88 B | `game` | `src/wave18/func_00170f6c.cpp` | `src/game/ability/w18_display_collection_release_resources.cpp` | `W18DisplayCollection_ReleaseResources` (new) | none (git rename) |
| `func_00175838` | 16 B | `game` | `src/wave11/func_00175838.c` | `src/game/common/app_selection_get_screen.c` | `AppSelection_GetScreen` | none (git rename) |
| `func_0016e3e0` | 156 B | `game` | `src/wave10/func_0016e3e0.cpp` | `src/game/common/character_panel_apply_slot_name_table.cpp` | `CharacterPanel_ApplySlotNameTable` (new) | none (git rename) |
| `func_0016e7e0` | 148 B | `game` | `src/engine/layout/widget_controller_set_slot_active.c` | `src/game/common/character_panel_set_slot_active.c` | `CharacterPanel_SetSlotActive` (renamed) | none (git rename) |
| `func_001b54ec` | 268 B | `game` | `src/checkpoint10/func_001b54ec.cpp` | `src/game/common/character_panel_set_slots_active.cpp` | `CharacterPanel_SetSlotsActive` (new) | none (git rename) |
| `func_001b376c` | 344 B | `game` | `src/checkpoint11/choice_activation-r8.cpp` | `src/game/common/choice_grid_activate_entry_objects.cpp` | `ChoiceGrid_ActivateEntryObjects` (new) | none (git rename) |
| `func_00167860` | 96 B | `game` | `src/wave8/func_00167860.cpp` | `src/game/common/item_page_set_init.cpp` | `ItemPageSet_Init` (new) | none (git rename) |
| `func_001b7d50` | 92 B | `game` | `src/checkpoint10/resume_names_varargs.cpp` | `src/game/common/name_table_populate_names.cpp` | `NameTable_PopulateNames` | none (git rename) |
| `func_00190c1c` | 240 B | `game` | `src/checkpoint10/func_00190c1c.c` | `src/game/common/question_bank_set_category_pattern_members.c` | `QuestionBank_SetCategoryPatternMembers` (new) | none (git rename) |
| `func_0016de90` | 124 B | `sdk` | `src/sdk2/func_0016de90.cpp` | `src/game/common/scalar_collection_deactivate_entry.cpp` | `ScalarCollection_DeactivateEntry` (new) | none (git rename) |
| `func_001b695c` | 176 B | `game` | `src/checkpoint11/scalar_collection.cpp` | `src/game/common/scalar_collection_get_instance.cpp` | `ScalarCollection_GetInstance` (new) | none (git rename) |
| `func_001b6904` | 88 B | `game` | `src/checkpoint11/func_001b6904.cpp` | `src/game/common/selection_collections_destroy.cpp` | `_ZN14PairCollectionD1Ev` | none (git rename) |
| `func_001b6b9c` | 88 B | `game` | `src/checkpoint11/func_001b6904.cpp` | `src/game/common/selection_collections_destroy.cpp` | `_ZN16ScalarCollectionD1Ev` | none (git rename) |
| `func_001b7cf8` | 88 B | `game` | `src/checkpoint11/func_001b6904.cpp` | `src/game/common/selection_collections_destroy.cpp` | `ChoiceCollection_Dtor` (new) | none (git rename) |
| `func_001aced0` | 88 B | `game` | `src/checkpoint11/slot_teardown.cpp` | `src/game/common/selection_set2_dtor.cpp` | `SelectionSet2_Dtor` (new) | none (git rename) |
| `func_001c3010` | 88 B | `game` | `src/checkpoint10/func_001c3010.cpp` | `src/game/common/timed_display_controller_dtor.cpp` | `TimedDisplayController_Dtor` (new) | none (git rename) |
| `func_0015eba4` | 88 B | `game` | `src/engine/layout/widget_controller_destroy.c` | `src/game/common/top_bg_panel_dtor.c` | `TopBgPanel_Dtor` (renamed) | none (git rename) |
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
| `func_001791e0` | 28 B | `game` | `src/engine/layout/text_table_get_entry.c` | `src/game/question/menu_item_get_table0_entry.c` | `MenuItem_GetTable0Entry` (renamed) | none (git rename) |
| `func_00178f5c` | 40 B | `game` | `src/checkpoint11/text_table_lookup-r9.c` | `src/game/question/menu_item_get_table1_entry.c` | `MenuItem_GetTable1Entry` (new) | none (git rename) |
| `func_001eb694` | 40 B | `game` | `src/wave12/func_001eb694.c` | `src/game/question/menu_item_get_table2_entry.c` | `MenuItem_GetTable2Entry` (new) | none (git rename) |
| `func_001c13f4` | 88 B | `game` | `src/wave18/func_001c13f4.cpp` | `src/game/record/w18_wide_display_collection_release_resources.cpp` | `W18WideDisplayCollection_ReleaseResources` (new) | none (git rename) |
| `func_0016c9f0` | 272 B | `game` | `src/wave15/func_0016c9f0.c` | `src/game/scenes/idiom_dictionary_scene_refresh_page.c` | `IdiomDictionaryScene_RefreshPage` (new) | none (git rename) |
| `func_0016dae8` | 220 B | `game` | `src/wave19/func_0016dae8.c` | `src/game/scenes/idiom_dictionary_scene_set_input_mode.c` | `IdiomDictionaryScene_SetInputMode` (new) | none (git rename) |
| `func_001bbdd4` | 496 B | `game` | `src/checkpoint10/collect-r2/func_001bbdd4.cpp` | `src/game/scenes/idiom_dictionary_scene_update_options_menu.cpp` | `IdiomDictionaryScene_UpdateOptionsMenu` (new) | none (git rename) |
| `func_0016d600` | 220 B | `game` | `src/wave19/func_0016d600.c` | `src/game/scenes/kanji_dictionary_scene_set_input_mode.c` | `KanjiDictionaryScene_SetInputMode` (new) | none (git rename) |
| `func_001e3050` | 80 B | `game` | `src/wave19/func_001e3050.cpp` | `src/game/scenes/question_handwriting_scene_init_entry_table.cpp` | `QuestionHandwritingScene_InitEntryTable` (new) | none (git rename) |
| `func_001e807c` | 384 B | `game` | `src/wave11/func_001e807c.cpp` | `src/game/scenes/title_screen_scene_prepare.cpp` | `TitleScreenScene_Prepare` | none (git rename) |
| `func_001e387c` | 224 B | `game` | `src/wave19/func_001e387c.cpp` | `src/game/scenes/title_splash_scene_prepare.cpp` | `TitleSplashScene_Prepare` | none (git rename) |
| `func_0016c0f8` | 88 B | `game` | `src/checkpoint11/func_0016c0f8.cpp` | `src/game/scenes/user_setup_scene_apply_action_list.cpp` | `UserSetupScene_ApplyActionList` (new) | none (git rename) |
| `func_001b6c90` | 156 B | `game` | `src/checkpoint15/func_001b6c90.cpp` | `src/game/title/menu_option_group_create_top_displays.cpp` | `MenuOptionGroup_CreateTopDisplays` (new) | none (git rename) |
| `func_001685c0` | 88 B | `game` | `src/checkpoint10/func_001685c0.cpp` | `src/game/title/menu_option_group_release_bottom_resources.cpp` | `MenuOptionGroup_ReleaseBottomResources` (new) | none (git rename) |
| `func_00168618` | 88 B | `game` | `src/checkpoint10/func_00168618.cpp` | `src/game/title/menu_option_group_release_top_resources.cpp` | `MenuOptionGroup_ReleaseTopResources` (new) | none (git rename) |
| `func_0016fa08` | 16 B | `game` | `src/game/user/user_settings_get_writing_mode.c` | `src/game/user/user_save_get_writing_mode.c` | `UserSave_GetWritingMode` (new) | none (git rename) |
| `func_0016fca0` | 44 B | `game` | `src/game/user/user_settings_set_writing_mode.c` | `src/game/user/user_save_set_writing_mode.c` | `UserSave_SetWritingMode` (renamed) | none (git rename) |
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
| `func_0013e260` | 88 B | `middleware` | `src/checkpoint15/func_0013e260.cpp` | `src/sdk/misc/ac_connect_async.cpp` | `AC_ConnectAsync` | none (git rename) |
| `func_0010b804` | 180 B | `game` | `src/retries/func_0010b804.cpp` | `src/sdk/misc/ac_finalize.cpp` | `CTR_AC_Finalize` | none (git rename) |
| `func_0010b628` | 280 B | `game` | `src/wave14/func_0010b628.cpp` | `src/sdk/misc/ac_initialize.cpp` | `CTR_AC_Initialize` | none (git rename) |
| `func_00112558` | 84 B | `game` | `src/wave15/func_00112558.cpp` | `src/sdk/misc/am_initialize.cpp` | `CTR_AM_Initialize` | none (git rename) |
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
| **Total (125)** | **13,912 B** | | | | | |

### Moves considered and not made

- **c040 moves undone (`29`):** the only name of each was dropped (see [Names dropped](#names-dropped-59)), so the unit stays at
  its accepted path: `src/checkpoint10/func_0010d644.cpp`, `src/checkpoint10/func_0010dd88.cpp`, `src/checkpoint10/func_0012f84c.cpp`, `src/checkpoint10/func_001d2fe8.c`, `src/checkpoint10/func_0020e32c.cpp`, `src/checkpoint11/fatal_header.c`, `src/checkpoint11/func_00117684.cpp`, `src/checkpoint12/intake-r22/final_func_001543b8/func_001543b8.cpp`, `src/checkpoint15/func_001d2204.cpp`, `src/large/func_0010de68.c`, `src/retries/func_00148304.cpp`, `src/retries/func_0014b5d8.cpp`, `src/retries/func_001b7308.cpp`, `src/retries/func_001bba58.cpp`, `src/retries/func_001d5c10.c`, `src/retries/func_001d995c.cpp`, `src/retries/func_001f281c.cpp`, `src/wave12/func_001c4484.cpp`, `src/wave12/func_001cf1cc.c`, `src/wave13/func_001f1890.cpp`, `src/wave16/func_001f4d38.cpp`, `src/wave17/func_0019dd28.cpp`, `src/wave18/func_001d2be8.c`, `src/wave18/func_001d5c50.cpp`, `src/wave8/func_0017e634.c`, `src/wave8/func_001d99cc.cpp`, `src/wave8/func_001f0000.cpp`, `src/wave8/func_00215eac.cpp`, `src/wave9/func_00193620.c`. r2 had undone `16`, r3 `3` more
  (`src/retries/func_00148304.cpp`, `src/retries/func_0014b5d8.cpp`, `src/wave8/func_00215eac.cpp`) and r4 the `10` listed in
  [Revisions from c040-r3](#revisions-from-c040-r3). Each re-MATCHes there.
- **R1 removed-helper callers (`2`):** `src/wave18/func_001819f4.c` (`func_001819f4`) and `src/wave18/func_001eade0.cpp`
  (`func_001eade0`); their helpers live in `src/models/object_registration/`, so they stay put and no R1 row is reopened.
  Their names are still added.
- **Explicit dispatch tables (`6`):** `src/wave8/func_00185ba0.cpp`, `src/wave15/func_00216130.cpp`, `src/wave17/func_00183234.cpp`,
  `src/checkpoint10/func_0018d894.cpp`, `src/checkpoint10/func_0016cb6c.cpp`, `src/wave17/func_001c5b68.cpp` install or call
  through an explicit typed table; they stay put so no explicit-table row is reopened. None of them gets a name: `func_00185ba0`
  (an `nw::snd::internal::Task` vtable slot) was dropped at the rebase, `func_00183234` (the SDK `fnd` heap-base destructor) in r3,
  and `func_00216130`, `func_0018d894` and `func_0016cb6c` in r4; `func_001c5b68` is the accepted `nn_font_RectDrawer_deleting_dtor`.
- **A function without a name (`9`):** a unit moves only when every function in it is named. Unnamed here:
  `src/checkpoint10/func_00116c1c.c` (`func_00116c1c`), `src/checkpoint10/func_00193168.cpp` (`func_00193168`), `src/checkpoint11/pair_collection.cpp` (`func_001b6400`), `src/checkpoint15/recon-small/category_variadic.c` (`func_00190d0c`), `src/sdk2/func_001267c0.c` (`func_001267c0`), `src/wave1/func_00102cb0.c` (`func_00102cb0`), `src/wave10/func_00179724.cpp` (`func_00179724`), `src/wave14/func_001e37e0.c` (`func_001e37e0`), `src/wave14/func_001f15e0.cpp` (`func_001f15e0`).
- **Accepted units that only gained a name:** they keep their accepted paths (for example `src/game/common/ui_transform_apply_list_item.c` for
  `UserSave_ResetTransformEntry`, `src/engine/layout/text_resource_get_entry_alt.c` for `ArchiveJiten_GetEntryAttributes`). A unit is renamed only when its accepted
  file name spells a removed accepted name or that name's prefix (r2 a-F02, r3 a-F04): the six units whose accepted name is renamed here, and
  `func_0016fa08`, whose `src/game/user/user_settings_get_writing_mode.c` spells `UserSettings_`, the removed prefix of its setter
  `UserSettings_SetWritingMode`; it becomes `user_save_get_writing_mode.c` beside `user_save_set_writing_mode.c`.
- Not proposed at all: `src/models*` units and companions, `src/nw4c` destinations, units with local struct/union/class
  definitions, users of the interior symbols `data_00242d8c` / `bss_00280af8`, and every unit touched by c039-r2.

## `config/names.json` (`+315`, `6` renamed)

New entries: `{address, kind: "function", evidence}`; the evidence is one line, `[INFERENCE] <behaviour>; <call sites>;
<source path>.` (`260.8` characters on average, at most `439`). Call sites and pool cells come from `config/catalogue.json`
and the image's literal pools, with caller names as of seq 33 except where seq 35 renamed or newly named the caller
(`ExamScene_Prepare` -> `_ZN9ExamScene6onInitEv`) and the `6` renamed accepted names under their new names (`func_XXXXXXXX`
= unnamed at seq 33). The path is the defining source after this checkpoint. Names are descriptive
readability labels, not recovered historical identifiers. Library internals (`nw::snd`, `nw::lyt`, `nw::gfx`, `nw::font`,
nngx, SDK service internals) are not named; they are left for native names.

How each name was checked (no drafting model): every c040 name was read against its matched source, the callees it uses
and its catalogued callers (r2); the names changed by the r2 reviews were read again (r3); all `355` r2 names went through the r3 sweep and all `347` r3 names through the
r4 [Library-Internal Sweep](#library-internal-sweep-nintendoware-and-ctr-sdk). A word stays only when the source supports it: no class or prefix
taken from file names, old aliases or unrelated headers; a getter with a side effect says so (`Take`); byte-identical or same-shaped
functions get parallel names; a name that only transcribes calls is replaced by the purpose the source shows, or dropped. Each receiver
type has one prefix, matching the names it already had; arrays of slots (`T **`) and globals take the prefix of the
owner whose descriptor table or global they use; a function that ignores its receiver follows the rule in
[Revisions from c040-r2](#revisions-from-c040-r2) (r2 a-F04). Constructor/destructor-shaped functions use `_Ctor` / `_Dtor` like the
accepted `DrawingInput_Ctor` and `*_Dtor` names. Totals over the `374` c040 names:

| Verdict | Names |
| --- | ---: |
| spelling retained (see evidence corrections below) | 170 |
| renamed | 145 |
| dropped | 59 |
| **total** | **374** |

### Receiver types and prefixes

First-parameter type of each new name and the prefixes used on it. `Accepted` counts names that already existed on the
type (after the `6` renames). Where the accepted names were already mixed before c040 (an area prefix for scene
controllers such as `QuestionHandwriting_MainController`, archive operations such as `ArchiveJiten_`), new names follow
the type prefix and the accepted ones are left as they are. `UserSave_ResetTransformEntry` is listed under its unused receiver.

| Receiver type | New names (prefix: count) | Accepted names on the type |
| --- | --- | --- |
| `W6ListController*` | W6ListController: 27, UserSave: 1 (receiver unused) | W6ListController: 2 |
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
| `W11ControlScreen*` | DictionaryControl: 4 | — |
| `W11jItemController*` | W11jItemController: 4 | — |
| `ChoiceCollection*` | ChoiceCollection: 4 | — |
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
| `unsigned int*` | CTR: 1 | AM: 2, AC: 1, : 1 |
| `TextFormatContainer*` | TextFormatContainer: 1 | — |
| `AnimationDisplayObject*` | Display: 1 | — |
| `DisplayObject*` | Display: 1 | Display: 9 |
| `QuestionTable*` | QuestionTable: 1 | — |
| `ScreenActionOwner*` | UserSetupScene: 1 | — |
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
| `DisplayObjectList*` | DisplayObjectList: 1 | — |
| `PositionedOutputStream*` | SaveFsWorker: 1 | — |
| `AbilityIntroScene*` | AbilityIntroScene: 1 | — |
| `W6HandlePanel10*` | W6HandlePanel10: 1 | — |
| `ChoiceGridState*` | ChoiceGrid: 1 | — |
| `PairCollection*` | TransitionController: 1 | TransitionController: 2 |
| `UserSetupScene*` | UserSetupScene: 1 | — |
| `ExamResultIconSlots*` | ExamResultIconSlots: 1 | — |
| `W18WideDisplayCollection*` | W18WideDisplayCollection: 1 | — |
| `L044TrainingFrame*` | RecordScene: 1 | — |
| `W17SmallCollection*` | W17SmallCollection: 1 | — |
| `W17Panel1dc4*` | ExamScene: 1 | — |
| `DisplayRegistration**` | ExamScene: 1 | — |
| `W17WideCollection*` | W17WideCollection: 1 | — |
| `TimedDisplayController*` | TimedDisplayController: 1 | — |
| `W11TextResource*` | ArchiveJiten: 1 | ArchiveJiten: 3 |
| `ResourceEvent*` | ResourceEvent: 1 | ResourceEvent: 1 |
| `W6ListItem*` | W6ListItem: 1 | — |
| `ScreenResourceManager*` | Scene: 1 | Scene: 1 |

### Accepted names renamed (`6`)

| Function | Old | New | Why |
| --- | --- | --- | --- |
| `func_0016f930` | `TouchGroup_EnableReset` | `W6ListController_EnablePreserveSelectedAndResetItems` | receiver is `W6ListController`; sets `preserve_selected` on a list and resets its items (r2 a-F08) |
| `func_00178fd4` | `TouchGroup_IsActive` | `W6ListController_IsListMoving` | receiver is `W6ListController`; tests whether a list's motion is still running |
| `func_0016e7e0` | `WidgetController_SetSlotActive` | `CharacterPanel_SetSlotActive` | receiver is `CharacterPanel` |
| `func_0015eba4` | `WidgetController_Destroy` | `TopBgPanel_Dtor` | receiver is `TopBgPanel`; destructor shape (returns the object) |
| `func_001791e0` | `TextTable_GetEntry` | `MenuItem_GetTable0Entry` | receiver is `MenuItem`; parallel to `MenuItem_GetTable1Entry` / `_GetTable2Entry` |
| `func_0016fca0` | `UserSettings_SetWritingMode` | `UserSave_SetWritingMode` | the active user save's field; parallel to `UserSave_GetWritingMode` (r2 a-F03) |

### Names renamed from c040 (`145`)

| Function | c040 name | r4 name | Why |
| --- | --- | --- | --- |
| `func_00104cd8` | `GlobalAllocation_FreeBufferAndReset` | `TaggedBufferState_FreeRecordsOnExit` | c040 a-F06 / c040 b-F03: GlobalAllocation_ vs Engine_FreeRenderEntryPool |
| `func_00105084` | `LoopResources_FreeRecordAllocations` | `AllocationRecordTable_FreeRecordsOnExit` | c040 a-F06 / c040 b-F03: LoopResources_ prefix |
| `func_0010608c` | `GraphicsResources_ClearFields` | `GraphicsResources_Init` | mechanics-only name; init style of its nnMain neighbours |
| `func_00108f94` | `GraphicsResources_ClearAndAssignSlots0To2` | `GraphicsResources_CreateResources` | mechanics-only name |
| `func_001109fc` | `Engine_ClearSuspendAndSetCallbacks` | `Engine_InstallSuspendModeCallbacks` | twin naming with 0x110a28 |
| `func_00110a28` | `Engine_SetAppControlAndSchedulerCallbacks` | `Engine_InstallMainModeCallbacks` | twin naming with 0x1109fc |
| `func_00110ed8` | `Engine_SetRecordAllocationAndCountFields` | `AllocationRecordTable_AllocateRecords` | one prefix per global; pairs with the free twins |
| `func_0012d2e8` | `Engine_FreeRecordAllocations` | `AllocationRecordTable_FreeRecords` | c040 a-F06 / c040 b-F03 |
| `func_001351bc` | `Engine_DestroyResourceEventPool` | `ResourceEventPool_Destroy` | one prefix per global |
| `func_00135a58` | `Engine_FreeGraphicsResourceBuffer` | `GraphicsResources_FreeBuffer` | one prefix per global (GraphicsResources) |
| `func_00135ab8` | `Engine_FreeRenderEntryPool` | `TaggedBufferState_FreeRecords` | c040 a-F03 / c040 b-F03: RenderEntry borrowed from the legacy file name |
| `func_0014d000` | `Display_ForwardTexCoordsForFirstBindingPane` | `Display_SetTexCoords` | mechanics-only name |
| `func_0015e5f0` | `Display_ForwardBindingLink` | `Display_GetBindingFontSize` | c040 a-F09: mechanics-only name |
| `func_0015e624` | `DisplayData_CallWithPartSurface` | `Display_SetPartFontSize` | c040 a-F09 + one prefix (DisplayData_ vs Display_) |
| `func_001672dc` | `QuestionRecord_IsEnabled` | `QuestionTable_IsRecordEnabled` | one prefix per receiver type (QuestionTable) |
| `func_00167590` | `CategoryConfig_FindMemberSelection` | `QuestionBank_FindCategoryMemberSelection` | c040 b-F04 |
| `func_00167f7c` | `MenuOptionGroup_SetActiveOption` | `MenuOptionGroup_SelectBottomOption` | c040 a-F06: twin of 0x168118 named apart |
| `func_00168118` | `MenuOptionGroup_ApplyActiveIndex` | `MenuOptionGroup_SelectTopOption` | c040 a-F06: twin of 0x167f7c named apart |
| `func_001685c0` | `DisplayHandle_ReleaseObjectsAndDescriptorTable` | `MenuOptionGroup_ReleaseBottomResources` | c040 a-F05 / c040 b-F05: engine/graphics placement and DisplayHandle_ prefix unsupported |
| `func_00168618` | `DisplayHandle_ReleaseSixObjects` | `MenuOptionGroup_ReleaseTopResources` | c040 a-F05 / c040 b-F05 |
| `func_00168f10` | `QuestionHandwriting_SetSlots19To26Active` | `CharacterPanel_SetSlots19To26Active` | c040 b-F04: QuestionHandwriting_ prefix on CharacterPanel |
| `func_00168f40` | `CharacterPanel_SubmitTextAndMaskedLines` | `CharacterPanel_SetTextAndMaskedLines` | verb Submit unsupported; func_0016e47c sets slot text |
| `func_0016c55c` | `AbilityDetourScene_DispatchModeCalls` | `AbilityDetourScene_RefreshModeDisplay` | c040 a-F09 / c040 b-F04: mechanics-only name |
| `func_0016cb00` | `IdiomDictionaryScene_ProcessItemIndex` | `IdiomDictionaryScene_ShowCurrentItem` | c040 a-F09 / c040 b-F04: mechanics-only name |
| `func_0016cf80` | `WidgetController_StartListMotion` | `W6ListController_StartListMotionY` | c040 a-F04, c040 b-F01: WidgetController_ prefix on a type that does not embed WidgetController; axis was missing (collided with 0x1e96d4) |
| `func_0016dd10` | `DictionaryControls_ApplyEnabledState` | `DictionaryControl_SetEnabled` | c040 a-F04: DictionaryControls_ vs DictionaryControl_ on W11ControlScreen |
| `func_0016de28` | `Animation_SetEnabled` | `AnimationState_SetEnabled` | c040 b-F04 |
| `func_0016de90` | `Display_DeactivateCollectionEntry` | `ScalarCollection_DeactivateEntry` | c040 a-F07: types 3/6 were reversed; one prefix for ScalarCollection |
| `func_0016e03c` | `CharacterPanel_GetSlotText0` | `CharacterPanel_GetCharacter` | mechanics-only name |
| `func_0016e61c` | `CharacterPanel_SetSelected` | `CharacterPanel_SelectAndSetCharacter` | c040 a-F09: name omitted that it writes the slot's character |
| `func_0016e798` | `CharacterPanel_ForwardValueThenSetSlot10Active` | `CharacterPanel_SetIndicator` | mechanics-only name |
| `func_0016f288` | `Animation_UpdateSlotPositionsAndDragTouch` | `AnimationState_SetBarPosition` | c040 b-F04 + mechanics-only name |
| `func_0016f9a8` | `VisualOwner_SetNodeScale` | `W11jVisualOwner_SetNodeScale` | c040 a-F04: VisualOwner_ prefix |
| `func_0016fa08` | `UserSave_GetMode` | `UserSave_GetWritingMode` | r2 a-F03: reads the field that `UserSave_SetWritingMode` writes; getter and setter share prefix and noun |
| `func_0016ff08` | `WidgetController_SetSlotPosition` | `DictionaryControl_SetSlotPosition` | c040 a-F04 + c040 a-F07: types 5/6 were reversed |
| `func_00170014` | `Display_ForwardFirstBindingLinkAndRGBA` | `Display_SetTextTopColor` | c040 a-F09: mechanics-only name |
| `func_001701b4` | `WidgetController_SetSlotEnabled` | `ProgressPanel_SetSlotEnabled` | c040 a-F04 + c040 a-F07: mapping was wrong; WidgetController_ prefix |
| `func_001702fc` | `ProgressPanel_SetSlotObjectIfNull` | `ProgressPanel_CreateSlotObject` | mechanics-only name |
| `func_00170a20` | `Display_CreateTexturedQuad` | `ResourceEvent_CreateTexturedQuad` | parallel to ResourceEvent_ConfigureTexturedQuad |
| `func_00170dc0` | `MessageLayout_SetSlotEnabled` | `MessageLayout_SetEntryEnabled` | entries[] are entries (MessageLayout_SetEntry2* siblings) |
| `func_00170e58` | `Display_SetScreenSlotEnabled` | `Screen_SetSlotEnabled` | one prefix per receiver type (Screen) |
| `func_00170f6c` | `DisplayCollection_ReleaseObjects` | `W18DisplayCollection_ReleaseResources` | c040 a-F05: engine/layout placement unsupported; teardown family style |
| `func_00171208` | `MyKankenScene_ClearModePhaseAndSetDeferredOnExitCallback` | `MyKankenScene_StartFadeOut` | c040 b-F04: twin naming; mechanics-only name |
| `func_00171994` | `TrainingScene_ClearModePhaseAndSetDeferredOnExit` | `TrainingScene_StartFadeOut` | c040 b-F04: twin naming |
| `func_00171a98` | `TrainingScene_CheckXBoundsForControls16And17` | `TrainingScene_UpdateScrollControls` | c040 b-F04: twin naming |
| `func_00171c44` | `ListController_GetGroupCount` | `W6ListController_GetItemCount` | c040 a-F04, c040 b-F01; the count is the item count |
| `func_00171d40` | `ListController_ApplyItemTableAndSaveValue` | `W6ListController_ApplyItemFrame` | c040 a-F04, c040 b-F01: ListController_ prefix; mechanics-only name |
| `func_00171d88` | `Animation_GetListItemSavedFrame` | `W6ListController_GetItemSavedFrame` | c040 a-F03/c040 a-F04, c040 b-F01: Animation_ prefix borrowed from legacy file names |
| `func_00171db8` | `Animation_SetChildPosition` | `W6ListController_SetItemPosition` | c040 a-F03/c040 a-F04/c040 a-F07, c040 b-F01: evidence had types 5/6 reversed |
| `func_001721d8` | `W11HandleA_SetIdToMinusOne` | `W11HandleA_Ctor` | c040 a-F06: twins named in parallel |
| `func_001725e8` | `ParameterValue_Init` | `ParameterValue_Ctor` | c040 b-F04: -1 initializers named in one style |
| `func_00172f28` | `RecordSet_IsStateOne` | `ArchiveSiken_IsEntryPending` | existing names on RecordSet use ArchiveSiken_ for load state; 'StateOne' mechanics |
| `func_00173630` | `TransformEntry_Reset` | `UserSave_ResetTransformEntry` | c040 b-F01 / r2 b-F03: the receiver is unused, so the prefix is the data the body works on, the active user save (rule in [Revisions from c040-r2](#revisions-from-c040-r2), r2 a-F04) |
| `func_00173fb4` | `Display_DeactivateAllVisualGroups` | `W11jVisualOwner_DeactivateAllNodes` | c040 b-F04: Display_ prefix on W11jVisualOwner |
| `func_00174160` | `ListController_GetItemValue` | `W6ListController_GetItemValue` | c040 a-F04, c040 b-F01 |
| `func_00174324` | `Animation_TestGroupFlagBit0` | `W6ListController_IsListVisible` | c040 a-F03/c040 a-F04, c040 b-F01; bit 0 is the visible bit set by func_00179600 (set_group_visible) |
| `func_0017457c` | `WidgetController_UpdateListMotions` | `W6ListController_UpdateListMotions` | c040 a-F04, c040 b-F01: WidgetController_ prefix |
| `func_001748ac` | `W11HandleB_ResetId` | `W11HandleB_Ctor` | c040 a-F06: twins named in parallel |
| `func_001748b8` | `ArrayOwner_ProcessAndClearElementsPointer` | `ArrayOwner_Dtor` | c040 a-F09: an array delete |
| `func_00174cb0` | `ArrayOwner_Init` | `ArrayOwner_Ctor` | ctor/dtor pair with 0x1748b8 |
| `func_00175108` | `ParameterRecord_SetKindToMinusOne` | `ParameterRecord_Ctor` | c040 b-F04: -1 initializers in one style |
| `func_00175114` | `Layout_InitParameterRecord` | `ParameterRecord_Init` | c040 a-F04: Layout_ prefix on ParameterRecord |
| `func_001770b4` | `Animation_GetListGroupMode` | `W6ListController_GetListMode` | c040 a-F03/c040 a-F04, c040 b-F01 |
| `func_001770cc` | `Animation_SetListGroupEnabled` | `W6ListController_SetListInteractive` | c040 a-F03/c040 a-F04, c040 b-F01; flag 0x2 is the interactive bit of func_00179600 |
| `func_00177520` | `MessageLayout_BlankTextPairs` | `MessageLayout_Clear` | name omitted the entry-1 hide |
| `func_00177564` | `W11jItemController_RecordHasNonzeroObjectAndState4` | `W11jItemController_IsRecordInState4` | mechanics-only name tidied; state 4 has no recovered meaning |
| `func_00177a84` | `ItemController_SetComponentFlag` | `W11jItemController_SetRecordComponentFlag` | c040 a-F04: ItemController_ prefix |
| `func_00178f84` | `ListController_GetSelectedValue` | `W6ListController_TakeSelected` | c040 a-F02/c040 b-F02: the getter consumes the selection |
| `func_00178fb0` | `Animation_GetListGroupPosition` | `W6ListController_GetListPosition` | c040 a-F03/c040 a-F04, c040 b-F01 |
| `func_00179008` | `Animation_GetGroupBaseValue` | `W6ListController_GetListBase` | c040 a-F03/c040 a-F04, c040 b-F01 |
| `func_00179030` | `Animation_GetListItemPosition` | `W6ListController_GetItemPosition` | c040 a-F03/c040 a-F04, c040 b-F01 |
| `func_00179090` | `QuestionItem_GetFirstTable3Text` | `MenuItem_GetTable3FirstEntry` | c040 a-F04: QuestionItem_ prefix on MenuItem |
| `func_00179148` | `UserSave_GetFlagBit0` | `UserSave_IsFlag01Set` | c040 b-F04: parallel to UserSave_SetFlag01 / IsFlag20Set |
| `func_0017a034` | `VisualOwner_DispatchNumberByFormat` | `W11jVisualOwner_SetNumber` | c040 a-F04: VisualOwner_ prefix; mechanics-only name |
| `func_0017a210` | `Animation_GetBoundState` | `AnimationState_GetBoundState` | c040 b-F04: Animation_ vs AnimationState_ |
| `func_0017a71c` | `Display_SetSlotEnabled` | `TopBgPanel_SetSlotEnabled` | one prefix per receiver type (TopBgPanel) |
| `func_0017a9b4` | `Display_SetSlotsActiveWithNames` | `TopBgPanel_SetAllSlotsEnabled` | one prefix per receiver type |
| `func_001810e4` | `Display_SetBindingTextureModeTo2` | `Display_SetBindingTextureMode2AndUnbind` | c040 a-F06: parallel to Display_SetBindingTextureMode3; names the unbind |
| `func_001815a8` | `Display_SetScreenIndexAndInsertIfUnqueued` | `Display_AttachToLayer` | mechanics-only name |
| `func_00190b1c` | `QuestionBank_SetCategoryItemRect` | `QuestionBank_SetCategoryItemValues` | c040 name 'Rect' contradicted by the readers |
| `func_001a7494` | `MyKankenScene_SelectDisplayForSelection` | `MyKankenScene_SelectDisplayForKind` | c040 b-F04: parallel to TrainingScene_SelectDisplayForKind |
| `func_001a78a4` | `MyKankenScene_UpdateControls15And16ByXBounds` | `MyKankenScene_UpdateScrollControls` | c040 b-F04: twin naming |
| `func_001aced0` | `SelectionSet2_ClearCells` | `SelectionSet2_Dtor` | component destructor style |
| `func_001ad288` | `W6HandlePanel10_ReleaseSlots` | `W6HandlePanel10_Dtor` | component destructor style |
| `func_001adabc` | `TitleScreenScene_DeactivatePanel` | `W19SelectionPanel_Deactivate` | one prefix per receiver type (W19SelectionPanel) |
| `func_001af154` | `ProgressPanel_UpdateSlot3DisplayWithPercentage` | `ProgressPanel_SetPercentage` | mechanics-only name |
| `func_001af258` | `Display_SetFourSlotsActive` | `ProgressPanel_SetAllSlotsEnabled` | one prefix per receiver type |
| `func_001b3c0c` | `DevStub19Scene_StepSliderClamped` | `AnimationState_AddToCurrent` | one prefix per receiver type (was DevStub19Scene_) |
| `func_001b3f04` | `AnimationState_UpdateNextTouchAndStep` | `AnimationState_UpdateNextTouch` | twin naming with 0x1b405c |
| `func_001b405c` | `AnimationState_UpdateFromPrevTouch` | `AnimationState_UpdatePrevTouch` | twin naming with 0x1b3f04 |
| `func_001b41b8` | `Scene_ReleaseAnimationComponent` | `AnimationState_ReleaseResources` | component-release family style; Scene_ prefix on AnimationState |
| `func_001b5a28` | `DictionaryWidget_SetSlot7Active` | `CharacterPanel_SetSlot7Active` | c040 b-F04: DictionaryWidget_ prefix on CharacterPanel |
| `func_001b5c88` | `QuestionHandwriting_IsPanelAnimationPlaying` | `CharacterPanel_IsModeSlotAnimationPlaying` | c040 b-F04: QuestionHandwriting_ prefix on CharacterPanel |
| `func_001b5ddc` | `QuestionChoice_DeactivateSlots8And9` | `CharacterPanel_DeactivateModeSlots` | c040 b-F04: QuestionChoice_ prefix on CharacterPanel |
| `func_001b64b0` | `Scene_ReleasePairCollection` | `TransitionController_ReleaseResources` | PairCollection's existing names use TransitionController_; component-release family style |
| `func_001b6c90` | `MenuOptionGroup_InitDisplays` | `MenuOptionGroup_CreateTopDisplays` | twin of 0x1b7e9c; c040 b-F05 move |
| `func_001b6d2c` | `Title_RequestArchiveDescriptorTable` | `MenuOptionGroup_RequestTopDescriptorTable` | c040 b-F04: Title_ prefix on MenuOptionGroup |
| `func_001b7598` | `ChoiceCollection_CallWithZeroAtFourIndexOffsets` | `ChoiceCollection_DeactivateAllChoices` | c040 b-F04 mechanics-only name; the four ids per choice are the ones ChoiceCollection_SetSelected also resets |
| `func_001b7cf8` | `ChoiceCollection_ClearEntries` | `ChoiceCollection_Dtor` | component destructor style (siblings _ZN14PairCollectionD1Ev, _ZN16ScalarCollectionD1Ev) |
| `func_001b7e9c` | `Display_AssignMissingHandleObjects` | `MenuOptionGroup_CreateBottomDisplays` | c040 b-F04: Display_ prefix on MenuOptionGroup; twin naming |
| `func_001bbdd4` | `IdiomDictionaryScene_UpdateOptionsState` | `IdiomDictionaryScene_UpdateOptionsMenu` | parallel to KanjiDictionaryScene_UpdateOptionsMenu (same options-menu state machine) |
| `func_001bdb70` | `AbilityDetourScene_StepModes3To5` | `AbilityDetourScene_UpdateTransition` | mechanics-only name; parallel to NameEditScene_UpdateTransition |
| `func_001c0f5c` | `ExamScene_ReleaseWidgetSlots` | `ExamResultIconSlots_ReleaseResources` | c040 a-F05 teardown family; c041 retyped the receiver as ExamResultIconSlots, so the name takes that type's prefix |
| `func_001c13f4` | `W18WideDisplayCollection_ReleaseHandleObjects` | `W18WideDisplayCollection_ReleaseResources` | c040 a-F05 teardown family style |
| `func_001c1600` | `PromptManager_ReleaseHandle0ObjectsAndDescriptorTable` | `PromptManager_ReleaseResources` | c040 a-F05 / c040 b-F05 |
| `func_001c16e8` | `CreditsScene_RequestDescriptorTable` | `PromptManager_RequestDescriptorTable` | one prefix per receiver type |
| `func_001c1794` | `PromptManager_MaybeApplyNameTableThenSetDelay` | `PromptManager_ResetPrompt` | mechanics-only name |
| `func_001c1924` | `PromptManager_IsHandle0Object0AnimationNotReportedPlaying` | `PromptManager_IsAnimationFinished` | mechanics-only name |
| `func_001c1abc` | `W17SmallCollection_ClearHandleObjects` | `W17SmallCollection_ReleaseResources` | c040 a-F05 teardown family style |
| `func_001c1dc4` | `ExamScene_RequestDescriptorTable` | `ExamScene_RequestNewIconDescriptorTable` | request/release family style |
| `func_001c1e6c` | `Display_UpdateSlotAndMaybeApplyNameTable` | `ExamScene_SetNewIconActive` | mechanics-only name; owner by its descriptor table |
| `func_001c29ac` | `W6DisplayCollection_ReleaseAndClearGroup0Objects` | `W6DisplayCollection_ReleaseResources` | c040 a-F05 teardown family style |
| `func_001c2a34` | `MainMenuScene_PopulateDisplayObjectSlots` | `W6DisplayCollection_CreateCalendarObjects` | one prefix per receiver type (W6DisplayCollection) |
| `func_001c2b9c` | `Display_SetCollectionActive` | `W6DisplayCollection_SetActive` | one prefix per receiver type |
| `func_001c2d74` | `MainMenuScene_ReleaseResourceHandles` | `W17WideCollection_ReleaseResources` | c040 a-F05: MainMenuScene_ prefix on W17WideCollection |
| `func_001c3010` | `TimedDisplayController_ClearSlots` | `TimedDisplayController_Dtor` | component destructor style |
| `func_001c31c0` | `UserSelectScene_ReleaseSlotAssetsAndDescriptorTable` | `UserSelectScene_ReleaseTopResources` | c040 b-F04: twin naming |
| `func_001c32c8` | `UserSelectScene_RequestDescriptorTable` | `UserSelectScene_RequestTopDescriptorTable` | twin naming (top table bss_00290fc4) |
| `func_001c32f4` | `UserSelectScene_ShowSlotAtPosition` | `UserSelectScene_ShowTopSlotAtPosition` | twin naming (top table bss_00290fc4) |
| `func_001c3618` | `UserSelectScene_ReleaseSlotAssets` | `UserSelectScene_ReleaseBottomResources` | c040 b-F04: twin naming |
| `func_001c3670` | `UserSelectScene_CreateSlotAssets` | `UserSelectScene_CreateBottomSlotAssets` | twin naming (bottom table bss_00290f8c) |
| `func_001c3854` | `UserSetupScene_ReleaseSlotAssets` | `UserSetupScene_ReleaseTopResources` | c040 b-F04: twin naming |
| `func_001c42e8` | `UserSetupScene_ReleaseAssets` | `UserSetupScene_ReleaseBottomResources` | c040 b-F04: twin naming |
| `func_001dcbd4` | `TextResource_GetEntryAttributes` | `ArchiveJiten_GetEntryAttributes` | r2 b-F04: the receiver `W11TextResource` carries only `ArchiveJiten_` names |
| `func_001dcebc` | `PackedRecordSet_IsStateOne` | `ArchiveJiten_IsSecondaryPending` | existing names on PackedRecordSet use ArchiveJiten_ for load state; twin of ArchiveSiken_IsEntryPending |
| `func_001dd3a4` | `CategoryConfig_FindItemIndexByKind` | `QuestionBank_FindCategoryItemIndex` | c040 b-F04: CategoryConfig_ prefix on the QuestionBank table |
| `func_001dd44c` | `QuestionCategoryConfig_GetModeValue` | `QuestionBank_GetCategoryItemLimit` | c040 b-F04: QuestionCategoryConfig_ prefix; 'ModeValue' vague |
| `func_001dd4f8` | `ItemPageSet_ForwardGroupIndexVariant` | `ItemPageSet_GetPatternItemTotal` | c040 b-F04: mechanics-only name |
| `func_001e5904` | `RadarChart_GetVertexPosition` | `RadarWidget_GetVertexPosition` | c040 b-F04: RadarChart_ prefix on RadarWidget |
| `func_001e59d4` | `RadarWidget_CallAndClearChartBufferSlots` | `RadarWidget_ReleaseChartBuffers` | c040 b-F04 mechanics-only name; releases the two buffers RadarWidget_InitChartBuffers creates |
| `func_001e5b30` | `Display_ConfigureTexturedQuad` | `ResourceEvent_ConfigureTexturedQuad` | one prefix per receiver type (ResourceEvent_Release); parallel to ResourceEvent_CreateTexturedQuad |
| `func_001e5ce0` | `ItemPageSet_SumPerPageResults` | `ItemPageSet_CountSetFlags` | 'Results' unsupported; parallel to ItemPage_CountSetFlags |
| `func_001e8810` | `ListController_ReleaseGroupItems` | `W6ListController_ReleaseList` | c040 a-F04, c040 b-F01: ListController_ prefix |
| `func_001e89e8` | `ListController_ApplyItemNameTable` | `W6ListController_ApplyItemNameTable` | c040 a-F04, c040 b-F01 |
| `func_001e958c` | `ListController_ReleaseAllGroupItems` | `W6ListController_ReleaseAllLists` | c040 a-F04, c040 b-F01 |
| `func_001e96d4` | `W6ListController_StartListMotion` | `W6ListController_StartListMotionX` | c040 a-F04, c040 b-F01: axis was missing |
| `func_001e9754` | `W6ListController_PlayListMotion` | `W6ListController_StartListMotionYRange` | c040 a-F04, c040 b-F01: parallel to StartListMotionY; sets the vertical flag 0x20 |
| `func_001e981c` | `W6ListController_SetListItemValue` | `W6ListController_SetItemValue` | c040 a-F04, c040 b-F01 (prefix kept); side effect on selected stated |
| `func_001e9af8` | `ListItem_UpdatePointerInput` | `W6ListItem_UpdatePointerInput` | prefix matches the W6ListItem type and the W6ListController family |
| `func_001e9e7c` | `W6ListController_CallHelperForIndices0To19` | `W6ListController_UpdateAllLists` | c040 b-F04: mechanics-only name |
| `func_001e9f70` | `ListController_ClearAllSlots` | `W6ListController_Dtor` | c040 a-F04, c040 b-F01 + destructor family style (_Dtor) |
| `func_001eaf84` | `DisplaySet_SetY` | `DisplaySet_SetPositionY` | c040 a-F06: parallel to DisplaySet_SetPositionX |
| `func_001ebca0` | `Display_FlushPendingUpdate` | `Scene_FlushPendingDisplayUpdate` | one prefix per receiver type (ScreenResourceManager has Scene_ReleaseComponents); the owner argument is unused |
| `func_00213798` | `MenuCalendar_InitPaneDescriptors` | `MenuCalendar_InitNameTables` | parallel to the other NameTable initializers (QuestionScrollbar_InitNameTables) |
| `func_0021521c` | `NameTable_InitCmnNumLv00Entries` | `UserSelectScene_InitNameTables` | r2 b-F04: static-initializer siblings take the table owner (`MenuCalendar_InitNameTables`, `QuestionScrollbar_InitNameTables`); `UserSelectScene_Enter` requests this table through `func_001c3ce0` |

### Names dropped (`59`)

`57` are NintendoWare or CTR-SDK library internals, or functions in their code paths that are not clearly game logic, held for
native names; `2` are generic-prefix names on address-named types (`Handle_SetSlotToMinusOne`, `Widget_IsFirstDisplayObjectAnimPlaying`).
Moves of units whose only name is dropped are undone. `26` rows are new in r4 (reason starts `r3 a-`/`r3 b-` or `r4 sweep`).

| Function | c040 name | Why |
| --- | --- | --- |
| `func_0010d644` | `Viewport_BuildAndPassTargetSizedRect` | r3 `Viewport_BindTargetWithFullViewport`; r4 sweep: the shape of `nw::gfx::RenderContext::SetRenderTarget(IRenderTarget*)` [INFERENCE]: a whole-target viewport (depth 0 to 1, zero-sized for a null target) passed to `func_00116400`, which sits between `nw::gfx::FragmentLight::DestroyResFragmentLight` and the `nw::gfx::ShaderProgram` constructor. A NintendoWare gfx internal; move undone |
| `func_0010dd88` | `RendererState_Init` | r4 sweep: resolves the `79` layout shader uniforms named in `data_00242e48` (`uProjection`, `uModelView`, `uTexMtx0`-`2`, `uFrameSpec`, `uRcpTexSize0`, `dmp_TexEnv[*]`) and creates the two quad buffers through `func_00116c1c`: the `nw::lyt` graphics-resource set-up [INFERENCE]; move undone |
| `func_0010de68` | `ShaderResource_SetupByKind` | r4 sweep: builds the `aVertexIndex` layout programs (kinds 2 and 3), sets up the text-writer program (kind 1, `func_00116f40`) and allocates through `nw::lyt::Layout::AllocMemory`; library shader set-up, not clearly game logic; move undone |
| `func_00116f40` | `ShaderConfiguration_SetupProgram` | r4 sweep: directly follows the `nw::font::RectDrawer` constructor; creates a program from a binary shader, binds `aPosition`/`aPositionZ`/`aColor`/`aTexCoord`, generates one texture and caches `35` uniforms: the shape of `nw::font::TextWriterResource::InitResource` [INFERENCE]; never moved |
| `func_001175f4` | `ShaderConfiguration_Release` | r4 sweep: disables vertex attributes 0-3, deletes the texture, clears the initialized flag, calls `glUseProgram(0)` (`func_00197c68`) and deletes the program: the `TextWriterResource::Finalize` shape [INFERENCE]; never moved |
| `func_00117684` | `ShaderConfiguration_ReleaseResources` | r3 `ShaderConfiguration_Dtor`; r4 sweep: the destructor of the same text-writer object with the Finalize body inlined; move undone |
| `func_0011774c` | `OwnerIdentifierRegistry_Remove` | r4 sweep: its only caller `func_00108f24` is the graphics-memory free callback whose address `GraphicsSystem_Initialize` loads (it frees through `CTR_FND_ExpHeapFree`); allocator bookkeeping of the CTR-SDK demo memory-manager shape [INFERENCE], not clearly game logic; never moved |
| `func_001267f4` | `AttributeCursor_GetRecordChildCount` | r3 b-F06(a): follows `src/sdk2/func_001267c0.c`, the `AttributeCursor` creator (sdk profile); `AttributeCursor` is also a receiver of SDK units; its caller `func_00111af4` is AddOnContent worker code; it sits in `src/engine/system/` since an earlier checkpoint and is not moved here |
| `func_0012f84c` | `GraphicsContext_WaitForCompletion` | SDK graphics internal: its only caller is src/sdk/gx/gsp_wait_interrupt_relay.c; held for the native-name pass, move undone |
| `func_001409c0` | `DisplayBindingTarget_GetFrameCount` | NW4C layout-library internal: returns the frame size of the animation resource at +0x0C of an object whose +0x10 is the current frame, the nw::lyt::AnimTransform layout used by game code through DisplayBinding targets. Held for native names |
| `func_00148304` | `ServiceWorkers_DestroyThreadMembers` | sweep (r2 b-F01): the destructor of the NDSP worker singleton (two `ThreadHandle` members closed with `svcCloseHandle`); its only reference is a literal in the singleton getter `func_00182f88`, whose users are the `src/sdk/snd/ndsp_worker_*` units, `src/nw4c/snd/snd_func_00131304.c` (through `func_00148210`) and `func_0014852c`, which `nw::snd::internal::driver::SoundThread::CreateSoundThread` calls. A NintendoWare/SDK sound-stack internal, held for native names; move undone |
| `func_0014b5d8` | `DeferredQueue_InsertEntry` | r2 b-F01: `nw::snd::SoundPlayer::detail_AppendPlayerHeap`. It sits between `SoundPlayer::SetPlayableSoundCount` (`0x14b58c`) and the `SoundPlayer` constructor (`0x14b60c`); its only caller, `func_00148dc4`, builds the `SoundPlayer` and `PlayerHeap` pair it passes, and it calls `nw::ut::internal::LinkListImpl::insert`. `DeferredQueue` is a synthetic header type shadowing the NintendoWare class. Held for the native name; move undone |
| `func_001543b8` | `InputSession_DispatchBlockCallback` | c040 a-F01: NDSP AUX callback dispatcher; its sdk/snd siblings are held for native names, so the name is dropped and the unit stays in its legacy folder |
| `func_0016cb6c` | `RenderResourceGroup_SetVtableAndFinalize` | r3 `RenderResourceGroup_Dtor`; r3 b-F06(b): the shape of the CTR-SDK demo `DisplayBuffers` destructor [INFERENCE]; its one-slot vtable `data_00224e04` lies in the NintendoWare vtable range of `docs/SUBSYSTEMS.md`; never moved |
| `func_0017a518` | `Layout_SetParameterColorRgba` | r4 sweep (r3 b-F06(c)): stores `colors[0]` of a `LayoutParameterBase` (the `nw::font::CharWriter` layout) and calls `func_0017a558` (`CharWriter::UpdateVertexColor` shape [INFERENCE]); its context argument is unused and its byte-identical twin `func_0017a5b0` is unnamed; not clearly game logic; the unit was never moved |
| `func_0017e634` | `ObjectManager_UnlinkActiveEntry` | NW4C sound-library internal: the ObjectManager active list is unlinked for the nw4c/snd sound players (func_00150658, SequenceSoundPlayer_InvalidateData); held for the native-name pass like its siblings, move undone |
| `func_00182744` | `Engine_CopyBytesIfNonZero` | sweep (r2 b-F01): SDK graphics internal: its only caller `func_0013d06c` is reached from `func_0013d560`, which also calls `src/sdk/gx/gx_gl_flush_dirty_state.c`; the byte copy is a helper of the nngx GL state code. Held for native names |
| `func_00183234` | `AllocatorBase_Destruct` | sweep (r2 b-F01): SDK `fnd` heap-base destructor: `AllocatorBase` is defined in `include/game/exp_heap.h`, the header `docs/subsystems/ctr-sdk.md` lists for the SDK `fnd` module (50 units); it installs the base vtable, panics on outstanding allocations or children and unlinks the child list. Held for native names |
| `func_00185ba0` | `BaseObject_SetVtable` | NW4C sound-library internal: the first slot of the nw::snd::internal::Task vtable (named by c043-r3) and it stores that vtable, i.e. a base destructor. Held for native names |
| `func_0018d280` | `VramAllocator_AllocateSlot` | r4 sweep: VRAM bank allocator behind the graphics-memory allocation callback `func_00107dec` (through `func_001177a0` / `func_001177fc`) and texture upload (`func_00149494`); demo memory-manager shape [INFERENCE], not clearly game logic. The name also appears in a comment of its accepted source and in its accepted file name `src/engine/system/vram_allocator_allocate_slot.c`, both from before c040 and unchanged here; never moved |
| `func_0018d894` | `Renderer_CallEnd` | r3 `Renderer_End`; r4 sweep (r3 a-F11): calls an object's command-writer virtual between `func_0018d8d4` (reads the command-buffer cursor `data_00242fc8`) and `func_0018d8c4` (stores it); it sits between `nw::ut::internal::LinkListImpl::erase` and `gx_gl_buffer_data`, and its caller `func_00105444` also calls `func_0010d644`; library command-buffer code, not clearly game logic; never moved |
| `func_00192afc` | `CTR_ERR_ThrowFatalResult` | r4 sweep: CTR-SDK `err` internal (result-level test, the global `FatalErrorInfo`, `CTR_ERR_ConnectAndThrow`) whose callers are mostly `src/sdk/apt`, `nim` and `snd` units; `ThrowFatalResult` is neither an IPC command nor an upstream spelling; move undone |
| `func_00193120` | `PackageView_GetFilePathLength` | r3 b-F06(a): accessor in the `0x193110`-`0x193420` run with `src/sdk/fs/fs_service_object_dispatch_attr.cpp`; its callers `func_00109a48`, `func_0010b200` and `func_00111f2c` are AddOnContent worker code; game ownership not shown; never moved |
| `func_001932d8` | `SizedBufferHandle_GetSize` | r3 b-F06(a): same run as `PackageView_GetFilePathLength`; its only caller is the AddOnContent worker `func_00109a48`; game ownership not shown; never moved |
| `func_00193620` | `Matrix34_GetIdentity` | r3 a-F03 / b-F05: the out-of-line copy of the SDK math header inline `MTX34` identity [INFERENCE]; held for the native `nn::math` name; move undone |
| `func_00194d58` | `FileHandle_CallThenClearFieldsIfNonzero` | r3 `FileHandle_Release`; r3 b-F04: the Finalize of a CTR-SDK add-on-content file object [INFERENCE] (its open method `func_00194dac` queries AM DLC tickets and maps FS results); never moved |
| `func_001950ec` | `ReadResultState_Init` | r3 b-F04: the constructor of the same add-on-content file object; it sits in `src/engine/system/` since an earlier checkpoint and is not moved here |
| `func_0019b988` | `RenderResourceGroup_Initialize` | r3 b-F06(b): the shape of the CTR-SDK demo `DisplayBuffers::Create` [INFERENCE] (count must be 2, `nngxActiveDisplay`, display-buffer storage loop, `DisplayEnv(0, 0)`); it sits in `src/engine/graphics/` since an earlier checkpoint and is not moved here |
| `func_0019dd28` | `HeapArena_CallHeapHelperAndClearSignatureIfNonzero` | r3 `HeapArena_Finalize`; r3 a-F02 / b-F02: the CTR-SDK `fnd` expanded-heap Finalize [INFERENCE]; its Initialize twin `func_0019dd00` is accepted in `src/sdk/fnd/`; move undone |
| `func_0019df08` | `Mem_ZeroBytes` | r4 sweep: generic byte-zero helper placed among the CTR-SDK `os` functions (`CTR_OS_ThreadStart`, `CTR_OS_LightEventInitialize`) and called from the AddOnContent file-object paths (`func_001081fc`, `func_00109808`, `func_0010ad48`); not clearly game logic; never moved |
| `func_0019f518` | `IdentifierRegistry_Remove` | r4 sweep: the same allocator bookkeeping: its callers are `func_00108f24` and `func_001176e0`, both of which free through `CTR_FND_ExpHeapFree`; never moved |
| `func_001ace94` | `Widget_IsFirstDisplayObjectAnimPlaying` | r2 b-F04: generic `Widget_` prefix on the address-named type `Widget1ace94` (the ground on which `Handle_SetSlotToMinusOne` was dropped); its only purpose is a call of `Display_IsAnimationPlaying` on the first display object. The unit stays at `src/game/menu/menu_widget_is_anim_done.c` |
| `func_001b7308` | `JoinedHandleOwner14_CloseCompletionHandle` | r3 `JoinedHandleOwner14_Dtor`; r4 sweep: the body is the SDK thread teardown (join through `func_0019df84`, which `nw::snd::internal::TaskThread::Destroy` and the SDK `OwnedHandle` destructor also call, then `svcCloseHandle`) on a type from `include/game/waitable_handle.h`, a header `docs/subsystems/ctr-sdk.md` lists for the SDK; move undone |
| `func_001bba58` | `JoinedHandleOwner18_CloseCompletionHandle` | r3 `JoinedHandleOwner18_Dtor`; r4 sweep: twin of `func_001b7308` (same SDK thread teardown, `waitable_handle.h`); move undone |
| `func_001c4484` | `Handle_SetSlotToMinusOne` | address-named type Handle1c4484 (slot = -1 initializer) gives no recoverable purpose; generic Handle_ prefix; name dropped, move undone |
| `func_001c4b74` | `FileSession_SetSize` | r2 a-F06 / b-F02: slot `0x223b00`-`0x223b24` of the vtable at `data_00223af4` of `FileSessionObject`; its constructor and destructor are accepted under `src/sdk/`, and the slots wrap `FSFILE_*` IPC calls on a pooled fs session object (pool `bss_004b1d28`). A CTR-SDK `fs` internal, held for native names; the unit was never moved |
| `func_001c4b9c` | `FileSession_OpenLinkFile` | r2 a-F06 / b-F02: same vtable as `FileSession_SetSize` (`0x223b00`-`0x223b24`) |
| `func_001c4bbc` | `FileSession_SetPriority` | r2 a-F06 / b-F02: same vtable as `FileSession_SetSize` (`0x223b00`-`0x223b24`) |
| `func_001c4bdc` | `FileSession_CloseAndRelease` | r2 a-F06 / b-F02: same vtable as `FileSession_SetSize` (`0x223b00`-`0x223b24`); it also returns the object to the pool |
| `func_001c599c` | `AudioChannelState_MarkDirtyIfSlotPendingAndStateNot3` | sweep (r2 b-F01): the `nn::snd` `VoiceImpl` function that `nn_snd_Voice_AppendWaveBuffer` (`0x1c5994`, "forwarder to VoiceImpl (0x1c599c)") forwards to; it locks `CTR_OS_MutexLock`. A CTR-SDK sound internal, held for native names |
| `func_001cf1cc` | `Layout_SetColorEntry` | NW4C layout-library internal: a slot of the nw::lyt::Picture vtable (named by c043-r3) between its destructors and nw::lyt::Pane::SetColorElement. Held for native names; move undone |
| `func_001d2204` | `RenderCompleteLifetime_DeletingDtor` | NW4C sound-library internal: a deleting destructor in the nw::snd vtable block after SoundDataManager's, next to SoundArchivePlayer::detail_SetupSound (named by c043-r3). Held for native names; move undone |
| `func_001d2be8` | `ProgressCounters_StepAll` | NW4C sound-library internal: the same slot of the nw::snd::internal::BasicSound, SequenceSound and WaveSound vtables (named by c043-r3). Held for native names; move undone |
| `func_001d2fe8` | `ExtendedTimedState_Tick` | NW4C sound-library internal: a slot in the nw::snd sound vtable block that starts at BasicSound's (named by c043-r3); it calls 0x1d2be8 first. Held for native names; move undone |
| `func_001d4b88` | `Animation_UpdateTrack` | NW4C sound-library internal: the sequence-track tick (five move-value counters, a wait counter, a virtual parse step capped at 10,000 iterations) declared in game/sequence.h, between nw::snd::internal::driver::SequenceTrack members named by c043-r3. Held for native names |
| `func_001d5c10` | `Operation_Stop` | NW4C sound-library internal (Operation in include/game/object_manager.h, sibling of the nw4c/snd operations); held for the native-name pass, move undone |
| `func_001d5c50` | `SceneToggle_SetEnabled` | NW4C sound-library internal: a slot of the nw::snd::internal::driver::WaveSoundPlayer vtable (named by c043-r3) after WaveSoundPlayer::Start; it calls nw::snd::internal::driver::Voice::Pause. Held for native names; move undone |
| `func_001d995c` | `CleanupRegistry_AllocWithCallback` | NW4C sound-library internal: its only caller is nw::snd::SoundHeap::Alloc (named by c043-r3), which passes its frame-heap member; it allocates from that heap and registers a dispose callback. Held for native names; move undone |
| `func_001d99cc` | `HeapStorage_Destroy` | NW4C sound-library internal: tears down the same frame-heap struct (calls nw::ut::FrameHeap::Destroy, named by c043-r3). Held for native names; move undone |
| `func_001da0e0` | `Layout_ResetDrawGeometry` | sweep (r2 b-F01): nw::lyt internal: its only caller `func_001cf6dc` is called only by `nw::lyt::TextBox::MakeUniformDataSelf` (`0x1f153c`, named by c043) and itself calls the `src/nw4c/lyt/` function `func_00216670`. Held for native names |
| `func_001da0fc` | `Layout_SetScaleRelativeToSurfaceSize` | sweep (r2 b-F01): nw::lyt internal: its only caller `func_001cf504` is called only by `func_001cf6dc`, the `TextBox::MakeUniformDataSelf` helper above. Held for native names |
| `func_001ef9d8` | `FileSession_GetSize` | r2 a-F06 / b-F02: same vtable as `FileSession_SetSize` (`0x223b00`-`0x223b24`) |
| `func_001f0000` | `Layout_GetAnimationStatusFlags` | NW4C font-library internal: a slot of both nw::font::ResFontBase-derived vtables (named by c043-r3), after IsLinearFilterEnableAtLarge. Held for native names; move undone |
| `func_001f1890` | `OptionalVoiceMode_GetActiveMode` | NW4C sound-library internal: a slot in the nw::snd sound vtable block that starts at BasicSound's (named by c043-r3). Held for native names; move undone |
| `func_001f281c` | `PackedRecordSet_ReadRecord` | NW4C sound-library internal: its only caller is src/nw4c/snd/snd_stream_load_seek_info.c (stream seek-info reader); held for the native-name pass, move undone |
| `func_001f4d38` | `IndexedSlots_ExchangeSlot` | NW4C sound-library internal: a slot of nw::snd::SoundDataManager's secondary vtable (named by c043-r3); it swaps a file-table entry. Held for native names; move undone |
| `func_0020e32c` | `ServiceRuntime_InitResult` | r3 `ServiceStartupState_InitResult`; r3 a-F01 / b-F03: the static initializer of the CTR-SDK `fs` add-on-content report record `bss_0049f000` (the `result` the accepted `src/sdk/fs/fs_aoc_format_report.c` reads); move undone |
| `func_00215eac` | `SignalCallback_SignalEvent` | sweep (r2 b-F01): CTR-SDK notification internal: the signal slot (vtable cell `0x223ccc`) of the five `ServiceRegistration` objects `bss_004b1c4c`-`bss_004b1c9c`; `src/sdk/fs/fs_subscribe_card_notification_a.c` and `_b.c` pass two of them (`bss_004b1c88`, `bss_004b1c74`) to the subscribe call `func_0019ed2c`, and it only tail-calls `CTR_OS_LightEventSignal`. Held for native names; move undone |
| `func_00216130` | `RuntimeFinalizer_SetVtable` | r3 `RuntimeFinalizer_Ctor`; r3 b-F01: the constructor of `nw::font::TagProcessorBase<wchar_t>` [INFERENCE] (vtable `data_00223d80` in the NintendoWare vtable range; slots `Process` and `CalcRect` handle tab and line feed); never moved |

### Evidence changes with spelling retained

- `WidgetSlot_SetPositionXY` (`func_0016c020`): evidence tidied with the type mapping.
- `W6ListController_SetItemEnabled` (`func_00179d48`): c040 a-F07: type mapping was wrong.
- `TextChoices_GetEntryByCategoryAndKind` (`func_00177bcc`): the ignored argument has the seq 35 prompt-table type.
- `CharacterPanel_SelectModeSlot` now cites `CharacterPanel_SetSlotActive`. Caller-label and path updates do not change the behaviour described.
- `DictionaryControl_SetSlotActive` (`func_0016ff68`): only the appendix statement changed (r2 a-F01); its `config/names.json` evidence is as in r2.
- `W11jVisualOwner_LayoutNodeRow` (`func_001ea6d8`): the evidence now states the `formats[index].kind == 0` condition (r3 a-F05).
- `TopBgPanel_Dtor` (`func_0015eba4`, accepted, renamed here): the evidence now states that each slot is freed through
  `Engine_DeleteWrapper` and `slots[index]` is nulled (r3 a-F05).

Names by folder of the defining source (after this checkpoint):

| Folder | Names |
| --- | ---: |
| `src/engine/layout/` | 82 |
| `src/game/common/` | 56 |
| `src/game/question/` | 29 |
| `src/game/record/` | 19 |
| `src/game/user/` | 19 |
| `src/game/scenes/` | 15 |
| `src/game/exam/` | 9 |
| `src/game/extra/` | 9 |
| `src/game/menu/` | 9 |
| `src/engine/graphics/` | 8 |
| `src/game/title/` | 8 |
| `src/engine/scene/` | 7 |
| `src/engine/system/` | 7 |
| `src/game/dictionary/` | 7 |
| `src/sdk/snd/` | 7 |
| `src/game/training/` | 6 |
| `src/checkpoint10/` | 3 |
| `src/game/mykanken/` | 3 |
| `src/game/ability/` | 2 |
| `src/wave18/` | 2 |
| `src/checkpoint15/recon-small/` | 1 |
| `src/engine/archive/` | 1 |
| `src/engine/audio/` | 1 |
| `src/hwr/` | 1 |
| `src/large/` | 1 |
| `src/sdk/fs/` | 1 |
| `src/wave20/` | 1 |
| `src/wave6/` | 1 |
| **Total** | **315** |

### Known naming limits

- `Display_SetRotation` (`0x181700`) and `Display_SetPosition` (`0x1816c0`) are accepted names; the type-6 position path
  (`DictionaryControl_SetSlotPosition`, `W6ListController_SetItemPosition`, `WidgetSlot_SetPositionXY`) passes the x/y/z
  position to `Display_SetRotation`, and `Scene_FlushPendingDisplayUpdate` passes position to `0x181700` and rotation to
  `0x1816c0`. The two accepted names look swapped; the evidence here states what is passed, and the accepted names are left
  for a later names pass.
- A few names stay mechanical because the source shows no purpose for the field they set or the value they map:
  `CharacterPanel_UpdateSlot9FlagBit0`, `W11jItemController_UpdateRecordFlagBit0`, `CharacterPanel_UpdateSlot7FlagAndZ`,
  `W11jItemController_IsRecordInState4` (no credited reader gives the bit or state a meaning), and, from r2 b-F06,
  `MyKankenScene_GetSelectionPlusOne`, `TrainingScene_GetSelectionPlusTwo`, `W6ListController_SetRefreshingFromInvertedInput`,
  `CharacterPanel_SetSlot7State` and `ExamScene_SelectResourceAndApplyNumberFields`. Their statements are accurate.
- Two accepted names from earlier checkpoints, `_ZN15EventDispatcher8dispatchEP11RoutedEvent` (`0x1f1800`) and
  `_ZN10EventRoute8dispatchEP11RoutedEvent` (`0x1f4dd8`), sit in the vtable block of `nw::snd::SoundDataManager` named by
  c043-r3, so they are probably NintendoWare members too. They are not changed here.
- The `8` `CTR_<MODULE>_<Command>` wrapper names (`CTR_DSP_*` and `CTR_FS_IsSdmcDetected`) follow the accepted convention for SDK service
  wrappers ([Library-Internal Sweep](#library-internal-sweep-nintendoware-and-ctr-sdk)); a native-name pass may replace them with exact upstream names.
- `11` of the dropped functions already sit in `src/engine/` at their seq 35 paths, placed there by earlier checkpoints:
  `src/engine/graphics/gfx_shader_program_build.c` (`func_00116f40`), `gfx_shader_uniform_bind_a.c` (`func_001175f4`),
  `render_resource_group_init.c` (`func_0019b988`); `src/engine/system/sys_func_0011774c.c`, `resource_pub_attr_cursor_get.c`
  (`func_001267f4`), `vram_allocator_allocate_slot.c` (`func_0018d280`; its file name and a source comment spell the dropped label),
  `resource_pub_package_view_reset.c` (`func_00193120`), `sys_func_001932d8.c`, `sys_func_001950ec.c`, `sys_func_0019df08.c` and
  `sys_func_0019f518.c`. This checkpoint does not move or edit them (no unit is moved into `src/engine` or `src/game` for a
  library function); a later rehome can move them under `src/sdk/` or `src/nw4c/` with their native names.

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
The other `100` moved units use no extension. `20` units / `22` functions; r4's undone moves took out `func_0020e32c`,
`func_0010dd88`, `func_001b7308` and `func_001bba58`.

| Function(s) | Source (after move) | Extension use |
| --- | --- | --- |
| `func_001351bc` | `src/engine/layout/resource_event_pool_destroy.c` | direct `__inline` helper(s) `release_event` |
| `func_0016e3e0` | `src/game/common/character_panel_apply_slot_name_table.cpp` | header-inlined `__forceinline` `widget_display` (`include/game/screen.h`) |
| `func_0016e7e0` | `src/game/common/character_panel_set_slot_active.c` | direct `__forceinline` helper(s) `set_widget_active` |
| `func_00120eb8` | `src/sdk/fs/fs_is_sdmc_detected.cpp` | direct `__forceinline` helper(s) `check_result`; direct `__current_pc()` |
| `func_001b54ec` | `src/game/common/character_panel_set_slots_active.cpp` | direct `__forceinline` helper(s) `widget_has_flag` |
| `func_001c3010` | `src/game/common/timed_display_controller_dtor.cpp` | direct `__inline` helper(s) `release_slot`, `reset_slot` |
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

- `7` moved functions have `8` `branchnop` / `inline_nop` rows: `func_001071cc`, `func_0010bed4`, `func_0015e684`, `func_0015e948`, `func_0016dae8`, `func_001852f4`, `func_001b695c` (2). Every moved unit's rewrite records in `pk-c040-names-rehome-r4-try1` equal its seq 35 receipt records (absolute object paths aside). No moved unit owns a removed helper, U1 removal, section rewrite or literal rebinding. r3's rows for `func_00193620` and `func_0010dd88` left with their undone moves.
- Whole candidate: `51` removed-callee records, `22` U1 removals, `22` section rewrites, `1` literal rebinding; the same counts and model selections as seq 35, and every unit's records equal seq 35's apart from absolute object paths and the link-order section index of the one literal rebinding.

## Caller-Contract Audit (`tools/argcheck.py`)

Compared the flocked composed-ledger audit against the r3 audit (`scratch/pk/c040-names-rehome-r3-argcheck.json`, itself equal to the
retained seq 35 `claude-c041-b` audit): `3,191` functions, `166` rewrite sites, `58` flagged functions, `100` issues,
`640` notes; no new findings. Exit `2` reflects unchecked coverage (`740` functions), not a clean C++ prototype audit. Every
function record's issues and notes equal r3's; the only difference is the declaring path of `func_00192afc`, back at
`src/checkpoint11/fatal_header.c`.

`29` moved functions carry `54` inherited issues; `12` carry `15` inherited notes. These rows do not introduce new contracts:

- `missing_core_parameters`: `00103258`, `00103978`, `00104dd8`, `00104f90`, `0015e684`, `0015e948`, `0016c9f0`, `00175838`, `00181448`, `001816e0`, `00181700`, `001826fc`, `001852f4`, `001852f8`, `00186944`, `00190688`, `00191134`, `00195a08`, `00195ad0`, `00195ec4`.
- `void_result_consumed`: `00103978`, `00104d30`, `00104d58`, `00105084`, `00106120`, `001071cc`, `001074d0`, `0010bed4`, `0018d074`.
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

- `accept.compose_units` over `config/matches.json` at seq 35 and this manifest gives `3,122` units and `3,191` functions. `125` move rows retire `120` source paths. Every destination's source is byte-identical to its seq 35 owner, and the `10` units restored by r4 are byte-identical to their seq 35 files.
- `tools/match.py` on each moved destination: `120/120` units, `125/125` functions MATCH at the frozen ledger profiles with v20 + `anonymous-string-records-v1`. The `29` units not moved (`10` undone by r4, `19` by r2/r3) also MATCH at their accepted paths.
- `tools/interfaces.py check --allow-unchecked-cpp` on the composed ledger: `2,133` C units checked; `989` C++ units ODR-checked only; zero disagreements and zero policy findings.
- `tools/readability_report.py --check` passes. With the composed ledger: `1,836 / 4,545` creditable functions named, `1,550 / 3,191` matched functions named, `2,317 / 3,122` units in semantic folders (`74.22%`), and `2,389 / 3,122` descriptive filenames (`76.52%`).
- `tools/argcheck.py` (machine-wide lock, composed ledger): see Caller-Contract Audit above.
- Candidate build `pk-c040-names-rehome-r4-try1` (`--fresh --jobs 6`, machine-wide heavy lock): **PASS**. All `3,191` credited functions (`435,172 B`) match; `code.bin` and ExeFS `.code` are identical to the originals. The receipt binds this tree's names overlay and its composed ledger.
- `git diff --check` clean; no ROM bytes, keys, disassembly or compilers are committed (ledgers, argcheck JSON and
  builds stay in git-ignored `scratch/` and `build/`).

## Post-review corrections (seq 36 finalize)

Both blind reviews (`claude-c040r4-a`, `claude-c040r4-b`) returned `PASS_WITH_QUALIFICATIONS` with no blocker or major finding. Corrections and open items, none with a byte effect:

- **b-F03:** the list of dropped library-function units already sitting in `src/engine/` misses two earlier drops, `func_001409c0` (`src/engine/layout/animation_resource_get_count.c`) and `func_00182744` (`src/engine/system/sys_safe_memcpy.c`); the true count is 13, not 11. Both return to library folders with a later re-homing pass.
- **b-F01 / b-F02:** `Exam_GetSelectedId` and `Exam_ClearSelectionFlag` act on the `W19SelectionPanel` component through the synthetic `SelectionOwner` view, and `ChoiceGrid_ActivateEntryObjects` acts on `W11jItemController` through the synthetic `ChoiceGridState` view; each receiver therefore carries a second prefix. They are renamed when the views are retired (c046-wave6 already retires `SelectionOwner` in favour of `W19SelectionPanel`).
- **a-F05 / b note:** the byte-identical twins `func_0010264c` (of `ResourceEventPool_Destroy`) and `func_0015d6bc` (of `Notification_Post`) are still unnamed.
- **a-F04:** three `Display_` wrapper statements say "no catalogued call site" although the preceding function falls through into each; `WindowMotion_InitDescriptorTables` also fills `data_00246a28`. Evidence wording only.
- **a-F06:** the file-rename rule does not explain why 10 `user_settings_*` files and `widget_controller_set_slot_enabled.c` keep their names; they are left as they are.
- **a-F07 / b note:** five moved units (`func_0016de90` among them) and three new names match only under the older SDK/middleware compiler profiles; both reviewers judged their bodies game or engine code.
