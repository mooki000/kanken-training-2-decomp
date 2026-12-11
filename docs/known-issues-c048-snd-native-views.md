# Known issues — `c048-snd-native-views`

## Scope

Sound-library checkpoint that continues `c042-snd-native-family-r3` (seq 37): it retires the C views of the
`nw::snd` archive/reader family that seq 37 listed as inherited (its **Other inherited C views left in place** table
and the seq 37 post-review corrections b-F01, a-F01, a-F03) wherever a native rewrite now composes, adopts the
native `Util::IsLoadedWaveArchive` overload at `0x0016a888`, applies one `ORIGINAL BUG:` rule across the snd reader
units, and adds the two sound functions that now compose on the native family. Packaged by SndViews.

**Base.** `f349d38b8` (`c047-fable-wave1` on main, being prepared) on finalized seq 39 (`c046-wave6`, finalize
`9d4e814a5`; seq 38 `c045-astra-wave-r2`, finalize `98b917059`). Packaged first on the staged c047 `129820e66`
(over the staged c046/c045-r2 on seq 37) and rebased without conflict; seq 38/39 and the c047 replay change none of
this checkpoint's functions, units, moves, name keys or modified headers, and the set of units that include a
modified header is the same (282). Every gate and the candidate build compose `config/matches.json` (seq 39)
**plus** the candidate files of c047 and this checkpoint, in that order: 3,167 units, 3,253 functions. This
checkpoint shares no function, unit, move or name key with c047; it is rebased if c047 changes.
`config/names.json` is c047's file plus this checkpoint's changes (below). Models:
**`armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`**, frozen profiles only (every unit `middleware`).

Proposes **2 new functions / 484 B** and **10 moves** (808 B, no new credit). Projected candidate totals, not LIVE
progress: the composed base (seq 39 + c047) is 3,251 / 4,545 functions (71.53%) and 445,124 / 1,120,082 B (39.74%); with c048
**3,253 / 4,545 (71.57%)** and **445,608 / 1,120,082 B (39.78%)**. Sizes are catalogue extents
(`config/catalogue.json`).

**Review footprint: 77 functions** = 2 new + 10 moved (11 units, `1,292 B`) + 65 reopened unchanged R1 caller
functions (63 units, `29,056 B`). Outside the review scope, 271 accepted units (294 functions; 9 of them R1 caller
units) include a modified header and re-MATCH unchanged (**Headers**).

## New functions (`2`, `484 B`)

| Function | Size | Profile | Source | Native identity and notes |
| --- | ---: | --- | --- | --- |
| `func_001d01dc` | 328 B | `middleware` | `src/nw4c/snd_SoundDataManager__InvalidateData.cpp` | `SoundDataManager::InvalidateData(const void*, const void*)`. Upstream file-table pass (`snd_SoundDataManager.cpp:105`), then the retail pass written for this project from the original's behaviour: for every wave archive of `GetSoundArchive()` (`bl 0x001f2b90`), `ReadWaveArchiveInfo` (`bl 0x00183eb0`); for an individually loaded archive, `GetFileAddressFromTable(fileId)` through vtable slot 4 (`ldr r2, [r0, #0x10]` at `0x001d0294`), `WaveArchiveFileReader(file, true)` (`bl 0x00183c84`) and, for each wave inside `[start, end]`, `SetWaveFile(i, NULL)` (`bl 0x00183bc8`). Output-shaping: the nested-if form (an early-`continue` form differs in 5 register rows of the first loop under `middleware`). Primary vtable slot 2 (cell `0x002244fc`); no thunk (the `DisposeCallback` base is primary). MISMATCH under `game` and `sdk`. |
| `func_001469cc` | 156 B | `middleware` | `src/nw4c/snd_SoundArchive__SetExternalFileRoot.cpp` | `SoundArchive::SetExternalFileRoot(const char*)`, upstream body unchanged (`snd_SoundArchive.cpp:226`); sole caller `bl` at `0x00143d0c` in `RomSoundArchive::Open` (`0x00143bd0`, uncredited). One `ORIGINAL BUG:` label (below). MISMATCH under `game` and `sdk`. |
| **Total (2)** | **484 B** | | | |

Both names already existed (c043-r3, kind `unmatched_function`); their kind becomes `function` and the evidence
gains the crediting unit and the call/vtable references.

## Moved functions (`10`, `808 B`; every one re-MATCHes at its new path)

| Function | Size | From (retired) | To | Native identity | Profile (was) |
| --- | ---: | --- | --- | --- | --- |
| `func_00149374` | 20 B | `src/nw4c/snd/snd_func_00149374.c` (`StreamDecodeState`) | `src/nw4c/snd_SoundArchiveFileReader__SoundArchiveFileReader.cpp` | `SoundArchiveFileReader::SoundArchiveFileReader()` | `middleware` (`game`) |
| `func_00147054` | 104 B | `src/checkpoint11/sound_archive_header-r5.cpp` (`SoundArchiveHeader`) | `src/nw4c/snd_SoundArchiveFileReader__Initialize.cpp` | `SoundArchiveFileReader::Initialize(const void*)` | `middleware` (`middleware`) |
| `func_001470bc` | 12 B | `src/nw4c/snd/snd_func_001470bc.c` (`MemoryFileReaderW9J`) | `src/nw4c/snd_SoundArchiveFileReader__SetInfoBlock.cpp` | `SoundArchiveFileReader::SetInfoBlock(const void*)` | `middleware` (`game`) |
| `func_0014766c` | 64 B | `src/wave9/func_0014766c.cpp` (`SoundContainerFile`) | `src/nw4c/snd_SoundArchiveFile__FileHeader_GetInfoBlockSize.cpp` | `SoundArchiveFile::FileHeader::GetInfoBlockSize() const` | `middleware` (`game`) |
| `func_001476ac` | 64 B | `src/wave9/func_001476ac.cpp` (`SoundContainerFile`) | `src/nw4c/snd_SoundArchiveFile__FileHeader_GetInfoBlockOffset.cpp` | `SoundArchiveFile::FileHeader::GetInfoBlockOffset() const` | `middleware` (`game`) |
| `func_0016a92c` | 12 B | `src/wave8/func_0016a92c.cpp` (`SoundFileProvider`) | `src/nw4c/snd_SoundDataManager__detail_GetFileAddress.cpp` | `SoundDataManager::detail_GetFileAddress(u32) const` | `middleware` (`game`) |
| `func_001f1800` | 100 B | `src/wave14/func_001f1800.cpp` (game `EventDispatcher::dispatch`) | `src/nw4c/snd_SoundDataManager__GetFileAddressImpl.cpp` | `SoundDataManager::GetFileAddressImpl(u32) const` | `middleware` (`middleware`) |
| `func_001f4dd8` | 100 B | `src/wave14/func_001f4dd8.cpp` (game `EventRoute::dispatch`) | `src/nw4c/snd_SoundDataManager__GetFileAddressImpl.cpp` | non-virtual thunk to `SoundDataManager::GetFileAddressImpl(u32) const` | `middleware` (`middleware`) |
| `func_0016a888` | 164 B | `src/checkpoint10/func_0016a888.cpp` (C-linkage second model) | `src/nw4c/snd_Util__IsLoadedWaveArchive_WaveSoundFile.cpp` | `Util::IsLoadedWaveArchive(const void*, u32, const SoundArchive&, const SoundArchiveLoader&)` (retail `const void*` result) | `middleware` (`middleware`) |
| `func_00143b28` | 168 B | `src/sdk2/func_00143b28.cpp` | `src/nw4c/snd/snd_RomSoundArchive_LoadHeader.cpp` | C view of `RomSoundArchive::LoadHeader(void*, unsigned long)` (revised; still a view, below) | `middleware` (`sdk`) |
| **Total (10)** | **808 B** | | | | |

**Notices.** Every new `src/nw4c/snd_*` unit carries the SPDX identifier, the pinned commit
`15ddb5632db5a6f0d2f46e3827fc78df468684bd` and a dated notice (2026-12-10). Upstream-derived (cite the upstream
file, all present at the pin): `snd_SoundDataManager.cpp` (`detail_GetFileAddress`, `GetFileAddressImpl`, the
file-table pass of `InvalidateData`), `snd_SoundArchiveFile.cpp` (both `FileHeader` getters with the inline
`GetReferenceBy`), `snd_Util.cpp` (`IsLoadedWaveArchive`, `snd_Util.cpp:691`), `snd_SoundArchive.cpp`
(`SetExternalFileRoot`). Written for this project from the original's behaviour (the pin has no
`snd_SoundArchiveFileReader.cpp`; each notice says so and names the declaring header): the
`SoundArchiveFileReader` constructor, `Initialize` and `SetInfoBlock`, and the retail pass of `InvalidateData`.

**Profiles.** Every unit is selected under `middleware`, the profile of the accepted native `nw::snd` family.
Every moved function except the retyped `LoadHeader` view also MATCHes under its accepted profile: the five that
were `game` (`func_00149374`, `func_001470bc`, `func_0014766c`, `func_001476ac`, `func_0016a92c`) MATCH under both
(`func_00149374`, `func_001470bc` and `func_0016a92c` also under `sdk`), and the four that
were `middleware` stay there (`SoundArchiveFileReader::Initialize` and `IsLoadedWaveArchive` MISMATCH under `game`
and `sdk`; `GetFileAddressImpl` with its thunk also MATCHes under `game`). The retyped `LoadHeader` view MATCHes
only under `middleware` (MISMATCH from `+0x8` under `sdk`, its accepted profile, and from `+0xd` under `game`);
that is why it moves to a new path (`compose_units` keeps an unmoved unit's profile). The two new functions MATCH
only under `middleware`.

### Per-unit notes and qualifications

- **`SoundArchiveFileReader::Initialize`** (`func_00147054`): a CSAR file with version in `[0x02000000, 0x02030200]`
  has its 0x38-byte file header copied into `m_Header` (struct assignment; the original copies with VFP
  `vldmia`/`vstmia`); otherwise nothing. The file-local `IsValidFileHeader` follows the sibling readers'
  upstream helpers with the two version tests written as one unsigned range test (output-shaping: two tests
  MISMATCH under all three profiles; the same spelling as the accepted `BankFileReader` units). Sole caller
  `bl 0x00147054` at `0x00143c60` in `RomSoundArchive::Open` (uncredited).
- **`SoundArchiveFileReader()`** (`func_00149374`) clears the three block-body pointers (`+0x38`..`+0x40`) and leaves
  `m_Header`; sole caller `bl` at `0x00146f98` in the uncredited `RomSoundArchive` constructor `0x00146f44`.
  **`SetInfoBlock`** (`func_001470bc`) stores `infoBlock + 8` (the body after the block header) in `m_pInfoBlockBody`.
- **`FileHeader::GetInfoBlockSize/Offset`** (`func_0014766c`/`func_001476ac`) are the upstream bodies with
  `GetReferenceBy` as a same-TU `inline` definition, the qualification already recorded for the accepted sibling
  `GetFileBlockOffset` (`0x0014a31c`, c007) and the c042 units (`ill-formed NDR` per [dcl.fct.spec]; the copy is
  token-identical to that unit's). Callers: `bl 0x0014766c` at `0x0013df98` (uncredited `Audio_InitSoundArchive`)
  and at `0x00143b48`, `bl 0x001476ac` at `0x00143b3c` (both in `LoadHeader`).
- **`SoundDataManager::GetFileAddressImpl`** (`func_001f1800`) and its thunk (`func_001f4dd8`): upstream body; ARMCC
  emits the non-virtual thunk with the member definition as a full copy on the adjusted object (`sub r4, r0, #0xc`
  at `0x001f4ddc`), and both are in the image: primary vtable slot 5 (cell `0x00224508`) and secondary slot 4
  (cell `0x00224524`, after the offset-to-top word `0xfffffff4` at `0x0022450c`). They were game C++ views named
  `EventDispatcher::dispatch(RoutedEvent*)` / `EventRoute::dispatch(RoutedEvent*)` (c008, class names
  `[INFERENCE]`); both game names are removed and the addresses re-keyed to the native names (below). The calls are
  `m_pFileManager->GetFileAddress` (vtable offset 8; header change below), `GetFileAddressFromSoundArchive`
  (`bl 0x001f261c`, native in `snd_SoundArchiveLoader.cpp`) and the tail call of `GetFileAddressFromTable`
  through vtable slot 4. This removes the c042 alias-scan rows of `func_001f261c` (below).
- **`SoundDataManager::detail_GetFileAddress`** (`func_0016a92c`): upstream `return GetFileAddressImpl(fileId);`, a
  virtual call through slot 5 (the `SoundFileProvider` view's `get_file`). Callers (all uncredited): `0x001d04cc`
  (`0x001d03b0`), `0x001d1b7c` (`0x001d15d8`), `0x001d1d2c`/`0x001d2000` (`0x001d1c94`).
- **`Util::IsLoadedWaveArchive`** (`func_0016a888`, seq 37 a-F03): the reviewer's native form (upstream variable
  names, `NW_ASSERT`/`NW_ASSERTMSG` kept, retail result
  `WaveArchiveFileReader(waveArchiveFile, warcInfo.isLoadIndividual).GetWaveFile(noteInfo.waveIndex)`) with one
  names key; the C-linkage definition, its `game/sound_loader.h` prototype and seq 37's "two models"
  qualification are gone. Callers (uncredited): `0x001d5720`/`0x001d575c` in `WaveSound::DataLoadTask::Execute`
  (`0x001d5694`; upstream `snd_WaveSound.cpp:177`) and `0x001d0530` in `0x001d03b0`; each passes r0/r1 = file/index,
  r2 = the archive, r3 = the `SoundArchiveLoader` base and tests the pointer result.
- **`LoadHeader` view** (`func_00143b28`): see **C views retired, reduced and left**. The body is unchanged except
  that the INFO block's offset/size come from the embedded native reader (`GetInfoBlockOffset()`/
  `GetInfoBlockSize()`, the reader's inline wrappers of the `FileHeader` getters, called as `bl 0x001476ac`/
  `bl 0x0014766c` with `r0 = this + 0x13c`) and the loaded block goes to `SetInfoBlock` (`bl 0x001470bc`); the
  locals take the reader's `s32`/`u32` types (the `unsigned` form also MATCHes; not output-shaping).

## C views retired, reduced and left

**Retired** (no source or header uses them; word search over `src/` and `include/`):

| View | Was in | Native object now used |
| --- | --- | --- |
| `StreamDecodeState` (and its `func_00149374` prototype) | `game/sound_controller.h` | `SoundArchiveFileReader` |
| `SoundFileProvider`, `SoundFileCache` (local) | `src/wave8/func_0016a92c.cpp` | `SoundDataManager` |
| `SoundArchiveHeader` (header deleted) | `game/sound_archive_header.h` | `SoundArchiveFile::FileHeader` |
| `SoundContainerFile` (and the `func_0014766c`/`func_001476ac` prototypes) | `game/archive.h` | `SoundArchiveFile::FileHeader` |
| `MemoryFileReaderW9J`, `MemoryFileHeaderW9J` (header deleted; local copies in the `0x001470bc` unit) | `game/memory_file.h` | `SoundArchiveFileReader` |
| the `union { SoundContainerFile info; MemoryFileReaderW9J memory; }` pun | `game/sound_archive_loader.h` | `SoundArchiveFileReader reader` (one model of the embedded reader) |
| `EventDispatcher`, `EventRoute`, `PrimaryEventDispatcher`, `EventReceiver`, `RoutedEvent` (and the `func_001f261c` prototype) | `game/event_route.h` | `SoundDataManager`, `SoundFileManager`, `SoundArchiveLoader` |
| the C-linkage `func_0016a888` (second model of `Util::IsLoadedWaveArchive`) | `game/sound_loader.h`, `src/checkpoint10/func_0016a888.cpp` | `Util::IsLoadedWaveArchive` |

**Reduced, still a view:** `SoundArchiveLoaderW9J`/`SoundArchiveLoaderStateW9J` (`game/sound_archive_loader.h`) is
the `LoadHeader` view of the retail `RomSoundArchive`: `0x11c` reserved bytes of its `SoundArchive` base, the
game's `ResourceFile` model of its file reader at `+0x11c`, the **native** `SoundArchiveFileReader` at `+0x13c`
(the same offset as the `FileSoundController001d40a8` view's reader words) and the stored result at `+0x180`. The
pun is gone; the view stays because the native class cannot be compiled (next list). It is a C view of a native
class, now with native members (the one embedded reader); disclosed as a qualification.

**Left, with the reason each is still blocked:**

| View / function(s) | Size | Blocker |
| --- | ---: | --- |
| `PointerTableOwner` — `SoundDataManager::GetFileAddressFromTable` `0x001f1864` (`src/wave17/func_001f1864.c`); `ObjectLookupW19G` — `PlayerHeapDataManager::GetFileAddressFromTable` `0x001f27c0` (`src/wave19/func_001f27c0.c`) | 44 + 64 B | The upstream bodies are ready (packager probes), but ARMCC emits each member's non-virtual thunk `_ZThn12_…GetFileAddressFromTableEj` with the definition, and the image has none: the secondary-vtable cells are null (`0x00224520` in `SoundDataManager`'s, `0x00224880` in `PlayerHeapDataManager`'s vtable; armlink VFE). The in-place link refuses the unbound thunk under v20, and also under the v22 proposal (`vfe-gate-v22r2`, evidence only). Needs a linker rule that drops an unreferenced emitted thunk. |
| `MemoryInputStream` (`game/archive_runtime.h`) — `MemorySoundArchive::MemoryFileStream::Tell/CanRead/CanSeek/GetSize` `0x001f2010`/`2018`/`2020`/`2028` | 8 each | In-class inline virtuals of the pinned header. ARMCC emits their out-of-line copies only with the class vtable; the project header declares `~MemoryFileStream` out of line (2026-10-17) precisely so no unit emits that vtable, whose image cells (`0x00224774`) are VFE-nulled. Needs the key-function unit plus a VFE linker model (v22). `MemoryFileStream::Read` (`0x001d3f58`, not a view) is a 4-row near miss (retail advances `m_Position`; the min compare's order differs). |
| `FsFileStreamLayout` (`snd_fs_file_stream_read.cpp`), `W19ScrollOwner` (`func_001d34c0.c`), `BufferPosition` (`func_001f18a8.c`), `FileInputStream` (`func_001f18c8.cpp`) — `RomSoundArchive::RomFileStream::Read/Seek/Tell/GetSize`; with them `io::RomFileStream::Close/CanRead/CanSeek` (`0x001d3524`, `0x001f18b8`, `0x001f18c0`) | 412 B | The pinned `nw/io/io_RomFileStream.h` includes the absent `<nn/fs.h>` (no `nn::fs::FileReader` model; the game's `ResourceFile`/`ResourceStream`/`ResourceOwner` views stand for it in ~10 units), and the retail `io::RomFileStream` layout differs from the pin (reader pointer `+0x34`, `FilePosition` `+0x38`, offset/size `+0x40`/`+0x44`, error callback `+0x48`/`+0x4c`, flags `+0x50`/`+0x51`, from the accepted views). `Tell`/`GetSize`/`CanRead`/`CanSeek` are in-class inline virtuals (vtable `0x00224620`, VFE cells) as above. |
| `SoundArchiveLoaderW9J` (reduced) — `RomSoundArchive::LoadHeader`; `FileSoundController001d40a8`, `ResourceState001d0164`, `ResetState001d4850`, `ResourceOwner` — `RomSoundArchive::~RomSoundArchive` D1 `0x001d40a8` and D0 `0x001d01cc`, `SoundArchive::Finalize` `0x001d0164`, `SoundArchive::~SoundArchive` D2 `0x001d017c`, `SoundArchiveFileReader::Finalize` `0x001d4850`; `SoundResourceFactory` — `RomSoundArchive::detail_GetFileAddress` `0x001f2614` | 364 B | A native `RomSoundArchive` needs the `nn::fs`/`io::RomFileStream` model above (its retail file reader sits at `+0x11c`, before the archive reader at `+0x13c`, unlike the pin). `~RomSoundArchive` is that class's key function (emits vtable `0x002247e8`, D0 cell null) and `~SoundArchive` (`0x001d017c`) is `SoundArchive`'s (vtable `0x002244ac`, D0 cell null): v22 territory. `detail_GetFileAddress` is an in-class inline virtual (`return NULL`). The two `Finalize` members MATCH natively (`middleware`, `game`, `sdk`; packager probes `scratch/pk/c048/try/`), but their only caller is the C D1 (`bl` at `0x001d40d4`/`0x001d40e0`); defining them natively while that view calls them by address name would add alias rows, so they stay with it. |
| `SoundLoaderState`/`DirectSoundLoaderState`, `W24eSoundLoader`, `RegionHeapOwner`, `SoundRuntime`, `SoundPreparationParameters`, `WordPair` (`LoadItemInfo()`), the NoteOn views, `ArchiveFile`/`ResourceBlock`/`RelativeReference`/`ArchiveBlockReference`, `SoundWaveReader`/`SoundWaveFile`, `SoundArchiveAccess`, `SequencePlayer`/`SoundInstance`/`PoolList` | — | Not attempted here; unchanged from seq 37's table (key-function destructors and VFE, the `SoundHeap` lane, `snd_SoundArchivePlayer.h`/`snd_SequenceSound.h` that do not compile, an emitted out-of-line inline constructor, lane 1d, the stream/wave-file families, the SDK lock type, the driver lanes). |

## `ORIGINAL BUG:` rule (seq 37 a-F01)

One rule for the snd reader units: **an `ORIGINAL BUG:` label marks an unchecked use that the original code
performs for input the function accepts — a malformed or mismatched sound file, or an out-of-range index or string
— with the trigger stated exactly; `NW_ASSERT`/`NW_WARNING` are empty in this build and do not count as checks. A
label is withdrawn only where the code itself makes the path impossible (an earlier check or fault). Where the
program's callers are not expected to supply the trigger, the label says so as `[INFERENCE]`.** It is the rule of
the accepted family (`GetFileBlockOffset`, the `WaveArchiveFile::FileHeader` getters, the stream-file headers) and
of reviewer a's second option.

Applied to the four sites a-F01 named:

- `func_0016a888` (`Util::IsLoadedWaveArchive`, wave-sound): **label restored.** ReadNoteInfo's result is not checked;
  for a wave-sound file whose note 0 wave-id index lies outside the file's own wave-id table the read fails and
  writes nothing (`WaveSoundFileReader::ReadNoteInfo`, credited `snd_WaveSoundFileReader.cpp`), and the
  uninitialised `noteInfo.waveArchiveId`/`waveIndex` are used (`WaveSoundNoteInfo` has no constructor). The
  unchecked `ReadWaveArchiveInfo` stays a plain comment: a failed read leaves the constructor defaults, and
  `[INFERENCE]` it cannot fail after `mgr` resolved the same id (as at `0x0016a708`).
- `func_001f2700` (`WaveSoundFileReader::ReadWaveSoundInfo`, an out-of-range index), `func_00185a88` and
  `func_0015276c` (`BankFileReader`, a CBNK file without an info block): **labels kept**, unchanged (sources not
  touched).

Applied to this checkpoint's units: `FileHeader::GetInfoBlockSize/Offset` (a header without an INFO reference
makes `GetReferenceBy` return NULL, read unchecked at address `0x8`/`0x4`); `SoundArchive::SetExternalFileRoot`
(`extFileRoot[len - 1]` is read before an empty root, and a root of 256 or more characters, or 255 without a
trailing `/`, has its `/` or terminator written past the 256-byte `m_ExtFileRoot`; `[INFERENCE]` its only caller,
`RomSoundArchive::Open`, passes the archive path's directory part, empty when the only `/` is the first
character and at most 255 characters). No other new or moved unit has a label; the accepted `func_0016a708`
labels are unchanged.

## Headers (`7` modified, `0` new, `2` removed)

| Header | Change |
| --- | --- |
| `nw/snd/snd_SoundDataManager.h` | `internal::SoundFileManager` gains `virtual ~SoundFileManager() {}` ahead of `GetFileAddress` (dated notice line): the retail `GetFileAddressImpl` calls `m_pFileManager->GetFileAddress` through vtable offset 8 (`ldr r2, [r1, #8]` at `0x001f181c` / `0x001f4df4`), after the destructor pair; with the pinned interface the call is through offset 0 (MISMATCH at `+0x1c`). No data layout changes; no unit defines or derives from `SoundFileManager`, and no vtable is emitted. |
| `nw/snd/snd_Util.h` | Comments only (dated notice line): the wave-sound `IsLoadedWaveArchive` overload is now defined natively. |
| `game/sound_archive_loader.h` | The `LoadHeader` view embeds the native `SoundArchiveFileReader` in place of the union pun; includes `<preinclude.h>` and `nw/snd/snd_SoundArchiveFileReader.h` (its only includer is the `LoadHeader` unit). |
| `game/archive.h` | `SoundContainerFile` and the two `FileHeader` getter prototypes removed. |
| `game/event_route.h` | The four event classes, `RoutedEvent` and the `func_001f261c` prototype removed. |
| `game/sound_controller.h` | `StreamDecodeState` and its `func_00149374` prototype removed. |
| `game/sound_loader.h` | The `func_0016a888` prototype removed. |
| `game/memory_file.h`, `game/sound_archive_header.h` | Deleted (no includer left). |

Re-verification: **282** units of the composed ledger include a modified header (closure over `#include`): the 11
candidate units and **271** accepted units outside the scope (294 functions; 9 of them R1 caller units). All re-MATCH
with `tools/match.py` under their ledger profiles (R1 helpers as `--extra-source`), and the full candidate build
re-verifies them. Per header: `snd_Util.h` 175, `game/archive.h` 91, `game/sound_controller.h` 20,
`game/event_route.h` 9, `snd_SoundDataManager.h` 6, `game/sound_loader.h` 2, `game/sound_archive_loader.h` 1 (the
per-unit list is the packager's private `scratch/pk/c048/includers.json`).

## `config/names.json`

`+3` keys, `-2` keys, `2` kind/evidence updates (applied on c047's file):

- Added: `_ZN2nw3snd8internal4Util19IsLoadedWaveArchiveEPKvjRKNS0_12SoundArchiveERKNS1_18SoundArchiveLoaderE`
  (`0x0016a888`), `_ZNK2nw3snd16SoundDataManager18GetFileAddressImplEj` (`0x001f1800`),
  `_ZThn12_NK2nw3snd16SoundDataManager18GetFileAddressImplEj` (`0x001f4dd8`); each declared in the pinned upstream
  header (the first with a different result type; the retail result is project-declared in `snd_Util.h`), evidence
  `[INFERENCE]` with the call or vtable references above. No library-internal project name is added.
- Removed: the game names `_ZN15EventDispatcher8dispatchEP11RoutedEvent` (`0x001f1800`) and
  `_ZN10EventRoute8dispatchEP11RoutedEvent` (`0x001f4dd8`) (c008), which were project names on a NintendoWare
  member and its thunk.
- `SoundDataManager::InvalidateData` (`0x001d01dc`) and `SoundArchive::SetExternalFileRoot` (`0x001469cc`): kind
  `unmatched_function` → `function`, evidence extended.

## Alias-binding scan

Every undefined symbol of every credited object resolved through `config/names.json` (or its `func_` address) to
its providing unit, flagged when the provider does not define it (c042's scan; packager script
`scratch/pk/c048/alias.py`, private), against c047's prepare build `build/c047-fable-wave1-a` (seq 39 + c047) with
c047's names:
**`0` rows added, `2` removed** (`204` rows remain, all inherited): the two rows of the retired
`src/wave14/func_001f1800.cpp` and `src/wave14/func_001f4dd8.cpp`, which referenced the native
`SoundArchiveLoader::GetFileAddressFromSoundArchive` (`src/nw4c/snd_SoundArchiveLoader.cpp`) by its address name
`func_001f261c` (seq 37's first inherited row). The moved units reference only native names their providers
define; the `LoadHeader` view references the three `SoundArchiveFileReader`/`FileHeader` members by their native
names, and its two file-reader callees (`func_00146dfc`, `func_00146d98`) by the address names their C providers
define. Object hashes equal both receipts.

## Reopened removed-helper (R1) callers

Every `include/` change reopens all removed-helper callers: the **65** of the composed base (the 63 of seq 37 plus
c046's two panel constructors, seq 39), **65 functions in 63 units, 119 rows, 29,056 B**; this checkpoint adds none and
moves none of their sources. Nine of the units also include a modified header (`question_choice_text_controller.c`,
`question_handwriting_refresh_item.c`, `question_handwriting_toggle_answer_view.c`, `question_prompt_header_init.c`,
`scene_11_question_setup.cpp`, `scene_12_question_setup.cpp`, `training_item_category_step.c`, `func_001ddde4.c`,
`func_00169018.c`, through `game/archive.h`). All 63 units re-MATCH with their helper units as `--extra-source`.
Each row is **QUALIFIED [INFERENCE]**: the selected `armlink5-inline-branchnop-v20` R1 rewrites establish the
surviving instructions only, not the historical existence, identity or outlining of the removed candidate-only
helpers. In the candidate build receipt every linker-rewrite row (332 functions), every U1/special-member record
and the one literal-rebinding unit (`descriptors_question_prompts.cpp`) equal c047's prepare build
`build/c047-fable-wave1-a` (receipt `accept/c047-fable-wave1/receipts/c047-fable-wave1-a.json`) in caller, rule,
offset, target, word, removed symbol and size (object paths and the
link-order `section_index` aside). Inherited output-shaping qualifications of these rows (seq 37 list: `func_001a40bc`,
`func_001a0250`, `func_001b8c14`, `func_001de2c0`, `func_001616f8`, `func_001bc5ac`, `func_00179ad8`,
`func_001ddfb4`) and the explicit `ItemPage` table installed by `func_0015f890` (`data_00223508`) are unchanged.

| Caller | Size | Source | Removed helper and call offsets |
|---|---:|---|---|
| `func_0010be58` | 60 B | `src/models/func_0010be58/func_0010be58.c` | `result_failure_bits` (inline_insn: +0x24) |
| `func_00112628` | 36 B | `src/models/linear_buffer/func_00112628.c` | `InitializeLinearBufferAllocator` (inline_insn: +0xc) |
| `func_00112b5c` | 36 B | `src/models/linear_buffer/func_00112b5c.c` | `InitializeLinearBufferAllocator` (inline_insn: +0xc) |
| `func_001131d4` | 36 B | `src/models/linear_buffer/func_001131d4.c` | `InitializeLinearBufferAllocator` (inline_insn: +0xc) |
| `func_00134190` | 124 B | `src/wave20/func_00134190.cpp` | `destroy_text_writer_copy` (inline_nop: +0x60) |
| `func_0013f06c` | 164 B | `src/models/func_0013f06c/func_0013f06c_unbound.cpp` | `frame_heap_release_lock` (inline_nop: +0xc); `frame_heap_release_unlock` (inline_nop: +0x90) |
| `func_0015f890` | 44 B | `src/models/func_0015f890/func_0015f890.cpp` | `completeTextResourceDestruction` (inline_nop: +0x1c) |
| `func_0015f8f0` | 500 B | `src/game/scenes/scene_12_question_setup.cpp` | `r41279_item_identifier` (inline_insn: +0x12c, +0x148); `tier4_page_count` (inline_insn: +0x34); `tier4_panel_set_answer_id` (inline_insn: +0x13c) |
| `func_00161650` | 168 B | `src/game/scenes/scene_12_exit_impl.cpp` | `release_choice_transient` (inline_nop: +0x48) |
| `func_001616f8` | 984 B | `src/game/scenes/scene_12_init.cpp` | `TU924_page_count` (inline_insn: +0x4c); `TU924_reset_prompts` (inline_nop: +0x74) |
| `func_00167284` | 88 B | `src/wave19/func_00167284.c` | `register_animation_state_cleanup` (inline_nop: +0x34) |
| `func_001686dc` | 748 B | `src/game/scenes/scene_11_question_setup.cpp` | `r41279_item_identifier` (inline_insn: +0x250, +0x26c); `tier4_item_hint_id` (inline_insn: +0x1c4); `tier4_page_count` (inline_insn: +0x74); `tier4_panel_set_answer_id` (inline_insn: +0x260) |
| `func_00168d14` | 168 B | `src/models/func_00168d14/func_00168d14.c` | `set_character_panel_minimum` (inline_insn: +0x8c) |
| `func_00169018` | 144 B | `src/models2/training_visibility/func_00169018.c` | `r41279_item_category` (inline_insn: +0x44) |
| `func_001690a8` | 592 B | `src/game/question/question_handwriting_refresh_item.c` | `tier4_item_hint_detail_text` (inline_insn: +0x44, +0x54); `tier4_item_hint_id` (inline_insn: +0x34, +0x60); `tier4_item_name_count` (inline_insn: +0xf8, +0x114, +0x150) |
| `func_0016e270` | 144 B | `src/wave12/func_0016e270.cpp` | `register_prompt_manager_cleanup` (inline_nop: +0x64) |
| `func_00171208` | 96 B | `src/game/menu/my_kanken_fade_out_start.cpp` | `set_scene_index` (inline_insn: +0x4) |
| `func_00171994` | 96 B | `src/game/training/training_fade_out_start.cpp` | `set_scene_index` (inline_insn: +0x4) |
| `func_00172e00` | 96 B | `src/models/func_00172e00/transition-qualified-removed.cpp` | `set_completion` (inline_insn: +0x4) |
| `func_00173078` | 116 B | `src/checkpoint12/intake-r29/final_func_00173078/func_00173078.cpp` | `item_page_kind` (inline_insn: +0x40) |
| `func_001730ec` | 116 B | `src/models/func_001730ec/func_001730ec_removed.c` | `w19_item_category` (inline_insn: +0x40); `w19_item_value` (inline_insn: +0x54) |
| `func_00176e24` | 608 B | `src/engine/scene/scene_release_components.c` | `release_deferred_list16` (inline_nop: +0x1c); `release_deferred_list20` (inline_nop: +0x10) |
| `func_00179ad8` | 624 B | `src/game/question/question_choice_text_controller.c` | `tier4_item_hint_detail_text` (inline_insn: +0x50, +0x60); `tier4_item_hint_id` (inline_insn: +0x40, +0x6c); `tier4_item_name_count` (inline_insn: +0x1a4, +0x1f4); `tier4_page_count` (inline_insn: +0x108) |
| `func_001819f4` | 88 B | `src/wave18/func_001819f4.c` | `register_drawing_input_cleanup` (inline_nop: +0x34) |
| `func_00185bfc` | 92 B | `src/wave7/func_00185bfc.c` | `register_stream_manager_cleanup` (inline_nop: +0x34) |
| `func_00185d1c` | 88 B | `src/wave4/func_00185d1c.c` | `register_object_manager_cleanup` (inline_nop: +0x34) |
| `func_001916e8` | 88 B | `src/wave7/func_001916e8.c` | `register_stream_manager_cleanup` (inline_nop: +0x34) |
| `func_001a00f8` | 264 B | `src/models/func_001a00f8/func_001a00f8.c` | `r4040_transition_active` (inline_insn: +0x28) |
| `func_001a0250` | 768 B | `src/game/scenes/scene_07_init.cpp` | `initialize_category_panel` (inline_nop: +0xf8); `initialize_handle_panel` (inline_nop: +0xc4); `initialize_selector` (inline_nop: +0xb8) |
| `func_001a2814` | 480 B | `src/models/func_001a2814/func_001a2814_tu.cpp` | `tu441_update_secondary` (inline_nop: +0x38) |
| `func_001a3ee0` | 412 B | `src/models/func_001a2814/func_001a2814_tu.cpp` | `tu441_transition_active` (inline_insn: +0x28) |
| `func_001a40bc` | 764 B | `src/game/scenes/scene_09_init.cpp` | `initialize_category_panel` (inline_nop: +0xc4); `initialize_handle_panel` (inline_nop: +0x90); `initialize_selector` (inline_nop: +0x84) |
| `func_001a8048` | 412 B | `src/models/transition_setters/func_001a8048_value_setter.c` | `transition_active` (inline_insn: +0x28) |
| `func_001a8224` | 700 B | `src/game/scenes/scene_08_init.cpp` | `initialize_category_panel` (inline_nop: +0xb4); `initialize_handle_panel` (inline_nop: +0x80); `initialize_selector` (inline_nop: +0x74) |
| `func_001ab680` | 2,212 B | `src/game/scenes/scene_10_flow.cpp` | `tier4_pageset_set_content` (inline_insn: +0x5a8, +0x6bc) |
| `func_001ac040` | 448 B | `src/game/scenes/scene_10_init.cpp` | `initialize_category_panel` (inline_nop: +0x94); `initialize_handle_panel` (inline_nop: +0x70); `initialize_selector` (inline_nop: +0x64) |
| `func_001ae908` | 220 B | `src/game/common/touch_panel_constructors.cpp` | `_ZN14InputRectangleC1Effff, _ZN14InputRectangleC2Effff` (inline_insn: +0x94) |
| `func_001b0978` | 956 B | `src/game/scenes/scene_04_init.cpp` | `initialize_category_panel` (inline_nop: +0x180); `initialize_handle_panel` (inline_nop: +0x15c) |
| `func_001b48c8` | 88 B | `src/checkpoint10/func_001b48c8.c` | `register_sound_resource_cache_cleanup` (inline_nop: +0x34) |
| `func_001b6310` | 220 B | `src/game/common/touch_panel_constructors.cpp` | `_ZN14InputRectangleC1Effff, _ZN14InputRectangleC2Effff` (inline_insn: +0x94) |
| `func_001b8424` | 1,252 B | `src/game/dictionary/kanji_dict_detail_step.c` | `tier4_menu_row_selected` (inline_insn: +0x334, +0x348) |
| `func_001b8908` | 664 B | `src/models/func_001b8908/func_001b8908_removed.cpp` | `L034_get_selected` (inline_insn: +0x1d0, +0x1e4); `L034_set_input_enabled` (inline_insn: +0x40, +0x1c8) |
| `func_001b8c14` | 908 B | `src/game/scenes/scene_15_init.cpp` | `initialize_category_panel` (inline_nop: +0x130); `initialize_handle_panel` (inline_nop: +0xc8); `initialize_selector` (inline_nop: +0xb0) |
| `func_001b9f18` | 700 B | `src/models/func_001b9f18/func_001b9f18.cpp` | `scene_drawing_state` (inline_insn: +0x204) |
| `func_001ba338` | 640 B | `src/game/scenes/scene_02_init.cpp` | `initialize_user_geometry` (inline_nop: +0xc0) |
| `func_001bbfc4` | 604 B | `src/game/scenes/scene_16_detail_update.cpp` | `tier4_menu_row_selected` (inline_insn: +0x1c8, +0x1dc) |
| `func_001bc5ac` | 924 B | `src/game/scenes/scene_16_init.cpp` | `initialize_category_panel` (inline_nop: +0x13c); `initialize_handle_panel` (inline_nop: +0xd4); `initialize_selector` (inline_nop: +0xbc); `set_message_layout_ready` (inline_insn: +0x70) |
| `func_001bd68c` | 696 B | `src/models/func_001bd68c/func_001bd68c.cpp` | `r41262_drawing_state` (inline_insn: +0x204) |
| `func_001bdc7c` | 252 B | `src/game/scenes/scene_17_init.cpp` | `initialize_handle_panel` (inline_nop: +0x7c); `initialize_selector` (inline_nop: +0x64) |
| `func_001c09e8` | 840 B | `src/game/user/user_setup_name_input_update.c` | `scene_drawing_state` (inline_insn: +0x218) |
| `func_001c21c8` | 184 B | `src/game/menu/menu_calendar_view_get_instance.cpp` | `register_display_collection_cleanup` (inline_nop: +0x8c) |
| `func_001ddde4` | 464 B | `src/models/func_001ddde4/func_001ddde4.c` | `r41279_item_category` (inline_insn: +0x128, +0x164); `r41279_item_identifier` (inline_insn: +0x68) |
| `func_001ddfb4` | 780 B | `src/game/question/question_handwriting_toggle_answer_view.c` | `r41279_item_category` (inline_insn: +0xb4); `r41279_item_identifier` (inline_insn: +0x218, +0x234); `tier4_panel_set_answer_id` (inline_insn: +0x228) |
| `func_001de2c0` | 568 B | `src/game/question/question_prompt_header_init.c` | `r41279_item_category` (inline_insn: +0x1e4); `tier4_page_count` (inline_insn: +0x38) |
| `func_001dfcb0` | 472 B | `src/game/training/training_item_category_step.c` | `r41279_item_category` (inline_insn: +0xa4) |
| `func_001e0afc` | 1,740 B | `src/models/func_001e0afc/training_initialize_grouped_reset.cpp` | `TU924_page_count` (inline_insn: +0xb0); `TU924_reset_optional` (inline_nop: +0x228); `TU924_reset_prompts` (inline_nop: +0x170) |
| `func_001e30a0` | 464 B | `src/game/training/question_handwriting_input_step.c` | `scene_drawing_state` (inline_insn: +0x13c) |
| `func_001e52a8` | 944 B | `src/game/extra/name_edit_input_update.c` | `r41262_drawing_state` (inline_insn: +0x288) |
| `func_001e5d38` | 116 B | `src/models2/counted_resources/func_001e5d38.cpp` | `w19_item_category` (inline_insn: +0x40) |
| `func_001e6df8` | 328 B | `src/game/common/item_page_set_populate.c` | `set_item_page_limit` (inline_insn: +0xdc) |
| `func_001eade0` | 248 B | `src/wave18/func_001eade0.cpp` | `register_style_owner_cleanup` (inline_nop: +0xc0) |
| `func_001ed874` | 828 B | `src/models/func_001ed874/func_001ed874.cpp` | `initialize_category_panel` (inline_nop: +0x164); `initialize_handle_panel` (inline_nop: +0x124); `initialize_selector` (inline_nop: +0x118) |
| `func_001f580c` | 96 B | `src/checkpoint10/func_001f580c_default.c` | `register_resource_service_lock_cleanup` (inline_nop: +0x14) |
| `func_00214d18` | 132 B | `src/sdk/apt/apt_static_init.c` | `register_waitable_handle_cleanup` (inline_nop: +0x44) |
| `func_00216518` | 124 B | `src/wave20/func_00216518.cpp` | `destroy_text_writer_copy` (inline_nop: +0x60) |

## Explicit dispatch tables, extensions, model uses

- No new or moved unit defines, installs or calls through an explicit table; the virtual calls are genuine
  virtuals of the upstream classes (`SoundFileManager::GetFileAddress`, `SoundArchiveLoader::GetFileAddressImpl`/
  `GetFileAddressFromTable`). The reopened `func_0015f890` keeps its qualified `ItemPage` table (`data_00223508`).
- No ARMCC extension in any new or moved unit. Reopened unchanged R1 callers with a direct `__forceinline`:
  `func_001b8908`, `func_001bdc7c`, `func_001c09e8`, `func_001e52a8`, `func_001b8424`; `func_00214d18` keeps
  `__schedule_barrier()`. The untouched `snd_fs_file_stream_read.cpp` keeps its recorded intrinsics.
- **v20 and literal v1.** No new linker-rewrite row, literal rebinding or U1 record: the new and moved functions have
none (the native `GetFileAddressImpl` keeps the two `nop` words of the accepted view at `0x001f1840`/`0x001f4e18`
and `InvalidateData` the one at `0x001d02d8` as compiled bytes, not rewrites), and the whole-ledger records equal
c047's prepare build (above). No model transition.

## Linker-model needs found here (for the next linker model)

Both are armlink Virtual Function Elimination (VFE) effects that the selected v20 model (and the v22 proposal as of
`vfe-gate-v22r2`, evidence only) does not reproduce; each blocks native definitions whose bodies are otherwise ready.

1. **Drop an emitted non-virtual thunk whose image vtable cell is null (unreferenced-thunk drop).** ARMCC emits
   `_ZThn12_…` with every definition of a virtual that overrides a secondary-base function (here
   `SoundArchiveLoader` at `+0x0c`). When armlink's VFE removed the thunk, the image has no address for it and the
   in-place link refuses the unbound symbol (`error: unresolved symbol '_ZThn12_…'`).
   - `SoundDataManager::GetFileAddressFromTable` (`0x001f1864`, 44 B; view `PointerTableOwner`): thunk
     `_ZThn12_NK2nw3snd16SoundDataManager23GetFileAddressFromTableEj`, secondary cell `0x00224520` = 0 (vtable
     `0x002244ec`, offset-to-top word at `0x0022450c`).
   - `PlayerHeapDataManager::GetFileAddressFromTable` (`0x001f27c0`, 64 B; view `ObjectLookupW19G`): thunk
     `_ZThn12_NK2nw3snd8internal21PlayerHeapDataManager23GetFileAddressFromTableEj`, secondary cell `0x00224880` = 0
     (vtable `0x0022484c`).
   - The mirror case (primary eliminated, thunk kept) needs the same rule for the primary entry:
     `SoundDataManager::SetFileAddressToTable` (primary cell `0x00224500` = 0; thunk `0x001f4d38`, accepted as the C view
     `func_001f4d38`; packager probe: `unresolved symbol '_ZN2nw3snd16SoundDataManager21SetFileAddressToTableEjPKv'`),
     and `[INFERENCE]` `PlayerHeapDataManager::SetFileAddressToTable`/`GetFileAddressImpl` (primary cells `0x00224860`/
     `0x00224868` = 0; thunks `0x001f4d5c`/`0x001f4e3c` named, uncredited).
   - Counter-example that already works: when both cells are live, the thunk is emitted as a full this-adjusted copy
     and binds (`SoundDataManager::GetFileAddressImpl` `0x001f1800` + `0x001f4dd8`, credited here).
2. **Emit a class vtable with VFE-eliminated (null) cells, keeping the out-of-line copies of in-class inline virtuals
   that the image retains.** ARMCC emits an in-class inline virtual out of line only with the vtable (key-function
   unit, or every user for a class without one). The image keeps the referenced ones as separate functions and nulls
   the rest, including D1/D0; the project therefore declares such destructors out of line so that no unit emits the
   vtable (`snd_MemorySoundArchive.h`, 2026-10-17), which leaves the inline members without a native provider.
   - `MemorySoundArchive::MemoryFileStream` vtable `0x00224774` (vptr `0x0022477c`): live cells only `CanRead`
     `0x001f2018` (slot 3), `Read` `0x001d3f58` (9), `Close` `0x001d3fd0` (14), `GetSize` `0x001f2028` (15), `Seek`
     `0x001d3fa0` (16), `CanSeek` `0x001f2020` (19), `Tell` `0x001f2010` (21); every other cell, including D1/D0 and
     `GetRuntimeTypeInfo`, is 0. Blocks the four inline members (view `MemoryInputStream`).
   - Same pattern: `RomSoundArchive::RomFileStream` vtable `0x00224620` (`Tell` `0x001f18a8`, `GetSize` `0x001f18c8`,
     `io::RomFileStream::CanRead`/`CanSeek` `0x001f18b8`/`0x001f18c0`); `RomSoundArchive` `0x002247e8` (D1 `0x001d40a8`
     live, D0 null; inline `detail_GetFileAddress` `0x001f2614`); `SoundArchive` `0x002244ac` (D1/D2 `0x001d017c` live,
     D0 null), whose destructors are the key functions.

## Caller-contract audit (`tools/argcheck.py`)

Composed ledger (seq 39 + c047 + c048), flock'd: exits 2 with the inherited review list; summary 3,253 functions, 103
issues, 60 flagged, 590 notes, 897 unchecked. First packaged on seq 37 + c045-r2 + c046 + c047, where the issue
rows (65 distinct) and note rows (346 distinct), per function and kind with declaration lines ignored, equalled the
c047 packager's composed run exactly (3,251 / 103 / 60 / 592 / 890); on seq 39 the only change is one note fewer,
`func_001670e4` `declared_inputs_not_observed: s2` (c046's post-review correction). No function of this checkpoint
has an issue or a note (all are C++ units, unchecked, or uncalled C callee sites).

## Targets not packaged (step 3 re-try)

| Function | Bytes | Status |
| --- | ---: | --- |
| `SoundArchiveLoader::LoadData` `0x00192ec8` | 584 | Still blocked: its only accepted caller, the C `func_0010a704`, passes the `RegionHeapOwner` view as the allocator; needs the native `SoundHeap` lane (6 units). |
| `0x00153960`, `driver::VoiceManager::AllocVoice` `0x0017e500`, `driver::Voice::Calc` `0x0014eec8`, `driver::ChannelManager::Alloc` `0x001d5528` | 1,296 | Still blocked on the driver `Voice`/`VoiceManager`/`ChannelManager` C views and native `LinkListImpl` (c044 HELD). |
| `func_001d4464`, `func_00183d3c`, `LoadBank`, `LoadImpl`, `0x0016a29c`, `0x001d417c`, `0x00140970` | — | Already credited (c037-r2, c042-r3). |
| `WaveArchiveFileReader::WaveArchiveFileReader` `0x00183c84` | 184 | Near miss (≥21 rows): the original inlines `HasIndividualLoadTable` with the `CWAT` constant known in its unit, whose accepted definition lives in `snd_WaveArchiveFileReader__HasIndividualLoadTable.cpp`. |
| `SoundArchiveLoader::LoadWaveSound` `0x00131030` | 404 | Near miss (~60 rows) with the upstream body. |
| `MemoryFileStream::Read` `0x001d3f58` | 72 | Near miss (4 rows), above. |
| `SoundArchiveFileReader::ReadStreamSoundInfo` `0x001f2bac`, `SoundArchiveLoader::ReadFile` `0x001839cc`, `SoundDataManager::Initialize` `0x00143710` | 1,436 | Not attempted (the probably misnamed callee `0x001f22b8`; the `FileStreamHandle` stub; the DriverCommand lane). |

## Gates (composed seq 39 + c047 + c048)

- `tools/match.py` (frozen profiles, v20, literal v1; R1 helper units as `--extra-source`): **MATCH** for all 11
  candidate units (2 new + 10 moved functions) and for every unit in the re-verification set: the 282 header-affected
  units, the 63 R1 caller units and c047's extras (336 units, 0 failures; private `scratch/pk/c048/rematch-s39.json`;
  the same set also re-MATCHed on the first seq 37 composition).
- `tools/interfaces.py check --matches <composed> --allow-unchecked-cpp`: 3,167 units, 2,045 checked, 1,122
  unchecked (C++); **0 disagreements, 0 policy findings**.
- `tools/argcheck.py` (flock'd): as above; no new finding.
- Alias-binding scan: 0 added, 2 removed (above).
- One serialized fresh candidate build on this composition, `pk-c048-snd-native-views-s39-try1`: **PASS, 3,253 /
  4,545 functions; 445,608 / 1,120,082 B**; `credited_functions_exact`, `code_bin_identical`, `exefs_code_identical`;
  its receipt's source and header hashes (803 headers) equal the committed files. (`pk-c048-snd-native-views-try1`
  passed with the same totals on the seq 37 + c045-r2 + c046 + c047 composition before the rebase.)
- `tools/readability_report.py --check`: PASS.
- `git diff --check` clean; no ROM bytes, keys, disassembly or compilers committed.

## Seq 37 post-review items

| Item | Status in this checkpoint |
| --- | --- |
| **b-F01** (C views missing from the inherited table) | `SoundArchiveFileReader()` `0x00149374`: retired (native). `SoundDataManager`/`PlayerHeapDataManager::GetFileAddressFromTable` `0x001f1864`/`0x001f27c0`: left (eliminated thunks, above). `MemoryFileStream` Tell/CanRead/CanSeek/GetSize: left (in-class inline virtuals, VFE). `RomFileStream` Read/Seek/Tell/GetSize: left (`nn::fs`/`io::RomFileStream` model). |
| **b-F02** list (seq 37 r3) | `SoundFileProvider` `0x0016a92c`, `SoundArchiveHeader` `0x00147054`, `SoundContainerFile` `0x0014766c`/`0x001476ac`: retired. `SoundArchiveLoaderW9J` `0x00143b28`: reduced (pun gone; native reader; still a view). `FileSoundController001d40a8` `0x001d40a8` with `0x001d0164`/`0x001d017c`/`0x001d4850`, and `SoundResourceFactory` `0x001f2614`: left (native `RomSoundArchive`, key-function destructors). |
| **a-F01** (two `ORIGINAL BUG:` rules) | One rule, stated above and applied to all four sites (`0x0016a888` label restored; the other three kept) and to this checkpoint's units. |
| **a-F02** (19 project names on retail-only `nw::snd` members) | Unchanged seq 37 qualification. This checkpoint adds no project name to a library internal; it removes the two game names that sat on `SoundDataManager::GetFileAddressImpl` and its thunk. |
| **a-F03** (native `IsLoadedWaveArchive` at `0x0016a888`) | Done (reviewer's form, one names key); the two-model qualification is withdrawn. |
| **b notes** (stale `__sti___` evidence wording; game names at R1 callers; `func_00192ec8` parameter names in `func_0010a704`) | Not addressed (no byte effect; outside this checkpoint's units). |

## Coordination

- c045-r2 (seq 38), c046 (seq 39) and c047 (on main, preparing): no shared function, unit, move, name key or
  modified header; their changes are inside the composed base and every gate above.
- c044-linklist-native (HELD): no shared header (it changes `ut_LinkList.h`, `sound_runtime.h`, `audio_voice.h` and
  others, none of this checkpoint's); whichever lands second re-MATCHes the other's includers.
- Linker model v22 (in progress): would be the place for a rule that drops an unreferenced emitted non-virtual thunk
  (the two `GetFileAddressFromTable` members) and for the VFE-stripped vtables behind the `MemoryFileStream`/
  `RomFileStream` inline virtuals and the `RomSoundArchive`/`SoundArchive` destructors; neither is attempted here.

## Post-review corrections (seq 41 finalize)

Both blind reviews (`claude-c048-a`, `claude-c048-b`) returned `PASS_WITH_QUALIFICATIONS` with no blocker or major finding. Open items, none with a byte effect, for the next sound-library checkpoint:

- **b-F01:** the `ORIGINAL BUG:` rule above is not yet applied family-wide: `ReadNoteInfo` (`0x00185764`) has no label although its sibling `ReadWaveSoundInfo` (`0x001f2700`) keeps one for the same out-of-range trigger, and `GetInstrument` (`0x001f44bc`) reads `item[programNo]` before any range check without one.
- **a-F01 / b-F02:** at `0x0016a888` the unchecked `ReadWaveArchiveInfo` result is left unlabelled on a false premise: `detail_GetFileAddressByItemId` also resolves sound, bank and group ids, so a mismatched file makes the read fail (harmlessly: the reader marks it invalid and `GetWaveFile` returns NULL). By the rule the label stays, with an `[INFERENCE]` note; the accepted `0x0016a708` uses the same wording and changes with it.
- **b-F03:** `ResetState001d4850` is still a second model of `SoundArchiveFileReader`; the statement above that replacing it would add alias rows is wrong — the D1 destructor view with a native reader and a native `Finalize()` call matches under `game`, and a native `Finalize` matches under `game` and `middleware`.
- **a-F02 / b notes:** the bytes prove two vtable slots before `GetFileAddress`, not that they are a destructor; the notice in `snd_SoundDataManager.h` is marked `[INFERENCE]`. `func_00146d98` has no provider in the ledger although the text says it does; the base text still describes c047 as being prepared (it is seq 40); the "outside the review scope" includer count includes 9 in-scope R1 units; `bl 0x1f2b90` calls `GetWaveArchiveCount`, not `GetSoundArchive`; the `SetExternalFileRoot` caller comment should also name `\` as a path separator.
