# Known Issues — `c039-small-wave-names-r2`

## Scope & Summary

`c039-small-wave-names-r2` is staged on main `1af762f98` (finalized seq 32, `c038-wave3-authors`; the
`c039-small-wave-names` stage `4b340d6e4` was prepared, reviewed and reverted). It is `c039-small-wave-names`
(reapplied by reverting the revert) plus the fixes for its reviews (Revisions from c039, below). It folds three
pieces of work into one checkpoint: the small-function author matches (formerly `c039-small-wave`, never
prepared), the native-port names stage (formerly `c040-port-names`, ArmDecoder's commit `acda970e1`, never
prepared; cherry-picked without conflicts), and the fixes for the c038 review comments (Revisions from c038
reviews, below). Their moves, new files and header changes do not overlap: no moved unit is a new or revised
unit, and the `10` moved units that include a changed header re-MATCH under it (below). It is composed and gated
over `config/matches.json` (seq 32: `3,156` functions / `421,208 B`) plus this checkpoint's candidates, under the
live models **`armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`**.

- **`4`** brand-new Phase 2 functions, **`+604 B`** (per-function sizes from `config/catalogue.json`): the
  remaining matched rows of four small-function authors in `scratch/claude-int/INTAKE.md` (claude-small-nm2,
  claude-small-fresh2, claude-small-nm3, claude-small-fresh), each re-verified on this checkout; most of their
  rows were already credited or dropped by c036/c038 (see Targets Not Packaged). If finalized after seq 32 as
  prepared, progress would move from `3,156 / 4,545` functions (`69.44%`) and `421,208 / 1,120,082 B`
  (`37.61%`) to **`3,160 / 4,545` (`69.53%`)** and **`421,812 / 1,120,082 B` (`37.66%`)**. These are projected
  candidate totals, not LIVE progress; the packager's candidate build `pk-c039-small-wave-names-r2-try1`
  reports exactly these credited totals (see Gates).
- **`21`** moves of accepted units (`21` functions, `1,668 B`): git renames with identical text (`100%`
  similarity); each keeps its profile and author and re-MATCHes at its new path.
- **`config/names.json`: `+148`** `[INFERENCE]` names (`3` for the collection getter, `145` native-port names),
  `0` renames, `0` removals, and `1` existing entry's `kind` corrected (`ArchiveSiken_RequestEntry`, credited
  here). Of the `145`: `59` `function` (credited, including `BootTask_LoadArchiveTocs`, credited here), `70`
  `unmatched_function`, `16` without `kind` (non-C). No source or header refers to a new name; credited units keep
  their `func_XXXXXXXX` definitions.
- **Revised existing units (`4` units, `5` functions, `796 B`, all re-MATCH):** the c038 review comments, of which
  one is a code change (`nnfont_res_font_base_char_widths.cpp` now uses the native `nw::font::CMapInfoScan` /
  `CMapScanEntry`) and the rest comments or a moved declaration (Revisions from c038 reviews).
- **Headers:** `5` modified (`command_state.h`, `selection.h`, `startup.h`, `matrix.h`, `scene_enter_decls.h`);
  no `include/nw/...` header.
- **Projected readability** (`tools/readability_report.py`, LIVE seq 32 -> after this checkpoint; not LIVE):
  semantic names for creditable functions `1,002` -> **`1,132 / 4,545`** (`22.05%` -> `24.91%`); within credited
  matches `889 / 3,156` (`28.17%`) -> `949 / 3,160` (`30.03%`); named non-C functions `15` -> `31 / 199`; named
  data/BSS addresses `192` -> `193`; units in subsystem folders `2,172 / 3,087` (`70.36%`) -> `2,180 / 3,091`
  (`70.53%`); descriptive filenames `2,247` (`72.79%`) -> `2,256` (`72.99%`).

**Review footprint: `86` function rows** = `4` new + `21` moved + `5` revised existing functions (`796 B`) + `56`
reopened unchanged R1 callers (`23,060 B`); plus the `148` name entries and the `1` `kind` correction (evidence).

### New functions

| Function | Size | Profile | Source | Author | Name |
| --- | ---: | --- | --- | --- | --- |
| `func_0011f3a8` | 268 B | `middleware` | `src/engine/archive/archive_toc_boot_step.c` | claude-small-fresh2 | `func_0011f3a8` |
| `func_0018ee88` | 56 B | `middleware` | `src/sdk/apt/apt_disable_sleep.c` | claude-small-fresh2 | `func_0018ee88` |
| `func_00171a34` | 84 B | `game` | `src/engine/archive/archive_siken_request_entry.c` | claude-small-fresh2 | `func_00171a34` (readability label `ArchiveSiken_RequestEntry`) |
| `func_001aff94` | 196 B | `game` | `src/game/dictionary/dictionary_choice_collection.cpp` | claude-small-nm3 | `func_001aff94` |
| **Total (4)** | **604 B** | | | | |

### Profiles (tested, not assumed)

Every new unit was compiled under all three frozen profiles (`game`, `middleware`, `sdk`) with the same models;
each MATCHes under exactly one:

- `func_0011f3a8`: `middleware` MATCH; `game` MISMATCH (`+0xf4`); `sdk` MISMATCH (size `0x108`/`0x10c`).
- `func_0018ee88`: `middleware` MATCH; `game` MISMATCH (`+0x8`); `sdk` MISMATCH (size `0x3c`/`0x38`). Its
  accepted APT neighbours are mixed (`func_00195e64`, `func_00115040` are `game`).
- `func_00171a34`: `game` MATCH; `middleware` MISMATCH (size `0x50`/`0x54`); `sdk` MISMATCH (size
  `0x58`/`0x54`). Its archive siblings are `game`.
- `func_001aff94`: `game` MATCH; `middleware` and `sdk` are refused by the in-place link (the ARMCC 4.1 objects
  place a `.data` section that does not reproduce the original). `game` like the accepted twin `func_001b6400`.

## Moves (`21`, from the c040 names stage)

| Function | Size | Profile | From | To | Overlay name | Source edit |
| --- | ---: | --- | --- | --- | --- | --- |
| `func_00137c84` | 80 B | `middleware` | `src/sdk/gx/gsp_ipc_00130042_get_gpu_status.c` | `src/sdk/gx/gsp_ipc_00130042_register_interrupt_relay_queue.c` | `GSPGPU_RegisterInterruptRelayQueue` | none (git rename) |
| `func_001c4ec0` | 48 B | `middleware` | `src/sdk/func_001c4ec0.c` | `src/sdk/fs/fs_file_ipc_080a0040_set_priority.c` | `FSFILE_SetPriority` | none (git rename) |
| `func_001c4ef0` | 56 B | `middleware` | `src/sdk/func_001c4ef0.c` | `src/sdk/fs/fs_file_ipc_080c0000_open_link_file.c` | `FSFILE_OpenLinkFile` | none (git rename) |
| `func_0019dfbc` | 112 B | `sdk` | `src/wave11/func_0019dfbc.cpp` | `src/sdk/misc/err_handle_failed_result.cpp` | `CTR_ERR_HandleFailedResult` | none (git rename) |
| `func_0019ecf8` | 52 B | `sdk` | `src/sdk/svc/svc_wait_apt_lock_handle.c` | `src/sdk/apt/apt_lock_and_open_session.c` | `CTR_APT_LockAndOpenSession` | none (git rename) |
| `func_0012e68c` | 296 B | `middleware` | `src/checkpoint13/language.cpp` | `src/sdk/misc/cfg_get_language.cpp` | `CTR_CFG_GetLanguage` | none (git rename) |
| `func_0012d328` | 84 B | `game` | `src/engine/system/engine_boot_wait_step.c` | `src/engine/system/boot_task_start_audio_init.c` | `BootTask_StartAudioInit` | none (git rename) |
| `func_00181250` | 48 B | `game` | `src/game/user/user_save_clear_slot.c` | `src/game/user/user_save_reset_slot.c` | `UserSave_ResetSlot` | none (git rename) |
| `func_001457d4` | 60 B | `game` | `src/checkpoint10/func_001457d4.cpp` | `src/game/user/user_save_reset_and_export_slot.cpp` | `UserSave_ResetAndExportSlot` | none (git rename) |
| `func_001e3524` | 36 B | `game` | `src/game/common/question_record_get_text_h.c` | `src/game/question/question_record_get_prompt.c` | `QuestionRecord_GetPrompt` | none (git rename) |
| `func_001e3468` | 40 B | `game` | `src/game/common/question_record_get_text_c.c` | `src/game/question/question_record_get_choice_text.c` | `QuestionRecord_GetChoiceText` | none (git rename) |
| `func_001e34ac` | 40 B | `game` | `src/game/common/question_record_get_ptr_e.c` | `src/game/question/question_record_get_choice_list.c` | `QuestionRecord_GetChoiceList` | none (git rename) |
| `func_001e34fc` | 40 B | `game` | `src/game/common/question_record_get_ptr_g.c` | `src/game/question/question_record_get_target_kanji.c` | `QuestionRecord_GetTargetKanji` | none (git rename) |
| `func_001e34d4` | 40 B | `game` | `src/game/common/question_record_get_ptr_f.c` | `src/game/question/question_record_get_word.c` | `QuestionRecord_GetWord` | none (git rename) |
| `func_001e33f8` | 40 B | `game` | `src/game/common/question_record_get_ptr_b.c` | `src/game/question/question_record_get_answer.c` | `QuestionRecord_GetAnswer` | none (git rename) |
| `func_001e3490` | 28 B | `game` | `src/game/common/question_record_get_field_d.c` | `src/game/question/question_record_get_image_index.c` | `QuestionRecord_GetImageIndex` | none (git rename) |
| `func_001678c0` | 28 B | `game` | `src/game/common/question_record_get_id.c` | `src/game/question/question_record_get_kind.c` | `QuestionRecord_GetKind` | none (git rename) |
| `func_001e33dc` | 28 B | `game` | `src/game/common/question_record_get_field_a.c` | `src/game/question/question_record_get_mode.c` | `QuestionRecord_GetMode` | none (git rename) |
| `func_001dd884` | 416 B | `game` | `src/game/question/question_handwriting_load_prompt.c` | `src/game/question/question_handwriting_configure_input.c` | `QuestionHandwriting_ConfigureInput` | none (git rename) |
| `func_0017749c` | 68 B | `game` | `src/engine/layout/packed_record_set_get_value.c` | `src/engine/layout/packed_record_set_get_image_index.c` | `PackedRecordSet_GetImageIndex` | none (git rename) |
| `func_001791e0` | 28 B | `game` | `src/wave2/func_001791e0.c` | `src/engine/layout/text_table_get_entry.c` | `TextTable_GetEntry` | none (git rename) |
| **Total (21)** | **1,668 B** | | | | | |

Composition (`accept.compose_units`) records the `21` moves and the `21` emptied old units; no destination existed before. `TextTable_GetEntry` (`0x001791E0`) is an existing overlay name; the other `20` names are added below.

### Moves considered and not made (`9`)

These functions get their name but keep their path, because a rehome would reopen a shared contract that a pure rename cannot settle:

- `func_0010be58` `CTR_OS_InitializeAddressArbiter` (`src/models/func_0010be58/func_0010be58.c`): model directory with the companion helper `result_failure_bits.c`; moving it needs a helper-unit decision, not a rename.
- `func_001ddde4` `QuestionHandwriting_RecordAnswerResult` (`src/models/func_001ddde4/func_001ddde4.c`): model directory with companion helpers `item_accessors.c` and `item_identifier.c`.
- `func_0010bf88` `SharedFont_Map` (`src/sdk/svc/svc_map_shared_memory.c`): uses the interior handle symbol `data_00242d8c` inside `struct SharedMemoryMapping data_00242d88` (overlapping-global pattern flagged in c030-r6 reviews).
- `func_0010bfd8` `SharedFont_GetState` (`src/sdk/os/os_shared_memory_get_state.c`): same `SharedMemoryMapping` header as above; kept with its unit.
- `func_0019dc04` `SharedFont_GetResourceAddress` (`src/sdk/os/os_shared_memory_get_address.c`): same `SharedMemoryMapping` header as above; kept with its unit.
- `func_001dc318` `UserSave_GetCurrentLevel` (`src/game/user/user_save_get_slot_grade.c`): reads the interior payload symbol `bss_00280af8` (overlaps `bss_00280af0.payload`).
- `func_001dbb70` `UserSave_PushExamHistoryEntry` (`src/checkpoint11/notification_history-r5.c`): writes through the interior payload symbol `bss_00280af8`.
- `func_001dc844` `UserSave_CountSelectionPairs` (`src/checkpoint10/func_001dc844.c`): reads through the interior payload symbol `bss_00280af8`.
- `func_001672f8` `ExamMetadata_GetCellQuestionCount` (`src/game/exam/exam_metadata_get_entry.c`): defines unit-local `MetadataSelection`/`MetadataResources` structs over the shared `MetadataHeader`; a rehome would reopen that local-type question.

## Held-Contract Residue Discharged (`docs/rulings/2026-10-25-held-contract-residue.json`)

Three new functions are on the ruled residue list. Each is reopened through this ordinary checkpoint with the
evidence below; no rule is relaxed. Their primary-blocker pointers (`contract-waves/WAVES.json`) are private and
absent from this checkout, so the blockers named here come from the public records and are `[INFERENCE]`.

- **`func_0011f3a8` (`/functions/28`; `WAVES.json#/stable_residue_candidates/76`).** `docs/known-issues-c009-r2.md`
  ("Explicit NEW-only code-generation deferral") records it as a non-exhausted code-generation deferral: its
  C mandatory-discard candidate did not match. This source MATCHes (`middleware`) as an ordinary C body over
  the canonical declarations (`scheduler.h`, `startup.h`, `functions.h`, `command_state.h`); its contract is the
  accepted `startup.h` prototype `int func_0011f3a8(void)` (a `ScheduledTaskCallback`, registered by the
  accepted `func_00110a28`), and it falls off its end exactly like the accepted callbacks `func_0012d328`,
  `func_0011f234` and `func_00135ae8` (qualification below).
- **`func_0018ee88` (`/functions/172`; `WAVES.json#/stable_residue_candidates/82`).** c009 withdrew it because the
  author's MATCH form conflicted with the canonical "structured callback-state/byte-mode contracts"
  (`docs/known-issues-c009.md`). This source uses exactly those contracts and nothing else: it stores the
  `signed char status` of the canonical `struct ServiceCallbackState data_00242a6c` (`service_callbacks.h:52-53,
  64`; original `strb`), and calls the canonical `func_00192400(unsigned option)` (`service_state.h:143`) and
  byte-mode `func_001923d4(unsigned char mode)` (`applet.h:65`), with no local declaration or cast.
- **`func_001aff94` (`/functions/218`; `WAVES.json#/stable_residue_candidates/110`).** The guarded singleton
  getter could only be emulated with explicit guard calls (5 rows, author note); the native form needs the
  guard and destructor names. It is now the native function-local static of a `HandleCollection<ChoiceDisplayHandle,
  10>` of the canonical `selection_collections.h` extended to the full `0x40`-byte object (r2), with the guard and
  D1/D2 names bound in `names.json` (below), the shape of the accepted c011 singletons `func_001b6400` /
  `func_001b695c`.

`func_00171a34` was ladder residue, not held (`docs/RESIDUE-TABLE.md`: `canonical_header`,
`native_owner_identity`, best residual 20 B): its `canonical_header` tag is, `[INFERENCE]`, the missing shared
`func_00168670` declaration, added here; it implements the accepted `command_state.h` prototype.

## Revisions from c039 (`claude-c039-a`, `claude-c039-b`; records in `accept/c039-small-wave-names/reviews/`)

| Finding | Fix |
| --- | --- |
| a-F01, b-F01 (major): the `func_001aff94` static was `0x34` bytes, the object is `0x40`, and the accepted C view `W11ControlScreen` models the same object | `DictionaryChoiceCollection` gains `int layout` (`+0x34`), `int active` (`+0x38`), `int selection` (`+0x3c`), named as in `W11ControlScreen`, and a `sizeof == 0x40` assert; still MATCH (`game`, same `2` `inline_nop` rows); the two models are recorded below |
| b-F02 (note): `CTR_ERR_ConnectAndThrow` evidence placed the `err:f` name pointer in `data_0021ac34` | evidence now says the word at `data_0021ac34+8` (`0x0021ac3c` = `0x00226e17`, `"err:f"`; `ldr r7, =data_0021ac34` at `0x001862a4`, `ldr r1, [r7, #8]` at `0x001862c8`), re-read from the original image |
| b-F03 (note): the revised `func_00181ff4` MATCHes under `game`, `middleware` and `sdk` alike | recorded (packager re-run: all three MATCH); its accepted profile `game` is `[INFERENCE]`, as c038 recorded for `func_001c5bc0`; unchanged |
| b-F04 (note): the char-widths unit now sees both the native `nw::font::FontCodeMap`/`FontInformation` and the project's `FontCodeMap`/`FontInformation`/`FontResource` model of the same data | recorded: inherited, not extended; the map header and font object stay on the accepted project model, only the SCAN payload uses the native types; adopting the native code-map model belongs to a native-font pass |

**`func_001aff94` object and its two models.** The object at `bss_00290cb8` is `0x40` bytes: the next symbol
`bss_00290cf8` starts at `+0x40`; `func_001b03fc`, called on the getter's result right after both calls (`bl` at
`0x001b8fc0` and `0x001bc968`), stores its layout argument at `+0x34` and `0` at `+0x38` (`0x001b0408`,
`0x001b0410`); the R1 caller `func_001b8424` reads `+0x3c` through the stored pointer; the accepted
`func_001b0600` (called with `[scene, #0x474]` and `[scene, #0x4d0]`) reads `+0x38`/`+0x34` and writes `+0x3c`.
The accepted code views the same object as the C struct `W11ControlScreen` (`include/game/w11_control.h`:
`reserved00[0x0c]`, `struct WidgetSlot *slots[10]`, `int layout, active, selection`; `KanjiDictionaryScene::rows`
`+0x474` and `IdiomDictionaryScene::rows` `+0x4d0` in `scene_classes.h`), used by `7` credited units
(`func_001b0600`, `func_0016ff68`, `func_0016dd10`, `func_0016ff08`, `func_0016d554`, `func_001b0188`,
`func_001b8424`) and the R1 helper unit `menu_row_accessors.c`, and passed on through the scenes' `rows`. That view
cannot express this function: it has no constructor or destructor, so a `static W11ControlScreen` emits neither
the guarded construction (mask words `32`/`1`/`0` and ten `new (data_002232d5)` 8-byte handles `{0, -1, 0}`) nor
the destructor registration (`0x001b064c`); packager probe: refused by the in-place link (`.bss` placement).
Its element type `struct WidgetSlot` also differs from the 8-byte `ChoiceDisplayHandle` the constructor
allocates. So the getter keeps the native `HandleCollection<ChoiceDisplayHandle, 10>` model, now with the full
size and the C view's member names for the three trailing words; offsets agree with `W11ControlScreen` member by
member (`+0x0c` element pointers, `+0x34`/`+0x38`/`+0x3c`). **Open (`[INFERENCE]`):** the two models describe
one object; no accepted unit passes the getter's result to a `W11ControlScreen` function (its callers,
`KanjiDictionaryScene_Enter` `0x001b8fa0` and `IdiomDictionaryScene_Enter` `0x001bc948`, are uncredited and
store it into `rows`). Those callers cannot land without settling one model (`W11ControlScreen` taking the
native constructor/destructor and `ChoiceDisplayHandle` elements, with its users re-checked, or the scenes'
`rows` taking the native class); this checkpoint does not change `W11ControlScreen`.

## Revisions from c038 reviews

The c038 "Post-review corrections" (`docs/known-issues-c038-wave3-authors.md`, accepted reviews
`claude-c038-a`, `claude-c038-b`), applied here as revised units. Each revised unit re-MATCHes under its accepted
profile (`game`) on this checkout.

| Function | Size | Source | Change | Finding |
| --- | ---: | --- | --- | --- |
| `func_001cd9d8` | 200 B | `src/nw4c/lyt_Pane__SetAnimationEnable.cpp` | notice and an in-body comment only | a-F01, b-F01 |
| `func_001c5c00` | 124 B | `src/sdk/math/math_sin_fidx.c` | comment; local `func_00182cc4` declaration removed (now in `game/matrix.h`) | a-F02, b-F03, b-F04 |
| `func_00181ff4` | 92 B | `src/sdk/math/math_cos_fidx.c` | includes `game/matrix.h` instead of its local `struct TrigEntry`, `data_0021b100` and `func_00182cc4` declarations (identical to the header's) | b-F04 |
| `func_001f49b0` | 124 B | `src/sdk/font/nnfont_res_font_base_char_widths.cpp` | code: native `nw::font::CMapInfoScan`/`CMapScanEntry` replace the local `FontScanMap`/`FontScanEntry`; notice updated | b-F02 |
| `func_001f4a2c` | 256 B | same unit | same | b-F02 |
| **Total (5)** | **796 B** | | | |

- **`func_001cd9d8` (retail difference, qualification):** the dated GPL notice now records that the body calls
  the virtual `FindAnimationLinkSelf(pAnimTrans)` (vtable `+0x4c`; the original loads that slot and calls it at
  `0x1cd9e8..0x1cd9f8`) where the pinned upstream `lyt_Pane.cpp:290` calls
  `internal::FindAnimationLink(&m_AnimList, pAnimTrans)`, as `[INFERENCE]` the shipped revision; "algorithm
  unchanged" is removed. Packager probe: the upstream lookup MISMATCHes (`+0x8`, size `0xc0`/`0xc8`). The virtual
  slot is the accepted C unit `func_001cff50` (`src/wave8/func_001cff50.cpp`, claude-c038-b F05: inherited, not
  extended); the unit adds no declaration for it.
- **`func_001c5c00`:** a turn is `256` angle units, not `65536`: `data_0021b100` holds one turn in `256` entries
  (entry `64` is `1.0`) and the index is masked with `& 0xff`; the reduction modulo `65536` only keeps the
  float-to-u16 conversion in range. Same units as atan2 `func_001c5c7c` and atan `func_001c5bc0`.
- **`func_00182cc4` (uncredited float remainder):** declared once, in `include/game/matrix.h`; the two local
  declarations (`math_sin_fidx.c`, `math_cos_fidx.c`) are gone. `math_cos_fidx.c` keeps its unit-local
  `FloatBits` union and `fabsf` declaration; its `static __forceinline` `float_bits` is unchanged.
- **`func_001f49b0`/`func_001f4a2c`:** the SCAN walk reads `nw::font::CMapInfoScan` (`num`, `GetEntries()`) and
  `nw::font::CMapScanEntry` (`ccode`, `index`) from `include/nw/font/font_ResourceFormat.h:88-101`, the types
  upstream `FindGlyphIndex` uses; the unit now includes `<preinclude.h>` and that header. The c038 known-issues
  line "Inherited shadow, not extended" no longer has a new local view to excuse: the unit adds no synthetic
  struct. The font object and code maps stay on the accepted `FontResource`/`FontCodeMap` model.
- **`include/game/scene_enter_decls.h`:** the comment on `func_001c395c`/`func_001c43f0` now says they are request
  helpers that only pass a fixed name table (`bss_002910b4` / `bss_0029101c`) to `func_0017a7e4` and leave their
  table argument unused (claude-c038-a F03; their sources say the same).
- **Documentation only (claude-c038-a F04):** besides `stages[depth]` and `stages[1]`, the credited
  `scene_07_scroll_arrows.cpp` (`func_0016337c`) also reads `ExamScene::stages[0]` (when `current` is clear),
  consistent with the c038 layout; recorded here, the finalized c038 document is not edited.

## Reopened Scope: Headers

### Headers (`5` modified, `0` new, `0` removed; no `include/nw/...` header changed)

- **`include/game/command_state.h`:** `func_00181a4c(uintptr_t resource, int first, int second, int value,
  unsigned flags)` (was `int kind`), `#include <stdint.h>`, and an `[INFERENCE]` comment. The first argument is
  the archive resource identifier: `func_00171a34` passes `MetadataEntry.resource` (`uintptr_t`,
  `selection.h:80`), the accepted `func_00145928`/`func_001458b8` pass their `uintptr_t resource` parameter, and
  the same identifier is `uintptr_t` in `func_001971a0` (`resource_tables.h:73`) and the definition of
  `func_0019d95c`; the other accepted callers pass literals (`1`, `14`, `15`). Before this change the two font
  loaders already converted `uintptr_t` to `int kind` implicitly; now no caller converts a resource identifier.
  The callee is uncredited; `uintptr_t` and `int` are both one word in `r0`, so no caller's code changes.
  All `7` accepted callers re-MATCH: `func_001757dc`, `func_0017771c`, `func_00145928`, `func_001458b8`,
  `func_001772dc`, `func_001774e0`, `func_00181994`.
- **`include/game/selection.h`:** `extern int func_00168670(int identifier, int year);` (shared declaration of
  the accepted `__declspec(noinline)` definition in `src/game/exam/exam_metadata_queries.c`, which includes
  `selection.h`; that unit re-MATCHes: `func_00168670`, `func_001674b8`, `func_001698f4`).
- **`include/game/startup.h`:** the duplicate `func_00190688` declaration is removed (PackWave3 note): it is
  declared once, in `scheduler.h`, which `startup.h` already includes (it uses `ScheduledTaskCallback` from it).
  Every includer still sees the identical declaration; `engine_schedule_suspend_task.c` (`func_001109fc`), the
  one user of `func_00190688` that includes `startup.h` without `scheduler.h`, re-MATCHes.
- **`include/game/matrix.h`:** `extern float func_00182cc4(float value, float divisor);` with an `[INFERENCE]`
  comment (above).
- **`include/game/scene_enter_decls.h`:** comment only (above).
- None of these headers defines an explicit `*VTable` struct; `command_state.h`'s header-inlined `__forceinline`
  `W11BaseCommand::operator new` overloads and `matrix.h`'s `__forceinline` `matrix34Identity()` are unchanged.

**Re-MATCH sweep of the changed headers:** every unit of the composed ledger whose sources reach one of the five
changed headers through `#include` (an over-approximation that ignores `#ifdef`), plus all `55` R1 caller units
with their helper sources: `930` units / `940` functions besides the new and revised ones, all MATCH (`884`
`game`, `30` `middleware`, `16` `sdk`); with the `4` new, the other `11` moved and the `4` revised units,
`949` units / `960` functions were re-run, all MATCH. The sweep includes `10` moved units at their new paths
(the `question_record_get_*` accessors and `question_handwriting_configure_input.c`, which reach
`selection.h`), the accepted callers of the newly credited functions (`func_001719f4` in
`question_pageset_configure.c`, `func_001ed464` in `record_category_loader_step.c` and the R1 caller
`func_001ab680` in `scene_10_flow.cpp` for `func_00171a34`; `func_00110a28`, which registers `func_0011f3a8`),
every `matrix.h` includer (`880` units) and the `9` includers of `scene_enter_decls.h` (among them
`func_001c395c`, `func_001c43f0` and the `UserSetupScene` units). Only the moved, revised and R1 units are
required rows.

## `config/names.json` (`+148`, `1` kind correction)

- `ArchiveSiken_RequestEntry` (`0x00171a34`, existing readability label): `kind` `unmatched_function` ->
  `function`, because this checkpoint credits the address; address and evidence unchanged.
- `BootTask_LoadArchiveTocs` (`0x0011f3a8`, one of the `145`): `kind` `function` (the c040 stage had
  `unmatched_function`) and its evidence now counts `15` `ArchiveQueue_EnqueueTocLoad` calls (archives `1` and
  `3`-`16`), not `16`: `func_0011f3a8` has exactly `15` `bl 0x001865ec` (re-counted in the original image and in
  the credited source). The evidence also names the credited source.

### Collection-getter names (`3`, claude-small-nm3)

`+3` names, `0` renames, `0` removals. All `[INFERENCE]`; each cited pool word and load was re-read from the
original image.

- **`_ZGVbss_00290cb8`** -> `0x0023efbc`: the guard of the native local static `bss_00290cb8` in `func_001aff94`;
  pool word `0x001b0044` holds `0x0023efbc` and is loaded at `0x001aff94` (guard-byte test), `0x001affa8`
  (`__cxa_guard_acquire` argument) and `0x001b0030` (the release whose call armlink erased). Same form as
  `_ZGVbss_002470fc` / `_ZGVbss_0024719c` (c011).
- **`_ZN26DictionaryChoiceCollectionD1Ev`** and **`D2Ev`** -> `0x001b064c` (uncredited): pool word `0x001b0054`
  holds `0x001b064c` and is loaded into `r1` at `0x001b0024`, beside `__dso_handle` (`r2`, `0x001b0020`) and the
  object (`r0`, `0x001b0028`), for the static-destructor registration whose call armlink erased; D2 is the
  same-entry base-destructor alias (no virtual bases), as `_ZN14PairCollectionD1Ev`/`D2Ev`. The class name is
  descriptive (`[INFERENCE]`; the getter's two callers are `KanjiDictionaryScene_Enter` `0x001b8fa0` and
  `IdiomDictionaryScene_Enter` `0x001bc948`).
- The kind change of `ArchiveSiken_RequestEntry` is listed above.

### Native-port names (`145`, from the c040 names stage)

Method. Every name says what the function does and carries `[INFERENCE]`; none is taken from a leaked or third-party symbol file. Each was re-derived from the original image and the catalogue: call sites are the catalogue entry sources, pool cells and constants were read from the user's own `code.bin` (addresses and values only; no instruction text is committed), and behaviour claims come from the matched source where the function is credited. SDK-style names follow the overlay's existing conventions: IPC stubs `SERVICE_Command` with the header constant (as the sibling stubs `AC_CloseAsync`, `APT_Initialize`, `FSFILE_Close` already do), `CTR_<module>_<Function>` for nn:: SDK routines (as `CTR_OS_MutexLock`), and `CTR_SVC_<Call>` for the assembly kernel-call wrappers (distinct from the `__svc` declarations `svcSleepThread`, ... in `include/ctr/svc.h`). Where a port test confirms behaviour it is cited (port `kt2-api`: the game's judge equals the port checker on `126,264` answers; `3,140` idiom and `980` kanji reading searches equal; the capture/encoder matches on `200` random stroke sets; port `kt2-content`: save, exam-table and question-record readers round-trip the dump).

Each entry's full evidence string is in `config/names.json`; the table gives the anchors a reviewer can check first (catalogue call sites, then pool cells holding the address).

#### IPC command stubs (`27`)

| Name | Address | Kind | Anchors |
| --- | --- | --- | --- |
| `FSUSER_ControlArchive` | `0x00121248` | unmatched_function | `0x00113240` (func_001131f8) |
| `FSUSER_FormatSaveData` | `0x001212B4` | unmatched_function | `0x00120EA8` (func_00120e40 (proposed CTR_FS_FormatSaveData)) |
| `SRV_GetServiceHandle` | `0x001221E8` | unmatched_function | `0x00192B64` (CTR_SRV_GetServiceHandle) |
| `AM_DeleteDLCContents` | `0x0012D4F4` | unmatched_function | `0x0011F69C` (func_0011f688) |
| `AM_ListDLCOrLicenseTicketInfos` | `0x0012D680` | function | `0x0011F6DC` (func_0011f6c8) |
| `GSPGPU_ReadHWRegs` | `0x0012F9A8` | unmatched_function | `0x001228B8` (func_00122894) |
| `GSPGPU_WriteHWRegsWithMask` | `0x0012FAD8` | function | `0x001229B0` (func_00122988) |
| `AC_CreateDefaultConfig` | `0x001362F0` | function | `0x0012D430` (func_0012d424) |
| `NIM_ListContentSetsEx` | `0x00136F38` | unmatched_function | `0x0012F0D4` (func_0012f050) |
| `NIM_CalculateContentsRequiredSize` | `0x001370B0` | unmatched_function | no catalogued caller (thread entry or fall-through, see evidence) |
| `GSPGPU_RegisterInterruptRelayQueue` | `0x00137C84` | function | `0x0012F734` (func_0012f65c (proposed CTR_GSP_InitInterruptRelay)) |
| `APT_AppletUtility` | `0x00137FF4` | unmatched_function | `0x00185F14` (func_00185e94) |
| `APT_SendParameter` | `0x00138070` | unmatched_function | `0x00186078` (func_00185fc0) |
| `APT_GlanceParameter` | `0x00138124` | unmatched_function | `0x00130020` (func_0012ffa8) |
| `APT_ReceiveParameter` | `0x001381B0` | unmatched_function | `0x0012FD50` (func_0012fc54); `0x001301CC` (func_00130044) |
| `AC_AddDenyApType` | `0x0013E2B8` | unmatched_function | `0x00136180` (func_0013614c) |
| `AC_SetRequestEulaVersion` | `0x0013E368` | unmatched_function | `0x001361D8` (func_0013614c) |
| `FSUSER_OpenArchive` | `0x0013E658` | unmatched_function | `0x0012E4A8` (func_0012e468); `0x0013E428` (func_0013e3d8) |
| `GSPGPU_ImportDisplayCaptureInfo` | `0x0013ED44` | unmatched_function | `0x00137B94` (func_00137b84) |
| `APT_GetAppletInfo` | `0x0013EFFC` | function | `0x00137DFC` (func_00137dbc) |
| `FSUSER_OpenFile` | `0x00145CC8` | unmatched_function | `0x0014231C` (func_001422b8) |
| `DSP_ReadPipeIfPossible` | `0x0014AF08` | unmatched_function | `0x00148080` (func_00148040) |
| `FSUSER_OpenFileDirectly` | `0x001929DC` | unmatched_function | `0x0010BB50` (func_0010baec); `0x0011334C` (func_001132a4); `0x001210B8` (func_00121018); +1 more |
| `FSFILE_SetPriority` | `0x001C4EC0` | function | `0x001C4BD4` (func_001c4bbc) |
| `FSFILE_OpenLinkFile` | `0x001C4EF0` | function | `0x001C4BB4` (func_001c4b9c) |
| `FSFILE_Read` | `0x001C4F28` | unmatched_function | `0x001C4C80` (func_001c4c4c) |
| `FSFILE_Write` | `0x001C4FAC` | unmatched_function | `0x001C4D10` (func_001c4c8c) |

#### Kernel call (SVC) wrappers (`16`)

| Name | Address | Kind | Anchors |
| --- | --- | --- | --- |
| `CTR_SVC_ExitProcess` | `0x00100D6C` | non-C (assembly) | no catalogued caller (thread entry or fall-through, see evidence) |
| `CTR_SVC_CreateAddressArbiter` | `0x001109B4` | non-C (assembly) | `0x0010BE78` (func_0010be58 (proposed CTR_OS_InitializeAddressArbiter)) |
| `CTR_SVC_QueryMemory` | `0x001109CC` | non-C (assembly) | `0x0010BF14` (func_0010bef8) |
| `CTR_SVC_CreateThread` | `0x0011EF08` | non-C (assembly) | `0x0019DE08` (func_0019dd50 (proposed CTR_OS_ThreadStart)) |
| `CTR_SVC_GetProcessInfo` | `0x0011EF2C` | non-C (assembly) | `0x00113600` (func_001135e8) |
| `CTR_SVC_SleepThread` | `0x0011EF58` | non-C (assembly) | no catalogued caller (thread entry or fall-through, see evidence) |
| `CTR_SVC_ConnectToPort` | `0x0012D0EC` | non-C (assembly) | `0x001862CC` (func_00186294 (proposed CTR_ERR_ConnectAndThrow)); `0x0019EE5C` (func_0019edcc (proposed CTR_SRV_Initialize)) |
| `CTR_SVC_ExitThread` | `0x0012D148` | non-C (assembly) | cell `0x0012D0E8` (func_0012d0c4) |
| `CTR_SVC_GetProcessId` | `0x0012D150` | non-C (assembly) | `0x001862F0` (func_00186294 (proposed CTR_ERR_ConnectAndThrow)) |
| `CTR_SVC_WaitSynchronizationN` | `0x0012D168` | non-C (assembly) | `0x00123070` (func_0012300c (proposed CTR_APT_NotificationThread)) |
| `CTR_SVC_Break` | `0x00134E7C` | non-C (assembly) | `0x0019F5B4` (func_0019f568 (proposed CTR_Panic)) |
| `CTR_SVC_CreateMemoryBlock` | `0x00145610` | unmatched_function | `0x0014247C` (func_0014242c) |
| `CTR_SVC_DuplicateHandle` | `0x001565B0` | non-C (assembly) | `0x00205340` (__sti___17_func_00205320_cpp_bbfb87fb) |
| `CTR_SVC_ArbitrateAddress` | `0x00185108` | non-C (assembly) | `0x0012E5CC` (func_0012e578); `0x0012E604` (func_0012e578); `0x001366DC` (func_00136658 (proposed CTR_OS_CriticalSectionEnterContended)); +10 more |
| `CTR_SVC_CreateEvent` | `0x0018F7D4` | non-C (assembly) | `0x00113664` (func_00113640); `0x00115678` (func_00115638 (proposed CTR_APT_StartNotificationThread)); `0x001156D0` (func_00115638 (proposed CTR_APT_StartNotificationThread)); +4 more |
| `CTR_SVC_ControlMemory` | `0x00195CD8` | non-C (assembly) | `0x00106F44` (func_00106f00); `0x00106F74` (func_00106f00); `0x0010BDC0` (func_0010bd7c); +3 more |

#### nn::os synchronisation, threads and error paths (`16`)

| Name | Address | Kind | Anchors |
| --- | --- | --- | --- |
| `CTR_OS_InitializeAddressArbiter` | `0x0010BE58` | function | `0x0010BED8` (CTR_OS_Initialize) |
| `CTR_OS_ThreadEntryTrampoline` | `0x0012D104` | function | cell `0x0019DE3C` (func_0019dd50 (proposed CTR_OS_ThreadStart)) |
| `CTR_OS_CriticalSectionInitialize` | `0x0012E560` | unmatched_function | `0x00195ECC` (CTR_OS_MutexInitialize); `0x0019DF38` (func_0019df28 (proposed CTR_OS_LightEventInitialize)) |
| `CTR_OS_CriticalSectionEnter` | `0x00136630` | unmatched_function | `0x0018225C` (func_0018221c (proposed CTR_OS_LightEventClear)); `0x00192BF4` (CTR_OS_MutexLock); `0x0019EAA0` (func_0019ea6c (proposed CTR_OS_LightEventSignal)) |
| `CTR_OS_CriticalSectionEnterContended` | `0x00136658` | unmatched_function | no catalogued caller (thread entry or fall-through, see evidence) |
| `CTR_OS_LightEventClear` | `0x0018221C` | unmatched_function | `0x00101C8C` (func_00101c58 (proposed AddOnContent_StartThread)); `0x00101C94` (func_00101c58 (proposed AddOnContent_StartThread)); `0x00106B48` (func_00106afc); +5 more |
| `CTR_OS_CriticalSectionLeave` | `0x00182280` | unmatched_function | `0x00195D8C` (func_00195cfc); `0x0019EAE4` (func_0019ea6c (proposed CTR_OS_LightEventSignal)) |
| `CTR_ERR_ConnectAndThrow` | `0x00186294` | unmatched_function | `0x001219E8` (func_001219bc); `0x00192B34` (func_00192afc); `0x0019D6E8` (CTR_ERR_ThrowFatalErr) |
| `CTR_OS_LightEventWait` | `0x00195D94` | unmatched_function | `0x00106B60` (func_00106afc); `0x00107D00` (ArchiveStreamWorker_ThreadMain); `0x00109A84` (func_00109a48 (proposed AddOnContent_ThreadMain)); +14 more |
| `CTR_OS_ThreadStart` | `0x0019DD50` | unmatched_function | `0x00101E04` (func_00101c58 (proposed AddOnContent_StartThread)); `0x001029E4` (ArchiveStreamWorker_Start); `0x0010373C` (func_00103674 (proposed AudioManager_StartLoaderThread)); +10 more |
| `CTR_OS_LightEventInitialize` | `0x0019DF28` | unmatched_function | `0x00101C78` (func_00101c58 (proposed AddOnContent_StartThread)); `0x00101C84` (func_00101c58 (proposed AddOnContent_StartThread)); `0x00101DB8` (func_00101c58 (proposed AddOnContent_StartThread)); +15 more |
| `CTR_ERR_HandleFailedResult` | `0x0019DFBC` | function | `0x00101C10` (func_00101bbc); `0x00101E0C` (func_00101c58 (proposed AddOnContent_StartThread)); `0x001028F8` (ArchiveStreamWorker_Stop); +57 more |
| `CTR_OS_LightEventSignal` | `0x0019EA6C` | unmatched_function | `0x001018FC` (func_00101784); `0x00101A1C` (func_00101784); `0x00101AAC` (func_00101784); +32 more |
| `CTR_OS_LightEventTryWait` | `0x0019EC14` | unmatched_function | `0x001017BC` (func_00101784); `0x00123090` (func_0012300c (proposed CTR_APT_NotificationThread)); `0x00137FEC` (func_00137fe8); +6 more |
| `CTR_SRV_Initialize` | `0x0019EDCC` | unmatched_function | `0x0010B6B0` (CTR_AC_Initialize); `0x0010B9A0` (func_0010b98c (proposed CTR_FS_Initialize)); `0x0011256C` (CTR_AM_Initialize); +8 more |
| `CTR_Panic` | `0x0019F568` | unmatched_function | `0x00100DD8` (func_00100d74 (proposed nnMain)); `0x0010170C` (nninitStartUp); `0x001020A0` (func_00102074); +149 more |

#### Service set-up: APT, GSP, FS, CFG, shared font, GL (`19`)

| Name | Address | Kind | Anchors |
| --- | --- | --- | --- |
| `CTR_FS_Initialize` | `0x0010B98C` | unmatched_function | `0x00100D90` (func_00100d74 (proposed nnMain)); `0x0010B8CC` (CTR_NIM_AocInitialize) |
| `SharedFont_Map` | `0x0010BF88` | function | `0x0010397C` (FontSheet_Init) |
| `SharedFont_GetState` | `0x0010BFD8` | function | `0x00102084` (func_00102074); `0x00102094` (func_00102074) |
| `CTR_APT_Initialize` | `0x0010D0D0` | unmatched_function | `0x00101754` (func_00101714) |
| `CTR_APT_GetSharedFont` | `0x001151B8` | function | `0x0010BF94` (func_0010bf88 (proposed SharedFont_Map)) |
| `CTR_APT_StartNotificationThread` | `0x00115638` | unmatched_function | `0x0010D22C` (func_0010d0d0 (proposed CTR_APT_Initialize)) |
| `CTR_APT_OpenSession` | `0x00115B0C` | unmatched_function | `0x0010D114` (func_0010d0d0 (proposed CTR_APT_Initialize)); `0x0019ED24` (func_0019ecf8 (proposed CTR_APT_LockAndOpenSession)) |
| `CTR_FS_FormatSaveData` | `0x00120E40` | unmatched_function | `0x0010AFEC` (SaveFsWorker_ThreadMain); `0x00111070` (SaveFsWorker_MountArchive) |
| `CTR_GSP_Initialize` | `0x0012278C` | unmatched_function | no catalogued caller (thread entry or fall-through, see evidence) |
| `CTR_APT_NotificationThread` | `0x0012300C` | unmatched_function | cell `0x001157DC` (func_00115638 (proposed CTR_APT_StartNotificationThread)) |
| `glBlendFuncSeparate` | `0x00127940` | unmatched_function | no catalogued caller (thread entry or fall-through, see evidence) |
| `CTR_CFG_GetLanguage` | `0x0012E68C` | function | `0x0011FB64` (func_0011fa38) |
| `CTR_GSP_InitInterruptRelay` | `0x0012F65C` | unmatched_function | `0x00122868` (func_0012278c (proposed CTR_GSP_Initialize)) |
| `CTR_GSP_FinalizeInterruptRelay` | `0x0012F894` | unmatched_function | `0x00122A8C` (CTR_GSP_Finalize) |
| `CTR_GSP_InterruptRelayThread` | `0x00137984` | unmatched_function | cell `0x0012F838` (func_0012f65c (proposed CTR_GSP_InitInterruptRelay)) |
| `CTR_GX_EnqueueCommand` | `0x00182BB0` | unmatched_function | `0x0013762C` (func_001375bc); `0x0013775C` (func_001376fc); `0x00137814` (func_001377a4); +3 more |
| `SharedFont_GetResourceAddress` | `0x0019DC04` | function | `0x00101FAC` (func_00101f64); `0x001020DC` (func_00102074); `0x00137940` (CTR_GX_GetPhysicalAddr); +1 more |
| `CTR_APT_CloseSessionAndUnlock` | `0x0019EC88` | unmatched_function | `0x00101770` (func_00101714); `0x0010D238` (func_0010d0d0 (proposed CTR_APT_Initialize)); `0x0010D314` (func_0010d2b8); +30 more |
| `CTR_APT_LockAndOpenSession` | `0x0019ECF8` | function | `0x00101764` (func_00101714); `0x0010D1D4` (func_0010d0d0 (proposed CTR_APT_Initialize)); `0x0010D2FC` (func_0010d2b8); +31 more |

#### Boot, threads and frame-level game systems (`12`)

| Name | Address | Kind | Anchors |
| --- | --- | --- | --- |
| `CTR_CRT_RunInitArray` | `0x001008AC` | non-C (runtime) | `0x00100010` (__dso_handle) |
| `nnMain` | `0x00100D74` | unmatched_function | `0x0010001C` (__dso_handle) |
| `AddOnContent_StartThread` | `0x00101C58` | unmatched_function | `0x00100F60` (func_00100d74 (proposed nnMain)) |
| `GameInput_ReadPad` | `0x00102A5C` | unmatched_function | `0x0010130C` (func_00100d74 (proposed nnMain)) |
| `GameInput_Initialize` | `0x00102CD0` | unmatched_function | `0x00100EC8` (func_00100d74 (proposed nnMain)) |
| `AudioManager_StartLoaderThread` | `0x00103674` | function | `0x00100EA0` (func_00100d74 (proposed nnMain)) |
| `GraphicsSystem_Initialize` | `0x00103C88` | unmatched_function | `0x00100E9C` (func_00100d74 (proposed nnMain)) |
| `BootTask_LoadArchiveTocs` | `0x0011F3A8` | function | cell `0x00110A54` (func_00110a28) |
| `BootTask_StartAudioInit` | `0x0012D328` | function | cell `0x0011F4AC` (func_0011f3a8 (proposed BootTask_LoadArchiveTocs)) |
| `Audio_StartInitThread` | `0x00135F80` | unmatched_function | `0x0012D370` (func_0012d328 (proposed BootTask_StartAudioInit)) |
| `SaveRequest_Update` | `0x001415EC` | unmatched_function | `0x0013DE50` (AppMainUpdate) |
| `EcdImage_UploadTexture` | `0x0017FE98` | unmatched_function | `0x00176D10` (Archive_LoadEcdFontImage); `0x00177684` (Archive_LoadEcdDictionaryImage) |

#### Profile save data (learner records) (`28`)

| Name | Address | Kind | Anchors |
| --- | --- | --- | --- |
| `UserSave_ImportSlot` | `0x001456A4` | function | cell `0x00141928` (func_001415ec (proposed SaveRequest_Update)) |
| `UserSave_ResetAndExportSlot` | `0x001457D4` | function | cell `0x00141924` (func_001415ec (proposed SaveRequest_Update)) |
| `UserSave_ExportSlot` | `0x00145810` | function | cell `0x0014192C` (func_001415ec (proposed SaveRequest_Update)) |
| `UserSave_SetSelectionPair` | `0x00167654` | function | `0x001E618C` (func_001e612c); `0x001E62C0` (func_001e612c); `0x001E6540` (func_001e612c); +1 more |
| `UserSave_FindCalendarDay` | `0x001699B8` | unmatched_function | `0x001DC0DC` (UserSave_SelectActiveSlot); `0x001DC184` (func_001dc180 (proposed UserSave_MarkCalendarExam)); `0x001DC1B0` (func_001dc1ac (proposed UserSave_MarkCalendarTraining)); +3 more |
| `UserSave_IsSlotUsed` | `0x0016D000` | function | `0x001BA2C4` (UserSelectScene_Exit); `0x001BA4A8` (UserSelectScene_Prepare); `0x001BB470` (UserSelectScene_Update); +2 more |
| `UserSave_GetName` | `0x00172008` | function | `0x001A168C` (ExamScene_Enter); `0x001A5020` (TrainingScene_Enter); `0x001A8F44` (MyKankenScene_Enter); +8 more |
| `UserSave_GetSelectionPair` | `0x00173748` | function | `0x001639D4` (Exam_SelectGradeController); `0x001784F4` (Exam_MainController); `0x00178784` (Exam_MainController); +2 more |
| `UserSave_GetSlot` | `0x00181224` | function | `0x001456CC` (func_001456a4 (proposed UserSave_ImportSlot)); `0x001457F4` (func_001457d4 (proposed UserSave_ResetAndExportSlot)); `0x00145824` (func_00145810 (proposed UserSave_ExportSlot)) |
| `UserSave_ResetSlot` | `0x00181250` | function | `0x001456C4` (func_001456a4 (proposed UserSave_ImportSlot)); `0x001457EC` (func_001457d4 (proposed UserSave_ResetAndExportSlot)); `0x001BB5B0` (UserSelectScene_Update) |
| `Date_ToDayNumber` | `0x00183070` | unmatched_function | `0x00136D00` (func_00136cdc); `0x00169A7C` (func_001699b8 (proposed UserSave_FindCalendarDay)); `0x001C5634` (func_001c5630); +3 more |
| `UserSave_ResetPayload` | `0x00190E44` | function | `0x0010E83C` (func_0010e818); `0x0010E854` (func_0010e818); `0x00181270` (func_00181250 (proposed UserSave_ResetSlot)); +2 more |
| `UserSave_GetCourseProgress` | `0x001DB9B0` | function | `0x001EC6B8` (func_001ec1b8); `0x001EC6CC` (func_001ec1b8) |
| `UserSave_GetExamHistoryEntry` | `0x001DBACC` | function | `0x001C11EC` (func_001c1190); `0x001ED214` (func_001ed05c) |
| `UserSave_PushExamHistoryEntry` | `0x001DBB70` | function | `0x00163F28` (Exam_SelectGradeController) |
| `UserSave_AdvanceCourseProgress` | `0x001DBBD4` | function | `0x00164040` (Exam_SelectGradeController); `0x001DDF60` (func_001ddde4 (proposed QuestionHandwriting_RecordAnswerResult)) |
| `UserSave_AddMissedQuestion` | `0x001DBCEC` | function | `0x001DDF1C` (func_001ddde4 (proposed QuestionHandwriting_RecordAnswerResult)) |
| `UserSave_RemoveMissedQuestion` | `0x001DBFDC` | unmatched_function | `0x001DDF58` (func_001ddde4 (proposed QuestionHandwriting_RecordAnswerResult)) |
| `UserSave_MarkCalendarExam` | `0x001DC180` | function | `0x001A27EC` (ExamScene_Enter) |
| `UserSave_MarkCalendarTraining` | `0x001DC1AC` | function | `0x001A73D4` (TrainingScene_Enter) |
| `UserSave_MarkCalendarMyKanken` | `0x001DC1D8` | function | `0x001AB4B4` (MyKankenScene_Enter) |
| `UserSave_MarkCalendarAbilityCheck` | `0x001DC204` | function | `0x001AC084` (AbilityIntroScene_Prepare) |
| `UserSave_SetName` | `0x001DC258` | function | `0x001C0A28` (func_001c09e8); `0x001E5304` (func_001e52a8) |
| `UserSave_GetCurrentLevel` | `0x001DC318` | function | `0x001BA4CC` (UserSelectScene_Prepare) |
| `UserSave_MarkQuestionCorrect` | `0x001DC744` | function | `0x001DDED4` (func_001ddde4 (proposed QuestionHandwriting_RecordAnswerResult)) |
| `UserSave_CountSelectionPairs` | `0x001DC844` | function | `0x00178500` (Exam_MainController); `0x00178790` (Exam_MainController) |
| `UserSave_MarkCalendarPractice` | `0x001DC8E0` | function | `0x00164034` (Exam_SelectGradeController) |
| `UserSave_MarkQuestionAnswered` | `0x001DC918` | function | `0x001DDE60` (func_001ddde4 (proposed QuestionHandwriting_RecordAnswerResult)) |

#### Question records, exam table and answer handling (`20`)

| Name | Address | Kind | Anchors |
| --- | --- | --- | --- |
| `ItemPage_SetQuestionItem` | `0x0015F73C` | unmatched_function | `0x00167790` (QuestionBank_LoadRecordSet) |
| `TextEntryList_SplitAtSpaces` | `0x00166B2C` | unmatched_function | `0x001EB464` (func_001eb3c8 (proposed MenuItem_LoadQuestionFields)); `0x001EB5BC` (func_001eb3c8 (proposed MenuItem_LoadQuestionFields)); `0x001EB614` (func_001eb3c8 (proposed MenuItem_LoadQuestionFields)); +1 more |
| `ExamMetadata_GetCellQuestionCount` | `0x001672F8` | function | `0x001E62DC` (func_001e612c); `0x001E6464` (func_001e612c); `0x001E6750` (func_001e6624); +1 more |
| `ExamMetadata_GetCellFirstRecord` | `0x00167330` | unmatched_function | `0x001E62CC` (func_001e612c); `0x001E6454` (func_001e612c); `0x001E66F4` (func_001e6624); +1 more |
| `ExamMetadata_FindCell` | `0x001673AC` | unmatched_function | `0x001E6290` (func_001e612c); `0x001E6438` (func_001e612c); `0x001E66D4` (func_001e6624); +1 more |
| `QuestionRecord_GetKind` | `0x001678C0` | function | `0x001E5E80` (func_001e5dcc); `0x001E5F6C` (func_001e5ec0); `0x001E5FE4` (func_001e5ec0); +5 more |
| `CharacterPanel_MatchesItemAnswer` | `0x001B5214` | unmatched_function | `0x001DFA3C` (func_001df9d0 (proposed QuestionHandwritingScene_JudgeStep)) |
| `QuestionHandwriting_ConfigureInput` | `0x001DD884` | function | `0x001DFFCC` (func_001dfe88) |
| `QuestionHandwriting_RecordAnswerResult` | `0x001DDDE4` | function | `0x001DFA80` (func_001df9d0 (proposed QuestionHandwritingScene_JudgeStep)); `0x001DFAC8` (func_001df9d0 (proposed QuestionHandwritingScene_JudgeStep)) |
| `QuestionHandwritingScene_JudgeStep` | `0x001DF9D0` | unmatched_function | `0x001DEC04` (QuestionHandwritingScene_SubDispatch) |
| `QuestionRecord_GetMode` | `0x001E33DC` | function | `0x00167758` (QuestionBank_LoadRecordSet) |
| `QuestionRecord_GetAnswer` | `0x001E33F8` | function | `0x00167738` (QuestionBank_LoadRecordSet) |
| `QuestionRecord_GetPositionId` | `0x001E3420` | unmatched_function | `0x00167748` (QuestionBank_LoadRecordSet) |
| `QuestionRecord_GetChoiceText` | `0x001E3468` | function | `0x00167708` (QuestionBank_LoadRecordSet) |
| `QuestionRecord_GetImageIndex` | `0x001E3490` | function | `0x001676D8` (QuestionBank_LoadRecordSet) |
| `QuestionRecord_GetChoiceList` | `0x001E34AC` | function | `0x001676F8` (QuestionBank_LoadRecordSet) |
| `QuestionRecord_GetWord` | `0x001E34D4` | function | `0x001676E8` (QuestionBank_LoadRecordSet) |
| `QuestionRecord_GetTargetKanji` | `0x001E34FC` | function | `0x00167728` (QuestionBank_LoadRecordSet) |
| `QuestionRecord_GetPrompt` | `0x001E3524` | function | `0x00167718` (QuestionBank_LoadRecordSet) |
| `MenuItem_LoadQuestionFields` | `0x001EB3C8` | unmatched_function | `0x0015F7CC` (func_0015f73c (proposed ItemPage_SetQuestionItem)) |

#### Handwriting capture, dictionary search and UTF-16 helpers (`7`)

| Name | Address | Kind | Anchors |
| --- | --- | --- | --- |
| `DrawingInput_EncodePoint` | `0x00166C98` | unmatched_function | `0x0016D110` (func_0016d038 (proposed DrawingInput_UpdateCapture)); `0x0016D1C4` (func_0016d038 (proposed DrawingInput_UpdateCapture)); `0x0016D260` (func_0016d038 (proposed DrawingInput_UpdateCapture)); +1 more |
| `DrawingInput_UpdateCapture` | `0x0016D038` | unmatched_function | `0x001BA1C8` (func_001b9f18); `0x001BD93C` (func_001bd68c); `0x001C08B8` (UserSetupScene_Update); +4 more |
| `Utf16_CompareN` | `0x0016E5CC` | function | `0x001B52DC` (func_001b5214 (proposed CharacterPanel_MatchesItemAnswer)); `0x001B533C` (func_001b5214 (proposed CharacterPanel_MatchesItemAnswer)); `0x001B5358` (func_001b5214 (proposed CharacterPanel_MatchesItemAnswer)); +2 more |
| `IdiomDictionary_SearchHeadword` | `0x001771FC` | unmatched_function | `0x001611B0` (func_001608b4); `0x001BBCDC` (func_001bbc50); `0x001DF93C` (func_001df028) |
| `PackedRecordSet_GetImageIndex` | `0x0017749C` | function | `0x00160E1C` (func_001608b4); `0x00161044` (func_001608b4); `0x001B84E0` (func_001b8424); +5 more |
| `Utf16_AppendBounded` | `0x00177BF4` | function | `0x001604D0` (func_00160454); `0x001604EC` (func_00160454); `0x00160514` (func_00160454); +6 more |
| `IdiomDictionary_SearchReading` | `0x001DCAF0` | unmatched_function | `0x001BBCB8` (func_001bbc50) |

#### Names considered and not added

- `0x00109A48`: thread entry started by func_00101c58; what its work loop does was not re-derived from the image.
- `0x0012F0E4`: NIM command 0x00120106: undocumented command, no public name.
- `0x00136DE8`: NIM command 0x00140312: undocumented command, no public name.
- `0x0010BA4C`: subscribes srv notification 0x209; the notification meaning is not established.
- `0x0010BA9C`: subscribes srv notification 0x207; same.
- `0x00113BF4`: credited as `hid_is_2ds_model.c`, but it tests a model byte for 4, which is not the 2DS value in the CFG model numbering; meaning unresolved.
- `0x0019DA14`: CFNT/CFNU/FINF/CMAP signature checks and relocation; ResFont::SetResource versus a ResFontBase helper is not settled.
- `0x001910D4`: date-time getter on the System_GetDateTime path; unit and SDK identity not checked.
- `0x00121EAC`: reads the shared-page date/time with a tick correction; identity not checked.
- `0x0010C06C`: reads CFG block 0x000C0000 and returns bit 8; meaning of the bit not established.
- `0x0010CD5C`: reads CFG block 0x00050005 once and fills stereo parameters; layout not checked.
- `0x00146070`: ndsp start-up reading CFG block 0x00070001; does more than read the block.
- `0x00101714`: boot service registration mixing APT init with screen-capture permission; no single purpose.
- `0x001016C4`: boot step before nnMain; callees not all identified.
- `0x0010BAEC`: rom: mount per the port's HLE notes; the 'rom:' string and archive id were not re-checked.
- `0x0012E468`: save-archive mount per the port notes; mount name not re-checked.
- `0x001DBAAC`: per-level byte getter at payload +0xB730; meaning unknown.
- `0x001DBB50`: per-level byte setter at payload +0xB730; meaning unknown.
- `0x001DCF0C`: byte +0x13 of a dictionary record; meaning only inferred.
- `0x00121764`: 4-byte entry falling through into CFG_GetConfigInfoBlk2; a second name for the same stub adds nothing.

#### Notes on specific names

- `CTR_OS_LightEvent*` (`0x0019DF28`, `0x00195D94`, `0x0019EA6C`, `0x0019EC14`, `0x0018221C`): the state word takes `-2`/`-1`/`0`/`1` (cleared manual, cleared auto, signalled auto, signalled manual) and has a clear operation, so these are an event, not a semaphore; the port's `docs/HLE.md` called them a light semaphore and its owner has been told. Identity with `nn::os::LightEvent` is `[INFERENCE]`.
- `CTR_OS_CriticalSection*` (`0x00136630`, `0x00136658`, `0x00182280`, `0x0012E560`): `0x00136630` falls through into `0x00136658` (no call); the name pair records the fast and contended paths of one lock. `CTR_OS_MutexLock`'s existing evidence already calls `0x00136630` the critical section.
- `QuestionRecord_*`: the accessors read `struct GlyphRecord` (`include/game/selection.h`), whose fields are still `reserved00[7]`/`reserved1e[6]`; the names follow the record layout established over all `30,804` records by the port's question-bank reader. Retyping the header is left to a later header checkpoint.
- `glBlendFuncSeparate` (`0x00127940`) is declared by the Khronos header `include/GLES2/gl2extern.h`; the existing `glBlendFunc` entry already says it forwards to `func_00127940`.
- `CTR_CRT_RunInitArray` (`0x001008AC`) is the walker recorded in `config/catalogue.json` `relative_pointer_tables`; `CTR_CRT_CallStaticConstructors` (`0x0010163C`) walks a different, absolute-pointer list.

## Reopened Removed-Helper (R1) Callers

Every header change reopens every credited R1 caller (`accept.linker_review_summary` over-binds revised
headers). The composed ledger has **`56`** R1 callers (`23,060 B`), all **reopened unchanged**: caller and
helper sources are byte-identical to main `1af762f98`, every caller unit re-MATCHes with its helper sources
under the changed headers, and their rewrite rows in `pk-c039-small-wave-names-r2-try1` equal
`accept/c038-wave3-authors/prepare.json` `linker_rewrites` (the same 56 rows as c036, c037-r2 and c038). No new
function adds an R1 row, and no moved unit is an R1 caller (none of the `21` has a `linker_rewrites` row). Of
the changed contracts and new functions, only `func_001ab680` is involved: it calls the newly credited
`func_00171a34` (whose accepted `command_state.h` prototype is unchanged).

**Qualification for every R1 row (`[INFERENCE]`):** the selected `armlink5-inline-branchnop-v20` R1 rewrites
establish the surviving instructions only, not the historical existence, identity or outlining of the removed
candidate-only helpers named in each row. No helper receives credit; every caller carries a visible
`[INFERENCE]` note.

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
| `func_001690a8` | 592 B | `game` | `src/game/question/question_handwriting_refresh_item.c` | `tier4_item_hint_detail_text`, `tier4_item_hint_id`, `tier4_item_name_count` (7 `inline_insn`) | `src/game/common/question_hint_accessor.c`, `src/game/common/question_item_accessors.c` | added by c036 (helper unit `question_item_accessors.c`) |
| `func_0016e270` | 144 B | `game` | `src/wave12/func_0016e270.cpp` | `register_prompt_manager_cleanup` (1 `inline_nop`) | `src/models/object_registration/prompt_manager.c` | plus 1 non-R1 `inline_nop` (bound callee) |
| `func_00171208` | 96 B | `game` | `src/game/menu/my_kanken_fade_out_start.cpp` | `set_scene_index` (1 `inline_insn`) | `src/models/func_00171208/scene_index_setter.c` | added by c035 |
| `func_00171994` | 96 B | `game` | `src/game/training/training_fade_out_start.cpp` | `set_scene_index` (1 `inline_insn`) | `src/models/func_00171208/scene_index_setter.c` | added by c035 |
| `func_00172e00` | 96 B | `game` | `src/models/func_00172e00/transition-qualified-removed.cpp` | `set_completion` (1 `inline_insn`) | `src/models/func_00172e00/transition-C-setter.c` | writes `ExamScene::stages[depth]` |
| `func_00173078` | 116 B | `game` | `src/checkpoint12/intake-r29/final_func_00173078/func_00173078.cpp` | `item_page_kind` (1 `inline_insn`) | `src/checkpoint12/intake-r29/final_func_00173078/item_page_kind.c` |  |
| `func_001730ec` | 116 B | `game` | `src/models/func_001730ec/func_001730ec_removed.c` | `w19_item_category`, `w19_item_value` (2 `inline_insn`) | `src/models/func_001730ec/item_accessors.c`, `src/models/func_001730ec/item_value.c` |  |
| `func_00176e24` | 608 B | `game` | `src/engine/scene/scene_release_components.c` | `release_deferred_list16`, `release_deferred_list20` (2 `inline_nop`) | `src/engine/scene/helpers/release_deferred_lists.c` |  |
| `func_001819f4` | 88 B | `game` | `src/wave18/func_001819f4.c` | `register_drawing_input_cleanup` (1 `inline_nop`) | `src/models/object_registration/drawing_input.c` | plus 1 non-R1 `inline_nop` (bound callee) |
| `func_00185bfc` | 92 B | `game` | `src/wave7/func_00185bfc.c` | `register_stream_manager_cleanup` (1 `inline_nop`) | `src/models/object_registration/stream_manager.c` | plus 1 non-R1 `inline_nop` (bound callee) |
| `func_00185d1c` | 88 B | `game` | `src/wave4/func_00185d1c.c` | `register_object_manager_cleanup` (1 `inline_nop`) | `src/models/object_registration/object_manager.c` | plus 1 non-R1 `inline_nop` (bound callee) |
| `func_001916e8` | 88 B | `game` | `src/wave7/func_001916e8.c` | `register_stream_manager_cleanup` (1 `inline_nop`) | `src/models/object_registration/stream_manager.c` | plus 1 non-R1 `inline_nop` (bound callee) |
| `func_001a00f8` | 264 B | `game` | `src/models/func_001a00f8/func_001a00f8.c` | `r4040_transition_active` (1 `inline_insn`) | `src/models/func_001a00f8/transition_active.c` | reads/writes `ExamScene::stages[depth]` |
| `func_001a2814` | 480 B | `game` | `src/models/func_001a2814/func_001a2814_tu.cpp` | `tu441_update_secondary` (1 `inline_nop`) | `src/models/func_001a2814/tu441_removed_helpers.c` |  |
| `func_001a3ee0` | 412 B | `game` | `src/models/func_001a2814/func_001a2814_tu.cpp` | `tu441_transition_active` (1 `inline_insn`) | `src/models/func_001a2814/tu441_removed_helpers.c` |  |
| `func_001a40bc` | 764 B | `game` | `src/game/scenes/scene_09_init.cpp` | `initialize_category_panel`, `initialize_handle_panel`, `initialize_selector` (3 `inline_nop`) | `src/models/func_001ed874/category_initializers.c`, `src/models/func_001ed874/handle_panel_initializer.c`, `src/models/func_001ed874/selector_initializer.c` | added by c036 |
| `func_001a8048` | 412 B | `game` | `src/models/transition_setters/func_001a8048_value_setter.c` | `transition_active` (1 `inline_insn`) | `src/models/transition_setters/transition_active.c` |  |
| `func_001a8224` | 700 B | `game` | `src/game/scenes/scene_08_init.cpp` | `initialize_category_panel`, `initialize_handle_panel`, `initialize_selector` (3 `inline_nop`) | `src/models/func_001ed874/category_initializers.c`, `src/models/func_001ed874/handle_panel_initializer.c`, `src/models/func_001ed874/selector_initializer.c` |  |
| `func_001ab680` | 2,212 B | `game` | `src/game/scenes/scene_10_flow.cpp` | `tier4_pageset_set_content` (2 `inline_insn`) | `src/game/common/item_pageset_set_content.c` | calls the newly credited `func_00171a34` (accepted `command_state.h` prototype) |
| `func_001ac040` | 448 B | `game` | `src/game/scenes/scene_10_init.cpp` | `initialize_category_panel`, `initialize_handle_panel`, `initialize_selector` (3 `inline_nop`) | `src/models/func_001ed874/category_initializers.c`, `src/models/func_001ed874/handle_panel_initializer.c`, `src/models/func_001ed874/selector_initializer.c` |  |
| `func_001b0978` | 956 B | `game` | `src/game/scenes/scene_04_init.cpp` | `initialize_category_panel`, `initialize_handle_panel` (2 `inline_nop`) | `src/models/func_001ed874/category_initializers.c`, `src/models/func_001ed874/handle_panel_initializer.c` |  |
| `func_001b48c8` | 88 B | `game` | `src/checkpoint10/func_001b48c8.c` | `register_sound_resource_cache_cleanup` (1 `inline_nop`) | `src/models/object_registration/sound_resource_cache.c` | plus 1 non-R1 `inline_nop` (bound callee) |
| `func_001b8424` | 1,252 B | `game` | `src/game/dictionary/kanji_dict_detail_step.c` | `tier4_menu_row_selected` (2 `inline_insn`) | `src/game/common/menu_row_accessors.c` | added by c035; direct `__forceinline` |
| `func_001b8908` | 664 B | `game` | `src/models/func_001b8908/func_001b8908_removed.cpp` | `L034_get_selected`, `L034_set_input_enabled` (4 `inline_insn`) | `src/models/func_001b8908/panel_accessors.c` | direct `__forceinline` |
| `func_001b9f18` | 700 B | `game` | `src/models/func_001b9f18/func_001b9f18.cpp` | `scene_drawing_state` (1 `inline_insn`) | `src/models/func_001b9f18/drawing_state.c` |  |
| `func_001ba338` | 640 B | `game` | `src/game/scenes/scene_02_init.cpp` | `initialize_user_geometry` (1 `inline_nop`) | `src/engine/scene/helpers/init_user_geometry.c` |  |
| `func_001bbfc4` | 604 B | `game` | `src/game/scenes/scene_16_detail_update.cpp` | `tier4_menu_row_selected` (2 `inline_insn`) | `src/game/common/menu_row_accessors.c` |  |
| `func_001bd68c` | 696 B | `game` | `src/models/func_001bd68c/func_001bd68c.cpp` | `r41262_drawing_state` (1 `inline_insn`) | `src/models/func_001bd68c/drawing_state.c` | revised in c035 (`query[0]`), unchanged since |
| `func_001bdc7c` | 252 B | `game` | `src/game/scenes/scene_17_init.cpp` | `initialize_handle_panel`, `initialize_selector` (2 `inline_nop`) | `src/models/func_001ed874/handle_panel_initializer.c`, `src/models/func_001ed874/selector_initializer.c` | direct `__forceinline` |
| `func_001c09e8` | 840 B | `game` | `src/game/user/user_setup_name_input_update.c` | `scene_drawing_state` (1 `inline_insn`) | `src/models/func_001b9f18/drawing_state.c` | direct `__forceinline`; includes the revised `UserSetupScene` |
| `func_001c21c8` | 184 B | `game` | `src/game/menu/menu_calendar_view_get_instance.cpp` | `register_display_collection_cleanup` (1 `inline_nop`) | `src/models/object_registration/display_collection.c` | added by c035-r2 (new helper unit); plus 1 non-R1 `inline_nop` (`func_00215ec4`, guard release) |
| `func_001ddde4` | 464 B | `game` | `src/models/func_001ddde4/func_001ddde4.c` | `r41279_item_category`, `r41279_item_identifier` (3 `inline_insn`) | `src/models/func_001ddde4/item_accessors.c`, `src/models/func_001ddde4/item_identifier.c` |  |
| `func_001dfcb0` | 472 B | `game` | `src/game/training/training_item_category_step.c` | `r41279_item_category` (1 `inline_insn`) | `src/models/func_001ddde4/item_accessors.c` |  |
| `func_001e0afc` | 1,740 B | `game` | `src/models/func_001e0afc/training_initialize_grouped_reset.cpp` | `TU924_page_count`, `TU924_reset_optional`, `TU924_reset_prompts` (1 `inline_insn`, 2 `inline_nop`) | `src/models/func_001e0afc/removed_initializers.c` |  |
| `func_001e30a0` | 464 B | `game` | `src/game/training/question_handwriting_input_step.c` | `scene_drawing_state` (1 `inline_insn`) | `src/models/func_001b9f18/drawing_state.c` | added by c035 |
| `func_001e52a8` | 944 B | `game` | `src/game/extra/name_edit_input_update.c` | `r41262_drawing_state` (1 `inline_insn`) | `src/models/func_001bd68c/drawing_state.c` | direct `__forceinline` |
| `func_001e5d38` | 116 B | `game` | `src/models2/counted_resources/func_001e5d38.cpp` | `w19_item_category` (1 `inline_insn`) | `src/models/func_001730ec/item_accessors.c` |  |
| `func_001e6df8` | 328 B | `game` | `src/game/common/item_page_set_populate.c` | `set_item_page_limit` (1 `inline_insn`) | `src/models/func_001e6df8/item_page_limit.c` |  |
| `func_001eade0` | 248 B | `game` | `src/wave18/func_001eade0.cpp` | `register_style_owner_cleanup` (1 `inline_nop`) | `src/models/object_registration/style_owner.c` | plus 1 non-R1 `inline_nop` (bound callee) |
| `func_001ed874` | 828 B | `game` | `src/models/func_001ed874/func_001ed874.cpp` | `initialize_category_panel`, `initialize_handle_panel`, `initialize_selector` (3 `inline_nop`) | `src/models/func_001ed874/category_initializers.c`, `src/models/func_001ed874/handle_panel_initializer.c`, `src/models/func_001ed874/selector_initializer.c` |  |
| `func_001f580c` | 96 B | `middleware` | `src/checkpoint10/func_001f580c_default.c` | `register_resource_service_lock_cleanup` (1 `inline_nop`) | `src/models/object_registration/resource_service_lock.c` |  |
| `func_00214d18` | 132 B | `sdk` | `src/sdk/apt/apt_static_init.c` | `register_waitable_handle_cleanup` (1 `inline_nop`) | `src/models/object_registration/waitable_handle.c` | added by c035; plus 1 non-R1 `inline_nop` (`func_00164ebc`); `__schedule_barrier()` |
| `func_00216518` | 124 B | `game` | `src/wave20/func_00216518.cpp` | `destroy_text_writer_copy` (1 `inline_nop`) | `src/engine/scene/helpers/destroy_text_writer_copy.c` |  |
| **Total (56)** | **23,060 B** | | | | | |

## Explicit Dispatch / Callback Tables (`docs/rulings/2026-10-25-explicit-dispatch-tables.md`)

- **Reopened unchanged R1 function `func_0015f890`** (`src/models/func_0015f890/func_0015f890.cpp`): installs the
  explicit typed dispatch table `data_00223508` into `ItemPage::vtable` (`include/game/item_pages.h`), whose
  typed `destroy` slot is consumed by `func_00172f50` (`src/checkpoint10/func_00172f50.cpp`). Requires a
  `QUALIFIED` row; historical class spelling remains `[INFERENCE]`.
- **No new unit** defines, installs or calls through an explicit table. `func_0011f3a8` is itself a
  `ScheduledTaskCallback` (a typed function pointer stored by the accepted `func_00110a28` through
  `func_00190688`), not a table.
- **No moved function** installs or reads an explicit dispatch table.

## Documented ARMCC Compiler Extensions (`docs/rulings/2026-10-17-armcc-extensions.md`)

Checked by grepping every new source, every moved source, every reopened source that uses a changed contract,
and the changed headers for `__forceinline`, `__inline`, `__declspec`, `__schedule_barrier`, `__svc`,
`__current_pc`, `__return_address`, `__asm`, `__packed`, `__weak`, `__attribute__` and `NW_FORCE_INLINE`, and
for calls of header-inlined `__forceinline` functions.

- **New functions:** none uses an extension (`selection_collections.h`, which `func_001aff94` includes, has
  none; `command_state.h`'s `__forceinline` `W11BaseCommand::operator new` overloads are C++-only and not used
  by the C unit `func_00171a34`).
- **Moved functions** (each requires a `QUALIFIED` row; carried unchanged from their accepted text):
  - `func_00137c84` (`src/sdk/gx/gsp_ipc_00130042_register_interrupt_relay_queue.c`): header-inlined
    `__forceinline` `ctrIpcCommandBuffer`, `ctrIpcHeader`, `ctrIpcTransportFailure` (`include/ctr/ipc.h`; the
    command buffer comes from the CP15 TLS named register of `include/ctr/cp15.h`) and the `__svc(0x32)`
    declaration `svcSendSyncRequest` (`include/ctr/svc.h`).
  - `func_001c4ec0`, `func_001c4ef0` (`src/sdk/fs/fs_file_ipc_080a0040_set_priority.c`,
    `src/sdk/fs/fs_file_ipc_080c0000_open_link_file.c`): header-inlined `__forceinline`
    `ctrGetThreadLocalStorage` (CP15 named register, `include/ctr/cp15.h`) and `__svc(0x32)`
    `svcSendSyncRequest`.
  - `func_0019ecf8` (`src/sdk/apt/apt_lock_and_open_session.c`): direct `static __inline` helper `failed`;
    header-inlined `__forceinline` `svcWaitSynchronization1` over `__svc(0x24)` (`include/ctr/svc.h`).
  - `func_0019dfbc` (`src/sdk/misc/err_handle_failed_result.cpp`): ARMCC intrinsic `__return_address()`.
  - `func_0012e68c` (`src/sdk/misc/cfg_get_language.cpp`): direct `__current_pc()`.
  - `func_001e3490`, `func_001678c0`, `func_001e33dc` (`question_record_get_image_index.c`,
    `question_record_get_kind.c`, `question_record_get_mode.c`): direct `static __forceinline` helper
    `record_at`.
  - The other `12` moved functions use no extension.
- **Revised functions** (each requires a `QUALIFIED` row; extensions unchanged by the revision):
  `__declspec(noinline)` on `func_001f4a2c` (same-unit callee of `func_001f49b0`, output-shaping, as in c038);
  direct `static __forceinline` helper `float_bits` in `func_00181ff4` (`math_cos_fidx.c`, accepted text).
  `func_001cd9d8` and `func_001c5c00` use none.
- **Reopened unchanged R1 callers** (each requires a `QUALIFIED` row): direct `__forceinline` in
  `func_001b8908`, `func_001bdc7c`, `func_001c09e8`, `func_001e52a8` and `func_001b8424`;
  `__schedule_barrier()` in `func_00214d18` (output-shaping, as recorded in c035/c035-r2/c036/c038).
- **Reopened, not required rows (disclosed):** `__declspec(noinline)` on `func_00168670`
  (`src/game/exam/exam_metadata_queries.c`, c005), which now has the shared `selection.h` declaration; the
  unchanged users of `command_state.h`'s header-inlined `__forceinline` operator new (`func_001e81fc`,
  `func_001ba5b8`, `func_001b6ec4`, `func_001ac200`, `func_001e489c`, `func_001bdd78`, `func_001e7748` and
  `func_001be68c`) and of `matrix.h`'s header-inlined `__forceinline` `matrix34Identity()` (`func_001405f4`,
  `func_0010dd88`, `func_00180234`) re-MATCH.

## Linker & Literal Model Uses (`armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`)

- **New functions:** `func_001aff94`: `2` non-R1 `inline_nop` rows, at offset `0x98` (`0x001b002c`, target
  `0x00164ebc`, the bound empty `__aeabi_atexit` registration stub) and offset `0xa4` (`0x001b0038`, target
  `0x00215ec4`, the bound return-only `__cxa_guard_release`). They are the erased guard release and destructor
  registration of the native local static; the accepted c011 singletons `func_001b6400` and `func_001b695c`
  carry the same two rows (same targets, offsets `0x84`/`0x90`). The source comment marks the erasure
  `[INFERENCE]`. `func_0011f3a8`, `func_0018ee88`, `func_00171a34`: `0` rewrites.
- **Moved and revised functions:** no linker rewrite, removed-helper record, `U1` removal or literal rebinding on
  any of the `21` moved or `5` revised functions (none in `pk-c039-small-wave-names-r2-try1`, as in the seq 31/32
  records); moving a source does not change its object.
- **No new `U1`, R1 or literal rebinding.** Full-ledger model uses in `pk-c039-small-wave-names-r2-try1`: `56` R1
  callers (`23,060 B`), `50` removed-helper records, `21` U1 deleting-destructor removals, `21` section rewrites
  and `1` literal rebinding, the seq 32 counts. The rewrite rows of all `58` functions in
  `accept/c038-wave3-authors/prepare.json` `linker_rewrites` (the `56` R1 callers, `func_00140a08` and
  `func_001be68c`) and of all `57` in `accept/c039-small-wave-names/prepare.json` (the `56` R1 callers and
  `func_001aff94`, unchanged by the r2 size fix) are reproduced row for row (offset, rule, target, word, removed
  symbol, section, size, unit). No model transition, so no `model_reviews` rows.

## Caller-Contract Audit (`tools/argcheck.py`)

- Whole-ledger argcheck on the composed ledger (flock'd) exits `2` solely for inherited outside-scope findings:
  `57` flagged functions / `98` issue records / `632` notes (`3,160` functions). Against the c038 packager's
  composed-ledger run (`57` / `99` / `631`, `3,156` functions; the seq 32 ledger), compared row by row with
  declaration line numbers ignored, exactly two rows differ; the moves, the c038 review revisions and the r2 fix
  change no row (this r2 run's issue and note rows equal those of the `c039-small-wave-names` packager run row for
  row; its `rewrite_sites` count is `163`, `+2` because the c039 receipts now record `func_001aff94`'s two rows):
  - **removed:** `func_00190688` `missing_core_parameters` (`r3`, site `0x0011f298` in the accepted
    `func_0011f234`) charged to the deleted duplicate declaration in `startup.h`; the same row remains for the
    `scheduler.h:45` declaration and the definition (inherited, outside scope; it is not a site of
    `func_0011f3a8`, whose `func_00190688` call passes `r0`/`r1` only).
  - **added:** `func_0018ee88` `declared_inputs_not_observed` (`r0`). False positive: all `10` call sites, in the
    `5` uncredited callers, are `bl 0x0018eec0; cmp|movs r0; movne r0, #1; blne 0x0018ee88` (e.g.
    `0x001154bc`/`0x001154c0`, `0x00137f24`/`0x00137f28`, `0x0013efcc`/`0x0013efd0`): `r0` is set to `1`
    under the same condition that makes the call, a conditional write the tool does not count. The `int reply`
    input is caller-evidenced.
- No issue or note row has a site inside a new function, and no new function has an issue row as callee.
  `func_0011f3a8` (`function(void) -> int`, two prototypes: `startup.h:101` and the definition) and
  `func_00171a34` (accepted `command_state.h` prototype and the definition) agree; `func_00171a34`'s accepted
  callers pass four arguments in `r0`-`r3` (`func_001719f4` forwards its own; `func_001ed464` and `func_001ab680`
  pass `-1, 1` for `index, enabled`). `func_00168670`'s new `selection.h` declaration agrees with its
  definition.
- C++ units are not parsed by the tool and were checked by hand: `func_001aff94` takes no argument and returns
  the object in `r0`; both callers read `r0` right after the call (`0x001b8fb4` -> read `0x001b8fbc`,
  `0x001bc95c` -> read `0x001bc964`) and set up no argument registers.
- **Moved functions** (adjudications carried from the c040 stage; the rows and their sites re-confirmed on this
  run):
  - `func_0019dfbc` (`CTR_ERR_HandleFailedResult`) is an issue-row callee: `missing_core_parameters` `r1`, `r3`
    at `56` sites, inherited. Every site is a conditional `blne` reached only after a sign test of the result
    (`28` follow `lsrs r1, r0, #31`, the others a `nop` or result move after such a test): `r1` is the test
    temporary and `r3` a leftover of the preceding call; the unit reads `r0` only (and its own return address
    through `__return_address()`), so `void(CtrResult)` holds. One site, `0x0019ed1c`, lies in the moved
    `func_0019ecf8`.
  - `func_0019d6c4` (`CTR_ERR_ThrowFatalErr`), `missing_core_parameters` `r2`, `r3`, inherited (`35` sites): its
    site `0x0012e6b4` lies in the moved `func_0012e68c`, whose source calls it with `(result.value, address)` in
    `r0`/`r1`; `r2` is the `lsrs` failure-bit temporary that guards the call and `r3` is not written in that
    function.
  - C++ moved units (hand-checked): `func_001457d4` is referenced only by the pool cell `0x00141924` of
    `func_001415ec` as a save-write callback taking `(NotificationPayload *output, int selection)`;
    `func_0012e68c` has the one call site `0x0011FB64` in `func_0011fa38`, which reads `r0`; `func_0019dfbc` as
    above. No other moved function has an issue or note row.
- **Revised functions:** no issue or note row as callee and no row with a site inside them.
- R1 callers: their inherited rows (`func_00215ec4`/`func_00216140` guard-release and registration sites,
  `declared_inputs_not_observed` notes on `func_00112628`, `func_00112b5c`, `func_001a00f8`, `func_001a3ee0`,
  `func_001a8048`, `func_001ab680`, `func_001b8424`, `func_001b8908`, `func_001bbfc4`, `func_001dfcb0`,
  `func_001e6df8`) are unchanged from c038 and were adjudicated in the c035/c035-r2/c036 reviews.

## Interface Notes and Qualifications for Reviewers

Each output-shaping spelling below was confirmed by a packager probe (the plain alternative MISMATCHes at the
given offset); behaviour is the same as the plain form. Each is also commented in the source.

- **`func_0011f3a8` (qualification):** declared `int` (accepted `startup.h:101` prototype and the
  `ScheduledTaskCallback` type, `scheduler.h:15`) but has no `return`: a C-only procedure callback whose value
  every caller discards (C11 6.9.1p12). Its only use is as a callback: `func_00110a28` registers it through
  `func_00190688`, and the accepted scheduler runner (`src/engine/system/task_scheduler_run_frame.c`) calls
  `task->binding.callback();` and ignores the result. Same contract and comment as the accepted callbacks
  `func_0012d328`, `func_0011f234`, `func_00135ae8` and `func_00110a28`. Not an `ORIGINAL BUG:` (the value is
  never read).
- **`func_0018ee88` (qualification):** the reply mode is spelled `mode = !reply` before the branch (it is `0`
  on the only path that uses it); the original keeps that `0` in a callee-saved register across
  `func_00192400` (`movne r4, #0`). Probes: `func_001923d4(!reply)` inside the branch MISMATCHes (size
  `0x34`/`0x38`); the same body over a `bool reply` parameter (the type of its counterpart `func_00195e64`)
  MISMATCHes at `+0x0`. The parameter is a full `int` (`[INFERENCE]` role: whether to answer a pending sleep
  query); it has no header declaration because no accepted unit calls it (callers `func_001153d8`,
  `func_0011588c`, `func_00137f0c`, `func_0013ed94`, `func_0013ef10` are uncredited).
- **`func_00171a34` (qualification):** the entry's `resource` and `index` are read into separate locals after the
  record-set store; passing `data_0023fce4[entry].resource`/`.index` directly, or through a `const struct
  MetadataEntry *` local, MISMATCHes at `+0x24`. The prototype's `category`/`index` are the identifier and year
  that `func_00168670` matches (a negative index selects its default year); names `[INFERENCE]`, from the
  accepted `command_state.h` prototype. Contract fix of `func_00181a4c`: above.
- **`func_001aff94` (qualifications):**
  - The return type `DictionaryChoiceCollection *` is a class local to the unit (descriptive name
    `[INFERENCE]`): `HandleCollection<ChoiceDisplayHandle, 10>` plus the three trailing words named as in
    `W11ControlScreen`, `0x40` bytes (asserted). No accepted unit declares or calls `func_001aff94`. Its two
    callers are uncredited; when they land, the class and prototype move to a header with them and one model of
    the object is settled (Revisions from c039).
  - `~DictionaryChoiceCollection()` is declared, not defined: the registration pointer resolves to the bound,
    uncredited `0x001b064c` (names above).
- **`func_001cd9d8` (revised; retail difference, qualification):** virtual `FindAnimationLinkSelf` instead of the
  upstream `internal::FindAnimationLink` (Revisions from c038 reviews); its c038 qualification (the file-local
  `EnableLink` helper; the upstream inline `if` MISMATCHes at `+0x9`) is unchanged.
- **`func_001f49b0`/`func_001f4a2c` (revised):** c038's qualifications (separate map-walk helper, index kept in a
  local, `__declspec(noinline)`) are unchanged; the SCAN views are now the native types, and the unit still
  MATCHes only under `game` (`middleware`/`sdk` MISMATCH at `+0x0`, re-tested after the change).
- **No new local `extern`** of a credited function (`interfaces.py` policy `0`); the revision removes the two
  local declarations of the uncredited `func_00182cc4`.

## Preserved `ORIGINAL BUG:` Comments

No `ORIGINAL BUG:` comment is added or changed. No new function preserves a null dereference, out-of-bounds index,
UB shift, uninitialized read or nonterminating loop: `func_00171a34` tests the lookup result (`entry >= 0`) before
indexing `data_0023fce4`; `func_0018ee88`'s `mode` is only read on the path where it is assigned `0`. The revised
units have none. The moved units carry their accepted comments unchanged:

- `func_0012e68c` (`src/sdk/misc/cfg_get_language.cpp`): `ORIGINAL BUG: the configured language is assumed to be
  below 32.`
- `func_001dd884` (`src/game/question/question_handwriting_configure_input.c`): `ORIGINAL BUG: page and item
  lookup results are used without null checks.`

The moved question-record accessors (`func_001e3524`, `func_001e3468`, `func_001e34ac`, `func_001e34fc`,
`func_001e34d4`, `func_001e33f8`, `func_001e3490`, `func_001678c0`, `func_001e33dc`) and `func_00181250` index
without a range check, as accepted; no caller was shown to pass an out-of-range index, so no `ORIGINAL BUG:` is
claimed for them.

## Author Decisions Resolved

- **`func_0019f568` (claude-small-fresh2, panic handler):** keep the existing `runtime.h` prototype
  `int func_0019f568(void)` (73 callers). The `(void)` forms MISMATCH (author `work/f568/d.c` re-run here:
  `sdk`, `+0x1`); only `int func_0019f568(int unused, int extra)` MATCHes. Not packaged (below).
- **`func_001b7dac` (deferred member-callback trampoline):** the single existing view
  (`DeferredMemberCallback data_0023efb0` in `deferred_callback.h`) does not match (author `a.cpp`/`c.cpp`
  re-run here: size `0x4c`/`0x54`); no header split into two globals is made. Not packaged.
- **`func_00121444` (cfg:u session acquire):** `data_0021c5d0` stays `const CtrHandle` (`stream_manager.h`):
  its accepted users `src/sdk/misc/cfg_finalize.c` and `src/sdk/svc/svc_close_handle_checked.c` use it as a
  handle, so they do not agree with a `CfgServiceDescriptor` view; the function is in any case a near-miss
  (author best 11 rows). Not packaged.
- **`func_00180d10`:** c038 already retyped it over `ServiceCoordinator`; nothing to do.
- **PackWave3 notes:** `func_0011f3a8`'s missing `return` is a recorded qualification (above);
  `func_00190688` is declared once (`startup.h` duplicate removed); `func_00171a34` no longer passes a
  `uintptr_t` into an `int kind` (`func_00181a4c` retyped).
- **`ut_LinkList.h` `~LinkListImpl() {}` overlay:** not taken; both functions that need it are dropped (below).

## Packager Gates (pre-prepare; `tools/accept.py` not run)

- Ledger used for every gate: `config/matches.json` (seq 32) composed with
  `config/candidates/c039-small-wave-names-r2.json` (`accept.compose_units`): `3,091` units, `3,160` functions,
  `21` moves, `21` emptied old units removed.
- `tools/match.py` (v20 + `anonymous-string-records-v1`): the `4` new units MATCH under their profile (each also
  run under the other two profiles, above); the `21` moved units MATCH at their new paths; the `4` revised units
  (`5` functions) MATCH; the header re-MATCH sweep above is clean: `949` units / `960` functions re-run in all,
  all MATCH, including every `56` R1 caller with its helpers.
- `tools/interfaces.py check --allow-unchecked-cpp` on the composed ledger (`3,091` units): `0` disagreements,
  `0` policy findings (`2,120` checked; C++ units ODR-checked only).
- `tools/readability_report.py --check`: `config/names.json` passes (`0` validation errors); projected counters
  as in Scope.
- `tools/argcheck.py` (flock'd, composed ledger): as in the Caller-Contract Audit.
- Candidate build `pk-c039-small-wave-names-r2-try1` (`--fresh`, flock'd on the heavy lock, same models,
  composed seq 32 ledger): **PASS**, `3,160 / 4,545` functions and `421,812 / 1,120,082 B` credited; `code.bin`
  and ExeFS `.code` identical. Every source and header hash it recorded, and its `names.json` hash, equal the
  committed tree. (The `c039-small-wave-names` stage built as `pk-c039-small-wave-names-s32-try1`, PASS with
  the same totals, and was prepared as `c039-small-wave-names`.)
- `git diff --check` clean; no ROM bytes, keys, disassembly or compilers are committed (packets, probes, ledgers,
  argcheck JSON and builds stay in git-ignored `scratch/` and `build/`).

## Targets Not Packaged

Already credited (skipped): claude-small-nm2's five matches (`func_00113c0c`, `func_001c5bc0`, `func_001c5c00`,
`func_00194680`, `func_001cd9d8`) and claude-small-fresh's `func_00173e48`, `func_001266e4`, `func_0012672c`,
`func_001f49b0`, `func_001f4a2c` are in `c038-wave3-authors`; `func_0012d680` is accepted (c036).

- **`func_001cc12c`** (168 B, held; `nw::lyt::FontContainer::~FontContainer`) and **`func_001cc4cc`** (84 B, held;
  `TextureContainer::~TextureContainer`), claude-small-nm3. Both MATCH (`game`) with the upstream bodies once
  `include/nw/ut/ut_LinkList.h` gives `LinkListImpl` an empty destructor, and every accepted C++ includer of
  that header (`457` units, `0x001cdcfc` `Group` constructor included) re-MATCHes under it. Dropped anyway:
  each inline `Finalize` calls the native `nw::ut::internal::LinkListImpl::erase(LinkListNode *)`, which
  `names.json` binds to `0x0018d868`, credited as the C provider `src/wave7/func_0018d868.c` over
  `PoolList`/`PoolLink`. A new native caller of a C-view provider is the `codex-c023-r2-b F10` blocker class
  (there for `insert` at `0x00191154`) and the c033/c035 drop reason for `func_001cc4cc`; it needs the native
  adoption of the `PoolList` providers first. Evidence kept for that checkpoint: without the header change the
  destructors are `0xb8`/`0xa8` and `0x64`/`0x54` bytes (an extra `erase(begin(), end())` tail); the
  resource-accessor destructor `0x001cd344` erases its `+4` list once, explicitly (`bl 0x00185bb0` at
  `0x001cd35c`), and makes no second erase for that member (`[INFERENCE]`: the shipped destructor does not
  clear). Their names (`_ZN2nw3lyt13FontContainerD1Ev`/`D2Ev` -> `0x001cc12c`,
  `_ZN2nw3lyt16TextureContainerD1Ev`/`D2Ev` -> `0x001cc4cc`; callers `0x001ccfcc` (bl at `0x001ccfd8`,
  `0x001ccfe0`) and `0x001cd344` (bl at `0x001cd364`, `0x001cd36c`)) are not added.
- **`func_001312d4`** (48 B, held; claude-small-fresh2, pending-list unlink under the manager lock): written over the
  accepted C view `ObjectManager` (`object_manager.h`), whose overlay adds a `struct PoolList pending` member,
  and calls `func_0018d868` over `PoolList`. The object is a native `nw::snd` class (`[INFERENCE]`:
  `nw::snd::internal::driver::SoundThread`, `include/nw/snd/snd_SoundThread.h`, which declares the lock-guarded
  `UnregisterSoundFrameCallback` and its `LinkList` member): a new function over the C shadow of a native class
  (`claude-c035-a F02`). Awaits the snd provider lane.
- **`func_00131398`** (92 B, held): unchanged from c038 (voice-pool finalize over the `ObjectPool`/`AudioVoice`
  C views of native snd classes).
- **`func_00126330`** (136 B, held c012 hold 9): unchanged from c038; the author's matching form `memcpy`s the
  `WordPair *` result of the accepted C provider `func_001861ec` into the 64-bit `DateTime::milliseconds` (a
  representation copy between unrelated types) over a unit-local view whose bytes are mostly opaque arrays, and
  no form without that copy was found.
- **`func_00131540`** (44 B, held FONT-SLOTS): needs an `ascent` slot added to `LayoutSurfaceVTable`
  (`include/game/layout_draw.h:61-65`), which is partially opaque (`reserved00[8]`).
- **`func_00138f38`** (108 B, held): unchanged from c038 (the accepted C caller `func_00185820` declares it
  locally over the `ArchiveFile`/`ArchiveBlockHeader` C views; a native member definition would split that
  contract).
- **`func_0019f568`** (84 B, held), **`func_001b7dac`** (84 B, held), **`func_00121444`** (220 B, near-miss):
  see Author Decisions.

## Post-review corrections

Findings from the accepted reviews (`claude-c039r2-a`, `claude-c039r2-b`); sources are unchanged here.

- **Two models of `bss_00290cb8` (claude-c039r2-a F01):** the inherited `W11ControlScreen` element type is
  the wrong one: its `WidgetSlot` slots are 0x34 bytes, but the image allocates 8-byte `ChoiceDisplayHandle`
  elements, and the accepted `func_0016ff68` performs handle operations. A unified `W11ControlScreen` with a
  C view and a C++ `HandleCollection<ChoiceDisplayHandle,10>` view matches the getter and all 15 credited
  users (reviewer probe P3; only `func_0016ff68` and `func_0016ff08` need respelling). Unify no later than
  when `0x1b8fa0`, `0x1bc948`, `func_001b03fc` or `0x1b064c` is credited.
- **Users to re-check (claude-c039r2-a F02, claude-c039r2-b F02):** the list above also needs the R1 caller
  `func_001bbfc4` (reads `rows->selection` at `0x1bc188`/`0x1bc19c`), `func_0016cb00`, and the scene 15/16
  destructor and exit units that pass `rows` on, eight credited functions in all. `selection_collections.h`
  was not changed by this checkpoint.
- **Severity label (claude-c039r2-b F01):** the "Revisions from c039" table calls claude-c039-a F01 major;
  it was minor (claude-c039-b raised the same issue as major).
