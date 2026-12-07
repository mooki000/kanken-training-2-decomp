# Known Issues — `c037-snd-native-providers-r2`

## Scope & Summary

`c037-snd-native-providers-r2` remediates `c037-snd-native-providers` (reviews `claude-c037-a` FAIL,
`claude-c037-b` PASS_WITH_QUALIFICATIONS; answers in **Revisions from c037** at the end). It is staged on main
`5b552eb3d` (Seq 30 ledger; the c037 stage commit `204c13f24` was reverted there and is re-applied here with the
fixes). It is composed and gated over `config/matches.json` (Seq 30) plus
`config/candidates/c037-snd-native-providers-r2.json`, under the live models **`armlink5-inline-branchnop-v20` +
`anonymous-string-records-v1`** (no model transition). Units, moves, profiles, credited functions and every
function body are those of c037; r2 changes notices, comments, the `sound_loader.h` comment and this document.

It adopts native `nw::snd` providers in place of accepted C views so that the native sound-archive loader can be
credited without binding native member names onto C providers (the standing non-adopting-provider rule: `c012`
hold 23, `codex-c023-r2-b F10`, the c036 "Targets Not Packaged" table). Work of agent claude-snd
(`scratch/workers/claude-snd/out/provider_adoption/`), packaged and extended by PackSnd (the two
`WaveArchiveFile::FileHeader` info-block members, so that no wave-archive member keeps a C view).

It lands **`2`** brand-new Phase 2 functions, **`+448 B`** (sizes from `config/catalogue.json`). If finalized as
prepared, progress would move from Seq 30 (`3,142 / 4,545` functions, `69.13%`; `416,808 / 1,120,082 B`,
`37.21%`) to **`3,144 / 4,545` (`69.17%`)** and **`417,256 / 1,120,082 B` (`37.25%`)**. These are projected
candidate totals, not LIVE progress; the packager's candidate build `pk-c037-snd-native-providers-r2-try1`
on this base reports exactly these credited totals (`PASS`, `code.bin` and ExeFS `.code` identical).

**Review footprint: `82` functions** = `2` new + `16` moved (native rewrites at new paths, `708 B`) + `8`
functions of `3` units revised in place (`316 B`) + `56` reopened unchanged R1 callers (`23,060 B`).

### New functions

| Function | Size | Profile | Source | Author | Name |
| --- | ---: | --- | --- | --- | --- |
| `func_001d4464` | 76 B | `middleware` | `src/nw4c/snd_ExternalSoundPlayer__GetLowestPrioritySound.cpp` | claude-snd | `nw::snd::internal::ExternalSoundPlayer::GetLowestPrioritySound()` |
| `func_00183d3c` | 372 B | `middleware` | `src/nw4c/snd_SoundArchiveLoader__LoadIndividualWave.cpp` | claude-snd | `nw::snd::internal::SoundArchiveLoader::LoadIndividualWave(ItemId, u32, SoundMemoryAllocatable*, size_t)` |
| **Total (2)** | **448 B** | | | | |

### Moved functions (`16`, `708 B`; every one re-MATCHes at its new path)

Each accepted C (or C-view C++) provider is replaced by a native definition in its own translation unit; the old
source is retired (no other function remained in it) except `sys_pilot_a_mixed_helpers.c`, which keeps its six
other functions. All are declared in `config/candidates/c037-snd-native-providers.json` `moves[]`.

| Function | Size | From (retired) | To | Native identity | Profile (was) |
| --- | ---: | --- | --- | --- | --- |
| `func_001d4410` | 84 B | `src/nw4c/snd/snd_func_001d4410.c` | `src/nw4c/snd_ExternalSoundPlayer__detail_CanPlaySound.cpp` | `ExternalSoundPlayer::detail_CanPlaySound(int)` | `middleware` (`game`) |
| `func_00183c54` | 48 B | `src/nw4c/snd/snd_func_00183c54.c` | `src/nw4c/snd_WaveArchiveFile__FileHeader_GetFileBlockOffset.cpp` | `WaveArchiveFile::FileHeader::GetFileBlockOffset() const` | `middleware` (`game`) |
| `func_001440b8` | 52 B | `src/nw4c/snd/snd_func_001440b8.c` | `src/nw4c/snd_WaveArchiveFile__FileHeader_GetFileBlock.cpp` | `WaveArchiveFile::FileHeader::GetFileBlock() const` | `middleware` (`sdk`) |
| `func_001440ec` | 40 B | `src/nw4c/snd/snd_func_001440ec.c` | `src/nw4c/snd_WaveArchiveFile__FileHeader_GetInfoBlockOffset.cpp` | `WaveArchiveFile::FileHeader::GetInfoBlockOffset() const` | `middleware` (`game`) |
| `func_0014a2f0` | 44 B | `src/nw4c/snd/snd_func_0014a2f0.c` | `src/nw4c/snd_WaveArchiveFile__FileHeader_GetInfoBlock.cpp` | `WaveArchiveFile::FileHeader::GetInfoBlock() const` | `middleware` (`game`) |
| `func_00183bfc` | 88 B | `src/nw4c/snd/snd_func_00183bfc.c` | `src/nw4c/snd_WaveArchiveFileReader__GetWaveFile.cpp` | `WaveArchiveFileReader::GetWaveFile(u32) const` | `middleware` (`game`) |
| `func_00183bc8` | 52 B | `src/nw4c/snd/snd_func_00183bc8.c` | `src/nw4c/snd_WaveArchiveFileReader__SetWaveFile.cpp` | `WaveArchiveFileReader::SetWaveFile(u32, const void*)` | `middleware` (`game`) |
| `func_00140dd4` | 64 B | `src/checkpoint10/wave_native_table.cpp` | `src/nw4c/snd_WaveArchiveFileReader__GetWaveFileOffsetFromFileHead.cpp` | `WaveArchiveFileReader::GetWaveFileOffsetFromFileHead(u32) const` | `middleware` (`sdk`) |
| `func_00140dac` | 40 B | `src/engine/system/sys_pilot_a_mixed_helpers.c` (kept, revised) | `src/nw4c/snd_WaveArchiveFileReader__GetWaveFileSize.cpp` | `WaveArchiveFileReader::GetWaveFileSize(u32) const` | `middleware` (`game`) |
| `func_001391d8` | 60 B | `src/nw4c/snd/snd_func_001391d8.c` | `src/nw4c/snd_WaveArchiveFileReader__HasIndividualLoadTable.cpp` | `WaveArchiveFileReader::HasIndividualLoadTable() const` (+ `SIGNATURE_WARC_TABLE`) | `middleware` (`game`) |
| `func_0018d514` | 8 B | `src/wave4/func_0018d514.c` | `src/nw4c/snd_SoundArchive__GetItemFileId.cpp` | `SoundArchive::GetItemFileId(ItemId) const` | `middleware` (`game`) |
| `func_00140a08` | 8 B | `src/wave7/func_00140a08.c` | `src/nw4c/snd_SoundArchiveFileReader__GetItemFileId.cpp` | `SoundArchiveFileReader::GetItemFileId(ItemId) const` | `middleware` (`game`) |
| `func_0019d048` | 16 B | `src/sdk/os/os_get_device_memory_size.c` | `src/sdk/os/os_get_device_memory_size.cpp` | `nn::os::GetDeviceMemorySize()` | `game` (`game`) |
| `func_0019d058` | 16 B | `src/sdk/os/os_get_device_memory_address.c` | `src/sdk/os/os_get_device_memory_address.cpp` | `nn::os::GetDeviceMemoryAddress()` | `game` (`game`) |
| `func_00183030` | 4 B | `src/sdk/snd/dsp_flush_data_cache_thunk.c` | `src/sdk/snd/dsp_flush_data_cache_thunk.cpp` | `nn::snd::CTR::FlushDataCache(uptr, size_t)` | `game` (`game`) |
| `func_00182b5c` | 84 B | `src/sdk/os/os_translate_device_memory_addr.c` | `src/sdk/os/os_translate_device_memory_addr.cpp` | `func_00182b5c` (caller of the two `nn::os` functions; same body, `extern "C"`) | `game` (`game`) |
| **Total (16)** | **708 B** | | | | |

Thirteen `src/nw4c/snd_*` units adapt upstream definitions and carry the SPDX identifier, the verified
upstream path, pinned commit `15ddb5632db5a6f0d2f46e3827fc78df468684bd` and a dated 2026-12-07 modification
notice stating each retail difference and each inline helper the file defines; their bodies are the upstream
`snd_ExternalSoundPlayer.cpp` (2), `snd_WaveArchiveFile.cpp` (4), `snd_WaveArchiveFileReader.cpp` (5),
`snd_SoundArchive.cpp` (1) and `snd_SoundArchiveLoader.cpp` (1) definitions. **`func_00140a08`
(`snd_SoundArchiveFileReader__GetItemFileId.cpp`) has no upstream definition:** the pinned commit has no
`sources/libraries/snd/snd_SoundArchiveFileReader.cpp` and defines no `SoundArchiveFileReader` member; the member
is only declared in upstream `include/nw/snd/snd_SoundArchiveFileReader.h`. Its one-statement body was written for
this project from the original's behaviour (`0x00140a08` loads `m_pInfoBlockBody` at `+0x3c` and continues into
`SoundArchiveFile::InfoBlockBody::GetItemFileId`, `0x00140a10`), the forwarding shape of upstream
`SoundArchive::GetItemFileId`; its notice says exactly that (SPDX `GPL-3.0-only`, as it defines a member of the
GPL header's class). The four `src/sdk/` units are project-owned (no upstream text).

**Profiles.** Every unit was compiled under all three frozen profiles (`scratch/pk/c037/match-all.txt`, private):

- `middleware` is the only profile that matches `detail_CanPlaySound`, `GetLowestPrioritySound` and
  `LoadIndividualWave`; `GetWaveFile` matches under `middleware`/`sdk` only and the four `FileHeader` members,
  `GetWaveFileSize` and `HasIndividualLoadTable` under `game`/`middleware` only, so `middleware` is the one
  profile that fits the whole `WaveArchiveFile`/`WaveArchiveFileReader` family (also c036's
  `InitializeFileTable`, `middleware` only). `SetWaveFile`, `GetWaveFileOffsetFromFileHead` and both
  `GetItemFileId` match under all three and follow that family and the accepted native
  `SoundArchiveFile::InfoBlockBody::GetItemFileId` (`func_00140a10`, `middleware`) they call. The previously
  accepted C views were `game`/`sdk` C sources; the profile changes with the native C++ rewrite.
- `func_00182b5c` matches only under `game`; its two `nn::os` callees and `FlushDataCache` match under all three
  and keep their accepted `game` profile, the profile of that caller, of their accepted `src/sdk/os/` neighbours
  and of the DSP flush callee `func_00183034` (`src/sdk/snd/dsp_flush_data_cache.cpp`, `game`).

### Revised existing units (`3` units, `8` functions, `316 B`; all re-MATCH, same profile)

| Unit | Functions | Change |
| --- | --- | --- |
| `src/engine/system/sys_pilot_a_mixed_helpers.c` (`game`) | `func_0010e664` (12 B), `func_001149a8` (24 B), `func_001179b4` (16 B), `func_00122350` (16 B), `func_001263b8` (20 B), `func_00136930` (40 B) | `func_00140dac` and its unit-local views `E140dac`/`H140dac`/`S140dac` moved out; the six remaining bodies are unchanged |
| `src/checkpoint10/func_0016a888.cpp` (`middleware`) | `func_0016a888` (164 B) | constructs a native `WaveArchiveFileReader(loaded_file, group.isLoadIndividual)` and calls `GetWaveFile` instead of `func_00183c84`/`func_00183bfc` over the C `ArchiveReader`; drops the now unused `game/archive.h` include (still reached through `game/sound_loader.h`) |
| `src/sdk/fs/fs_func_001c540c.c` (`game`) | `func_001c540c` (24 B) | typed as the canonical `struct PathIterator *` (`game/path_iterator.h`) instead of the retired `struct ArchiveReader *` |

`func_001c540c` evidence: its sole caller `func_002171f4` passes the same stack object (`sp + 0x48`) to
`func_001c540c`, `func_001c52e8` and the accepted `func_001c5354(struct PathIterator *, …)`; the body stores
three words and one byte (`str` `+0`/`+4`/`+8`, `strb` `+0x0c`), the `PathIterator` layout
(`begin`, `end`, `next`, `bool finished`); the caller also reads `+0x0c` as the finished byte (`ldrsb` at
`0x00217280`). The accepted `func_001c52e8` still uses its unit-local `struct PathCursor {begin, current, next}`
for the same object (inherited, untouched; widths agree, field names differ: a candidate for a later
canonicalisation).

## Held-Contract Residue Discharged (`docs/rulings/2026-10-25-held-contract-residue.json`)

- **`func_00183d3c` (`SoundArchiveLoader::LoadIndividualWave`)** is `functions[161]` of the ruled residue list
  (`docs/RESIDUE-TABLE.md` row: "User ruled documented residue"; `config/candidates/c012.json#/holds/23`). The
  recorded contract: *"The native loader targets member aliases for accepted C
  ArchiveHandle/ArchiveReader/WaveArchive providers, and its complete body mismatches under final headers."*
  Both parts are resolved by new evidence through this ordinary checkpoint (no rule relaxed):
  1. **Every callee is now native or uncredited.** In the image the function calls `0x0018d514`
     (`SoundArchive::GetItemFileId`), `GetFileAddressImpl` through vtable offset `0x10`, `0x0014077c`
     (`LoadWaveArchiveTable`, uncredited), `0x00183c84` (reader constructor, uncredited), `0x00183bfc`,
     `0x00140dac`, `SoundMemoryAllocatable::Alloc` (vtable offset `0x08`), `0x0019d058`, `0x0019d048`,
     `__aeabi_memcpy4`, `0x00140dd4`, `0x001839cc` (`ReadFile`, uncredited), `0x00183bc8` and `0x00183030`. The
     credited ones are exactly the providers this checkpoint moves to native definitions (table above); no
     native name is bound onto a C provider and no C declaration of any of them remains.
  2. **The complete body MATCHes** (`0x174/0x174`, `0` linker rewrites) under this checkpoint's headers:
     `FILE_ALIGNMENT` 32, `IsLoaded` testing the reader's availability byte, and the c036 `m_IsAvailable` byte.
  The c023 rejection of an earlier spelling (`codex-c023-a F01`, `codex-c023-b F01/F03`: local `extern "C"`
  blocks for `func_00140dac`/`func_00183030`) does not apply: the unit has no local declarations; every callee
  comes from the upstream headers.
- **`func_001d4464`** is not on the ruled list (`docs/RESIDUE-TABLE.md` lists it as a canonical-header near-miss).
  c036 dropped it because the accepted C caller `func_001d4410` declared it as
  `struct SoundInstance *func_001d4464(const struct SoundSelectionList *)`; that caller is now the native
  `detail_CanPlaySound`, and the C declaration and `SoundSelectionList` are removed.

## C Views Removed, and Inherited Ones Left Unchanged

**Removed** (no source or header references them any more): `struct ArchiveReader`, `struct ArchiveInfoTable`,
`struct ArchiveSizedFileReference` and `extern const unsigned data_00220b58` (`game/archive.h`);
`struct SoundSelectionList` (`game/sound_runtime.h`); the unit-local `E140dac`/`H140dac`/`S140dac`; the C
prototypes of `func_00140dd4`, `func_00183bfc` (declared twice), `func_00183bc8`, `func_00183c54`,
`func_00183c84`, `func_001391d8`, `func_001440b8`, `func_001440ec`, `func_0014a2f0`, `func_00140a08`,
`func_00140a10` (the accepted native `SoundArchiveFile::InfoBlockBody::GetItemFileId`, whose only C caller was
`func_00140a08`), `func_0019d048`, `func_0019d058` and `func_001d4464`; the names `CTR_OS_GetDeviceMemorySize`
and `CTR_OS_GetDeviceMemoryAddress`. After this checkpoint `WaveArchiveFile::FileHeader` and
`WaveArchiveFileReader` have no C view anywhere in `src/` or `include/`: every credited member is native and
`SequencePlayer`'s four embedded readers are opaque bytes (below). **`ExternalSoundPlayer` still has an inherited
C view** in two accepted providers this checkpoint does not touch (`func_001d2cf0`, `func_001d2d14`; table below);
its other credited members (`detail_CanPlaySound`, `GetLowestPrioritySound`) are native. No new, moved or revised
unit introduces a C-view use; `func_0016a888` keeps its inherited `SoundLoaderState *` parameter and its two
inherited non-native bindings (below) unchanged.

**Inherited, unchanged debt (not touched by this checkpoint).** `SoundArchive`, `SoundArchiveFileReader`,
`SoundArchiveFile::InfoBlockBody` and `SoundArchiveLoader` keep C views used by accepted providers that this
checkpoint does not adopt (natively adopting them needs the `SoundArchive` parameters-hook vtable, which the C
view `SoundArchiveAddonVTable` leaves partly unnamed, and explodes across these families). Only the two
`GetItemFileId` members are adopted here, because `LoadIndividualWave` calls `SoundArchive::GetItemFileId`
(whose native name was already bound by the accepted native `LoadWaveArchiveImpl` unit
`src/nw4c/snd_SoundArchiveLoader__b94b2919de9e.cpp`). Views and their accepted users (composed ledger):

| C view (header) | Native object | Accepted users (source: functions) |
| --- | --- | --- |
| `ArchiveHandle` (`game/archive.h`) | `SoundArchive` | `src/nw4c/snd/snd_func_00140ec4.c`: `func_00140ec4`; `src/nw4c/snd/snd_func_001f2b90.c`: `func_001f2b90`; `src/wave8/func_001d4174.c`: `func_001d4174` |
| `ArchiveAccess` (`game/archive.h`, C++) | `SoundArchive` | `src/retries/func_00183eb0.cpp`: `func_00183eb0` |
| `struct SoundArchive` (`game/archive.h`) | `SoundArchive` | `src/nw4c/snd/snd_func_00131948.c`: `func_00131948`; `snd_func_00143f04.c`: `func_00143f04`; `snd_func_0014a35c.c`: `func_0014a35c`; `snd_sound_archive_read_stream_ext_info.c`: `func_001f17a8`; `snd_sound_archive_read_stream_info.c`: `func_001f1750`; `snd_sound_archive_open_stream.cpp`: `func_00143df4`, `func_00181eac` (all `src/nw4c/snd/`) |
| `SoundArchivePlayerView` (`game/archive.h`) | `SoundArchive` | `src/wave6/func_0016a938.cpp`: `func_0016a938`; `src/engine/audio/audio_manager_loader_thread.c`: `func_0010a704`; `src/nw4c/snd/snd_SoundArchivePlayer_SequenceNoteOnCallback_NoteOn.c`: `func_001d1c10`; `src/nw4c/snd/snd_func_00131920.c`: `func_00131920`; `src/nw4c/snd/snd_func_0018d850.c`: `func_0018d850` |
| `SoundArchiveAdapter`, `SoundArchiveAccessors` (`game/sound_archive.h`, C++) | `SoundArchive` | `src/retries/func_00131824.cpp`: `func_00131824`; `src/retries/func_00185aec.cpp`: `func_00185aec`; `src/checkpoint10/collect-r2/func_001d860c.cpp`: `func_001d860c` |
| `SoundArchiveReader` (`game/archive.h`) | `SoundArchiveFileReader` | `src/wave9/func_00131928.c`: `func_00131928`; `src/sdk2/func_00140e14.c`: `func_00140e14`; `src/wave12/func_001f2e3c.c`: `func_001f2e3c`; `src/retries/func_001392b0.cpp`: `func_001392b0`; `src/retries/func_00139358.cpp`: `func_00139358`; `src/checkpoint12/intake-r32/archive_player_counts/func_0014a380.cpp`: `func_0014a380`, `func_0014a394`, `func_0014a3c4`; `src/nw4c/snd/`: `func_00131950`, `func_00139214`, `func_0013923c`, `func_0013931c`, `func_0014a364`, `func_001f2ac8` (`snd_func_<address>.c`) |
| `ArchiveIndex` (`game/archive.h`) | `SoundArchiveFileReader` | `src/nw4c/snd/snd_func_00140e88.c`: `func_00140e88`; `src/nw4c/snd/snd_func_001f2b98.c`: `func_001f2b98` |
| `SoundArchiveInfo` (`game/archive.h`) | `SoundArchiveFile::InfoBlockBody` | `src/checkpoint11/archive_stream_property-r6.cpp`: `func_00139174`; `func_0014a380.cpp` (above): `func_0014a380`, `func_0014a394`, `func_0014a3c4`; `src/nw4c/snd/`: `func_001409cc`, `func_00144114`, `func_0014417c`, `func_0014c25c`, `func_0014c298`, `func_0014c2a4`, `func_0014c2b0`, `func_00182760`, `func_0018341c`, `func_001f2030`, `func_001f206c` (`snd_func_<address>.c`) |
| `ArchiveResourceTable` (`game/archive.h`) | `SoundArchiveFile::InfoBlockBody` | `src/nw4c/snd/snd_func_00144140.c`: `func_00144140`; `src/nw4c/snd/snd_func_001f22ac.c`: `func_001f22ac` |
| `SoundArchiveRequestState` (`game/archive_runtime.h`) | `SoundArchiveLoader` | `src/wave8/func_001d4174.c`: `func_001d4174` |
| `struct PoolList` as the player, `SoundInstance::selection_link`/`selection_state` (`game/sound_runtime.h`) | `ExternalSoundPlayer` (and its `BasicSound` link/back pointer) | `src/wave7/func_001d2cf0.c`: `func_001d2cf0` = `ExternalSoundPlayer::RemoveSound(BasicSound*)` (`[INFERENCE]` identity: `BasicSound::Finalize` `0x0016a454`-`0x0016a460` calls it with `m_pExtSoundPlayer` (`+0x18`) and `this`; it erases the `+0x110` node and continues into `0x001d2d14`); `src/nw4c/snd/snd_func_001d2d14.c`: `func_001d2d14` = `BasicSound::DetachExternalSoundPlayer` (`[INFERENCE]`; stores `0` at `+0x18`). No native name is bound to either, and neither native `ExternalSoundPlayer` unit calls them. |
| `SoundLoaderState` (`game/sound_loader.h`, C++) | `SoundArchiveLoader` | `src/wave16/func_001d0324.cpp`: `func_001d0324`; `src/wave16/func_001d4324.cpp`: `func_001d4324`; `src/checkpoint10/func_0016a888.cpp`: `func_0016a888` (revised here, parameter type unchanged) |

**Inherited non-native bindings in the revised `func_0016a888` (unchanged lines; qualification).** Besides the
native reader members and the native `WaveSoundFileReader::ReadNoteInfo` (`src/nw4c/snd_WaveSoundFileReader.cpp`),
the function calls two native members whose names resolve to accepted non-native providers at the same addresses:
the `WaveSoundFileReader(const void*)` constructor (`_ZN2nw3snd8internal19WaveSoundFileReaderC1EPKv`,
`0x00185820`), provided by the C `src/wave18/func_00185820.c`
(`struct WaveSoundReader *func_00185820(struct WaveSoundReader *, const struct ArchiveFile *)`), and
`SoundArchive::ReadWaveArchiveInfo` (`0x00183eb0`), provided by `src/retries/func_00183eb0.cpp` as
`ArchiveAccess::read_resource_info(unsigned, ArchiveResourceInfo*)` (the address carries both names). This is the
non-adopting-provider pattern, inherited from the accepted `func_0016a888` (credited since `c010-r6`); the accepted native
`src/nw4c/snd_SoundArchiveLoader__d01f03425073.cpp` shares the `WaveSoundFileReader` binding. c037 removed only
the `ArchiveReader` calls from that function. The `game/sound_loader.h` comment on `func_0016a888`, which said
neither interface was aliased to a historical view, now names both bindings.

`struct ArchiveFile` stays as the C header view of the stream-file providers (`snd_StreamSoundFile_FileHeader.c`
and their callers); no wave-archive member uses it any more. The `SequencePlayer` (`game/sequence.h`, `5`
accepted users) and `SoundInstance` (`game/sound_runtime.h`, `11` accepted users) C views of
`driver::SequenceSoundPlayer` and `BasicSound` are inherited and unchanged apart from the `SequencePlayer` member
below; no unit of this checkpoint uses them. `SoundInstance`'s named offsets agree with the re-laid native
`BasicSound` below (`priority_offset` `+0x50` = `m_AmbientParam.priority`, `priority` `+0x9d` = `m_Priority`,
`volume` `+0xc8` = `m_InitVolume`, links `+0xf8`/`+0x100`/`+0x108`/`+0x110`).

## Headers (`9` modified, `0` new, `0` removed)

Re-verification: **`2,188`** units of the composed ledger (`2,219` functions) include a modified header (closure over
`#include`): `2,173` accepted units outside the review scope plus `15` of this checkpoint's units. **`2,110`**
units (`2,170` functions) re-MATCH standalone with `tools/match.py` under their ledger profiles; the other
`78` are R1 caller/helper sources whose standalone link refuses the candidate-only helper names
(`unresolved symbol` / `candidate-only callee has no inlined call`, as at baseline) and are verified by the full
candidate build. No unit reports `MISMATCH` or `EXTENT`.

- **`include/nw/snd/snd_BasicSound.h`** (dated GPL-3.0 §5(a) notice): members brought to the retail 0x118-byte
  `BasicSound`. No accepted unit includes this header (directly or transitively); its only users are the two
  `ExternalSoundPlayer` units. Every original access of each re-laid member (offsets from `this`; Initialize
  `0x0016a560`, Finalize `0x0016a3e0`, `SoundPlayer::detail_RemoveSound` `0x001d2c44`, the priority walks
  `0x001d30a0`/`0x001d4464`, `detail_CanPlaySound` `0x001d4410`):

  | Member | Offset | Type | Original accesses |
  | --- | --- | --- | --- |
  | `m_AmbientParam.priority` | `+0x50` | `int` (unchanged) | `ldr [r0,#0x50]` `0x001d4440`; `ldr [node,#-0xc0]` `0x001d4488`; `ldr [r0,#0x50]` `0x001d30b0`; `str` `0x0016a670` |
  | `m_ActorParam.span` (new 4th `SoundActorParam` word, `[INFERENCE]` name) | `+0x64` | `f32` | `vstr s1, [r4,#0x64]` `0x0016a688` (with `pan` `+0x60` at `0x0016a684`) |
  | `m_MuteFadeVolume` (`[INFERENCE]` name) | `+0x88` | `MoveValue<f32,int>` (16 B) | `vstr` `+0x88`/`+0x8c`, `str` `+0x90`/`+0x94` `0x0016a608`-`0x0016a614` (same pattern as the fade values at `+0x68`/`+0x78`) |
  | `m_StartFlag`..`m_PlayerAvailableFlag` | `+0x98`..`+0x9c` | `bool` ×5 | `strb` `0x0016a5c8`-`0x0016a5d8`; `ldrb [r4,#0x99]` `0x0016a48c`; `ldrb [r4,#0x9b]` `0x0016a4d4`; `add r2, r4, #0x9c` (PLAYER_INIT flag pointer) `0x0016a6c8` |
  | `m_Priority` | `+0x9d` | `u8` | `ldrb` `0x001d443c`, `0x001d4484` (node − `0x73`), `0x001d30ac` |
  | `m_BiquadFilterType` | `+0x9e` | `s8` | `strb r1(-1), [r4,#0x9e]` `0x0016a63c` |
  | `m_InitializeFlag` | `+0x9f` | `u8` (was `bool`: values 0/1/2) | `strb 1` `0x0016a6f4`; `ldrb` + `cmp #2` `0x0016a3e8`/`0x0016a3f4`; `strb 2` `0x0016a558` |
  | `m_PlayerState`, `m_PauseState`, `m_UnPauseFlag`, `m_MuteFlag` (`[INFERENCE]` name) | `+0xa0`..`+0xa3` | 1-byte enums (ARMCC smallest-type enums), `bool` ×2 | `strb` `0x0016a5b8`-`0x0016a5c4`; `strb 2, [r4,#0xa0]` `0x0016a4f4` |
  | `m_AutoStopCounter`, `m_UpdateCounter`, `m_PlayingCounter` (`[INFERENCE]` name) | `+0xa4`, `+0xa8`, `+0xac` | `s32`, `u32`, `u32` | `str` `0x0016a5dc`-`0x0016a5e4` |
  | `m_Id` | `+0xb0` | `u32` | `str -1` `0x0016a5a0`, `0x0016a400` |
  | `m_InstanceId` (`[INFERENCE]` name) | `+0xb4` | `u32` | `str` of the global serial `data_00242f9c` `0x0016a57c` (then incremented) |
  | `m_ExtMoveVolume` .. `m_ExtSurroundPan` | `+0xb8`..`+0xe8` | unchanged upstream types | `vstr`/`str` `0x0016a61c`-`0x0016a650` (`AUX_BUS_NUM` = 2: `+0xe0`, `+0xe4`) |
  | `m_pUserParam`, `m_UserParamSize` (`[INFERENCE]` names) | `+0xec`, `+0xf0` | `void*`, `size_t` | `ldr` `0x0016a68c`/`0x0016a694`, then `__aeabi_memclr4(ptr, size)` |
  | `m_FinalizeCallback` (`[INFERENCE]` name) | `+0xf4` | `void (*)()` | `ldr`, `blx r0` (no argument set), `str 0` `0x0016a540`-`0x0016a550` |
  | `m_PriorityLink`, `m_SoundPlayerPlayLink`, `m_SoundPlayerPriorityLink`, `m_ExtSoundPlayerPlayLink` | `+0xf8`, `+0x100`, `+0x108`, `+0x110` | `ut::LinkListNode` | `add r1, r4, #0xf8` `0x001d30d8`; `add r1, r1, #0x108` `0x001d2c54`, `#0x100` `0x001d2c60`; `sub r0, r1, #0x110` `0x001d4498` |

  The virtual-table order is unchanged (Initialize calls slot `+0x20`, `GetBasicSoundPlayerHandle`, at
  `0x0016a6a0`; Finalize slots `+0x18`/`+0x1c`, `IsAttachedTempSpecialHandle`/`DetachTempSpecialHandle`).
- **`include/nw/snd/snd_SoundArchiveLoader.h`** (dated notice): `FILE_ALIGNMENT` 64 → 32, so
  `IndividualWaveInfo` is 0x20 bytes. Evidence: `LoadIndividualWave` allocates the wave size + `0x20`
  (`add r8, r0, #0x20` `0x00183ddc`), copies `0x20` bytes (`mov r2, #0x20` `0x00183e38`; `bl 0x001a000c` `0x00183e40`, the runtime copy routine
  named both `__aeabi_memcpy4` and `__aeabi_memcpy`, the name the unit's `std::memcpy` references) and
  loads the wave at buffer + `0x20` (`0x00183e44`). The three header words are word stores (`stm {sig, fileId}`
  `0x00183e34`, `str waveIndex` `0x00183e30`). `FILE_ALIGNMENT` is used nowhere else (upstream or project), and no
  credited unit besides `LoadIndividualWave` uses `IndividualWaveInfo` (upstream also reads it in the uncredited
  `SoundDataManager::InvalidateData`). The claude-a5 overlay's `LoadStreamSoundPrefetch` declaration is **not** taken.
- **`include/nw/snd/snd_WaveArchiveFileReader.h`** (second dated notice line): `IsLoaded` tests
  `IsAvailable()` before `GetWaveFile`, as inlined in `LoadIndividualWave` (`ldrb r2, [sp,#0x14]` = reader
  `+0x0c`, `cmp`/`beq` at `0x00183da8`-`0x00183db8` before `bl 0x00183bfc`), corroborated by a second retail
  inline in the uncredited `0x0016a708` (`ldrb r2, [sp,#0x1c]` = reader `+0x0c`, `beq` before `bl 0x00183bfc`,
  `0x0016a7d8`-`0x0016a7ec`; claude-c037-a F06). Width: the `+0x0c` byte (c036). `LoadIndividualWave` is the only
  credited user of `IsLoaded`.
- `include/game/archive.h`: removals listed above. Comments only otherwise: the `ArchiveFile` comments no longer
  describe CWAR clients and now say that C++ units read only its fixed fields (`signature`, `version`:
  `stream_header_reader-r9.cpp`, `func_001f2894.cpp`) and none indexes `blocks`; the `ArchiveResourceTable`
  comment no longer refers to the removed CWAR reader. The type layouts are unchanged (the inherited
  C/C++ `blocks` spellings are kept; dropping the C++ one is left to a later cleanup).
- `include/game/sound_loader.h` (comment only, new in r2): the `func_0016a888` comment names its two inherited
  non-native bindings (above) instead of saying none exists.
- `include/game/command_group.h`: `func_001c540c(struct PathIterator *)` (forward declaration
  `struct PathIterator`; was `struct ArchiveReader`).
- `include/game/functions.h`: removed `func_0019d048`/`func_0019d058` (now `nn::os` names in `include/nn/os.h`).
- `include/game/sequence.h`: `SequencePlayer::wave_archives` (`struct ArchiveReader[4]`) becomes
  `unsigned char reserved_wave_archive_readers[4][0x10]` with a comment naming the four native
  `WaveArchiveFileReader` objects; same size (`0x40`) and offset, so `banks` and later members do not move. No
  source accesses the member.
- `include/game/sound_runtime.h`: removed `struct SoundSelectionList` and the `func_001d4464` prototype.
- None of these headers defines a partially opaque `*VTable`.

## `config/names.json`

`+19` entries, `-2` (`CTR_OS_GetDeviceMemorySize` 0x0019d048, `CTR_OS_GetDeviceMemoryAddress` 0x0019d058,
replaced by `_ZN2nn2os19GetDeviceMemorySizeEv` and `_ZN2nn2os22GetDeviceMemoryAddressEv`), `0` renames. All
evidence is `[INFERENCE]` and cites the original call site, cell or literal (re-read from the image):

- Members credited here: `detail_CanPlaySound` `0x001d4410`, `GetLowestPrioritySound` `0x001d4464` (sole caller
  `bl` at `0x001d4430`), `FileHeader::GetFileBlockOffset` `0x00183c54` / `GetFileBlock` `0x001440b8` /
  `GetInfoBlockOffset` `0x001440ec` / `GetInfoBlock` `0x0014a2f0` (block types `0x6801`/`0x6800` = upstream
  `GetReferenceBy(26625/26624)` of `snd_WaveArchiveFile.cpp`; `0x68xx` types occur in no other upstream file;
  `LoadWaveArchiveTable` calls `GetFileBlockOffset` then `GetInfoBlockOffset` at `0x00140828`/`0x00140834`, the
  upstream order; the reader constructor stores `GetInfoBlock() + 8` as `m_pInfoBlockBody` at `0x00183ce0`),
  `WaveArchiveFileReader::GetWaveFile` `0x00183bfc`, `SetWaveFile` `0x00183bc8`, `GetWaveFileSize` `0x00140dac`,
  `GetWaveFileOffsetFromFileHead` `0x00140dd4`, `HasIndividualLoadTable` `0x001391d8` (each with its
  `LoadIndividualWave` call site and argument), `SoundArchiveFileReader::GetItemFileId` `0x00140a08` (sole caller
  `SoundArchive::GetItemFileId`), `nn::os::GetDeviceMemorySize/Address`, `nn::snd::CTR::FlushDataCache`
  `0x00183030` (`bl` at `0x00183e9c`, r0 = buffer + 0x20, r1 = wave size).
- Uncredited callees (names only; no C provider exists): `WaveArchiveFileReader(const void*, bool)` `0x00183c84`,
  `SoundArchiveLoader::ReadFile` `0x001839cc`, `SoundArchiveLoader::LoadWaveArchiveTable` `0x0014077c`.
- Caller lists in the evidence are not exhaustive except where an entry says "sole caller" (`0x001d4464`,
  `0x001440b8`, `0x001440ec`, `0x00140a08`); e.g. `GetFileBlockOffset` is also called from `0x001391d8`,
  `0x00140dd4`, `0x00152834` and `0x00185934`, and `FlushDataCache` from `0x0018d728` and `0x001d6b3c`.
- Data: `WaveArchiveFileReader::SIGNATURE_WARC_TABLE` `0x00220b58` = `0x54415743` ('CWAT'), loaded through its
  address by `LoadWaveArchiveTable` (pool word `0x00140900`, `ldr` at `0x001408bc`) and stored at
  buffer + file-block offset, the upstream `memcpy` of `&SIGNATURE_WARC_TABLE`. The definition is in
  `snd_WaveArchiveFileReader__HasIndividualLoadTable.cpp`, as upstream defines it in that file. It is **not
  credited data**: the credited `HasIndividualLoadTable` body compares with its own pool literal
  (`0x00139210` = `0x54415743`); only the uncredited pool words `0x00140900` and `0x00185a68` address
  `0x00220b58`.
- `_ZNK2nw3snd12SoundArchive13GetItemFileIdEj` (`0x0018d514`) and
  `_ZN2nw3snd8internal18SoundArchiveLoader18LoadIndividualWaveEjjPNS0_22SoundMemoryAllocatableEj` (`0x00183d3c`)
  already existed and are unchanged.

## Reopened Removed-Helper (R1) Callers

Every header change reopens every credited R1 caller (`accept.linker_review_summary` over-binds revised
headers). The composed ledger has **`56`** R1 callers (`23,060 B`), exactly the c036 set:
`accept.linker_review_summary` over the candidate build returns these `56` and no other, and every rewrite row
of every function in `pk-c037-snd-native-providers-r2-try1` equals the accepted c036 receipt
`accept/c036-wave2-authors/receipts/c036-wave2-authors-a.json`. All `98` caller and helper sources are
byte-identical to main `5b552eb3d` (unchanged since Seq 30 `3c9176b93`). This checkpoint adds no R1 caller or
helper.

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
| `func_001690a8` | 592 B | `game` | `src/game/question/question_handwriting_refresh_item.c` | `tier4_item_hint_detail_text`, `tier4_item_hint_id`, `tier4_item_name_count` (7 `inline_insn`) | `src/game/common/question_hint_accessor.c`, `src/game/common/question_item_accessors.c` | added by c036 (new helper unit) |
| `func_0016e270` | 144 B | `game` | `src/wave12/func_0016e270.cpp` | `register_prompt_manager_cleanup` (1 `inline_nop`) | `src/models/object_registration/prompt_manager.c` | plus 1 non-R1 `inline_nop` (bound callee) |
| `func_00171208` | 96 B | `game` | `src/game/menu/my_kanken_fade_out_start.cpp` | `set_scene_index` (1 `inline_insn`) | `src/models/func_00171208/scene_index_setter.c` | added by c035 |
| `func_00171994` | 96 B | `game` | `src/game/training/training_fade_out_start.cpp` | `set_scene_index` (1 `inline_insn`) | `src/models/func_00171208/scene_index_setter.c` | added by c035 |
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
| `func_001a40bc` | 764 B | `game` | `src/game/scenes/scene_09_init.cpp` | `initialize_category_panel`, `initialize_handle_panel`, `initialize_selector` (3 `inline_nop`) | `src/models/func_001ed874/category_initializers.c`, `src/models/func_001ed874/handle_panel_initializer.c`, `src/models/func_001ed874/selector_initializer.c` | added by c036 |
| `func_001a8048` | 412 B | `game` | `src/models/transition_setters/func_001a8048_value_setter.c` | `transition_active` (1 `inline_insn`) | `src/models/transition_setters/transition_active.c` |  |
| `func_001a8224` | 700 B | `game` | `src/game/scenes/scene_08_init.cpp` | `initialize_category_panel`, `initialize_handle_panel`, `initialize_selector` (3 `inline_nop`) | `src/models/func_001ed874/category_initializers.c`, `src/models/func_001ed874/handle_panel_initializer.c`, `src/models/func_001ed874/selector_initializer.c` |  |
| `func_001ab680` | 2,212 B | `game` | `src/game/scenes/scene_10_flow.cpp` | `tier4_pageset_set_content` (2 `inline_insn`) | `src/game/common/item_pageset_set_content.c` |  |
| `func_001ac040` | 448 B | `game` | `src/game/scenes/scene_10_init.cpp` | `initialize_category_panel`, `initialize_handle_panel`, `initialize_selector` (3 `inline_nop`) | `src/models/func_001ed874/category_initializers.c`, `src/models/func_001ed874/handle_panel_initializer.c`, `src/models/func_001ed874/selector_initializer.c` |  |
| `func_001b0978` | 956 B | `game` | `src/game/scenes/scene_04_init.cpp` | `initialize_category_panel`, `initialize_handle_panel` (2 `inline_nop`) | `src/models/func_001ed874/category_initializers.c`, `src/models/func_001ed874/handle_panel_initializer.c` |  |
| `func_001b48c8` | 88 B | `game` | `src/checkpoint10/func_001b48c8.c` | `register_sound_resource_cache_cleanup` (1 `inline_nop`) | `src/models/object_registration/sound_resource_cache.c` | plus 1 non-R1 `inline_nop` (bound callee) |
| `func_001b8424` | 1,252 B | `game` | `src/game/dictionary/kanji_dict_detail_step.c` | `tier4_menu_row_selected` (2 `inline_insn`) | `src/game/common/menu_row_accessors.c` | added by c035; direct `__forceinline` |
| `func_001b8908` | 664 B | `game` | `src/models/func_001b8908/func_001b8908_removed.cpp` | `L034_get_selected`, `L034_set_input_enabled` (4 `inline_insn`) | `src/models/func_001b8908/panel_accessors.c` | direct `__forceinline` |
| `func_001b9f18` | 700 B | `game` | `src/models/func_001b9f18/func_001b9f18.cpp` | `scene_drawing_state` (1 `inline_insn`) | `src/models/func_001b9f18/drawing_state.c` |  |
| `func_001ba338` | 640 B | `game` | `src/game/scenes/scene_02_init.cpp` | `initialize_user_geometry` (1 `inline_nop`) | `src/engine/scene/helpers/init_user_geometry.c` |  |
| `func_001bbfc4` | 604 B | `game` | `src/game/scenes/scene_16_detail_update.cpp` | `tier4_menu_row_selected` (2 `inline_insn`) | `src/game/common/menu_row_accessors.c` |  |
| `func_001bd68c` | 696 B | `game` | `src/models/func_001bd68c/func_001bd68c.cpp` | `r41262_drawing_state` (1 `inline_insn`) | `src/models/func_001bd68c/drawing_state.c` | revised in c035 (`query[0]`), unchanged here |
| `func_001bdc7c` | 252 B | `game` | `src/game/scenes/scene_17_init.cpp` | `initialize_handle_panel`, `initialize_selector` (2 `inline_nop`) | `src/models/func_001ed874/handle_panel_initializer.c`, `src/models/func_001ed874/selector_initializer.c` | direct `__forceinline` |
| `func_001c09e8` | 840 B | `game` | `src/game/user/user_setup_name_input_update.c` | `scene_drawing_state` (1 `inline_insn`) | `src/models/func_001b9f18/drawing_state.c` | direct `__forceinline` |
| `func_001c21c8` | 184 B | `game` | `src/game/menu/menu_calendar_view_get_instance.cpp` | `register_display_collection_cleanup` (1 `inline_nop`) | `src/models/object_registration/display_collection.c` | added by c035-r2 (new helper unit); plus 1 non-R1 `inline_nop` (`func_00215ec4`, guard release) |
| `func_001ddde4` | 464 B | `game` | `src/models/func_001ddde4/func_001ddde4.c` | `r41279_item_category`, `r41279_item_identifier` (3 `inline_insn`) | `src/models/func_001ddde4/item_accessors.c`, `src/models/func_001ddde4/item_identifier.c` |  |
| `func_001dfcb0` | 472 B | `game` | `src/game/training/training_item_category_step.c` | `r41279_item_category` (1 `inline_insn`) | `src/models/func_001ddde4/item_accessors.c` |  |
| `func_001e0afc` | 1,740 B | `game` | `src/models/func_001e0afc/training_initialize_grouped_reset.cpp` | `TU924_page_count`, `TU924_reset_optional`, `TU924_reset_prompts` (1 `inline_insn`, 2 `inline_nop`) | `src/models/func_001e0afc/removed_initializers.c` | also the other `first_flag` user |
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
- **No new, moved or revised unit** defines, installs or calls through an explicit table. `LoadIndividualWave`
  calls the genuine C++ virtuals `SoundArchiveLoader::GetFileAddressImpl` (pure virtual in the upstream class,
  vtable offset `0x10`) and `SoundMemoryAllocatable::Alloc` (offset `0x08`) of the upstream class
  declarations; no table is written, typed or emitted by any unit of this checkpoint.

## Documented ARMCC Compiler Extensions (`docs/rulings/2026-10-17-armcc-extensions.md`)

Checked by grepping every new, moved, revised and reopened source and its `#include` closure for the extension
keywords and for calls of `__forceinline`/`__inline`/`NW_FORCE_INLINE` functions (the closures of the snd units
reach `NW_FORCE_INLINE` only as its definition in `include/nw/types.h`; its users are `nw/gfx` headers outside
these closures; `include/ctr/svc.h` is reached through game headers but none of its declarations is called), and
by reading the original bytes of all `26` new, moved and revised functions for `svc`/`mrc`/`mcr`/`dmb`/`dsb`
(none).

- **Reopened unchanged R1 callers** (each requires a `QUALIFIED` row): direct `__forceinline` in `func_001b8908`,
  `func_001bdc7c`, `func_001c09e8`, `func_001e52a8` and `func_001b8424`; `__schedule_barrier()` in
  `func_00214d18` (output-shaping, as recorded in c035/c035-r2/c036).
- **None in this checkpoint's own functions:** no new, moved or revised function uses `__forceinline`,
  `__inline`, `__schedule_barrier`, `__svc`, CP15 named registers, `__current_pc`, `__asm`, `__packed`, `__weak`
  or `__attribute__((used))`. The `inline` member definitions in the snd units and `static int ContainsRange` in
  `func_00182b5c`'s unit are standard C/C++.

## Linker & Literal Model Uses (`armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`)

- **Moved functions:** `func_00140a08` (`SoundArchiveFileReader::GetItemFileId`): `1` `branchnop` at offset `4`
  (the tail call to the next function `0x00140a10`, written as `mov r0, r0`); `func_00183030`
  (`nn::snd::CTR::FlushDataCache`): `1` `branchnop` at offset `0` (the tail call to the next function
  `func_00183034`). Both are the same rows the accepted C units of these two functions already had.
- **All other new, moved and revised functions:** `0` rewrites, `0` literal rebindings.
- **Whole-ledger model uses unchanged from Seq 30:** `pk-c037-snd-native-providers-r2-try1` and the accepted
  c036 receipt `accept/c036-wave2-authors/receipts/c036-wave2-authors-a.json` have identical rewrite rows for every one of the `318` functions with
  rewrites (`215` `branchnop` rows in total), `56` R1 callers, `50` removed-helper records, `21` U1 removals with
  their own-unwind companions, `1` L1 function and `1` literal rebinding. No model transition, so no
  `model_reviews` rows.

## Caller-Contract Audit (`tools/argcheck.py`)

- Whole-ledger argcheck on the composed ledger exits `2` solely for inherited outside-scope findings: `57`
  flagged functions / `99` issue records, the same function set as c036 (no function newly flagged or
  cleared). **No function in the `82`-row review scope has an issue row.**
- Notes in scope: `declared_inputs_not_observed` on the unchanged `func_00122350` (`r0`) and `func_00136930`
  (`r0`, `r1`) of the revised `sys_pilot_a_mixed_helpers.c`, identical to c036 (inherited prototypes, bodies
  unchanged). The c036 notes on the old C `func_001d4410`/`func_00140a08` declarations are gone with them.
- C++ units are not parsed by the tool and were checked by hand against the original call sites:
  - `detail_CanPlaySound(int)`: sole caller the uncredited `func_001d0614`; `r0` = player, `r1` = start priority
    (`mov r4, r1`), `bool` result (`0`/`1`), as the replaced C `int func_001d4410(…, int)`.
  - `GetLowestPrioritySound()`: sole caller `detail_CanPlaySound` (`bl` at `0x001d4430`, `r0` = this), result
    tested for null and dereferenced at `+0x9d`/`+0x50`.
  - `LoadIndividualWave(warcId, waveIndex, pAllocator, loadBlockSize)`: `r1` = warcId (passed on to
    `LoadWaveArchiveTable`), `r2` = waveIndex (`IsLoaded`, `GetWaveFileSize`, `SetWaveFile`), `r3` = allocator
    (`Alloc` virtual), `[sp]` = loadBlockSize (`ldr sl, [sp, #0x60]`, passed to `LoadWaveArchiveTable` and
    `ReadFile`); callers are the accepted native `LoadWaveArchiveImpl` and the uncredited `LoadBank`/
    `func_001d417c`.
  - Reader members: `r0` = the stack reader (`add r0, sp, #8`), `r1` = waveIndex, `SetWaveFile` `r2` = the
    loading address; results used as `size_t`/offset/pointer exactly as typed. `FileHeader` members: `r0` = the
    header (`ldr r0, [r4]` / file pointer).
  - `SoundArchive::GetItemFileId`: `r0` = `m_pSoundArchive` (`ldr r0, [r0, #4]` in the loader), `r1` = item id;
    forwards `m_pFileReader` (`+4`) to `SoundArchiveFileReader::GetItemFileId`, which forwards
    `m_pInfoBlockBody` (`+0x3c`).
  - `nn::os::GetDeviceMemoryAddress/Size()`: no inputs, `uptr`/`size_t` results (the replaced C prototypes were
    `unsigned (void)`, same ABI). `nn::snd::CTR::FlushDataCache(uptr, size_t)`: `r0`/`r1` forwarded unchanged
    to `func_00183034`; declared `void` in `include/nn/snd.h`; no caller reads `r0` afterwards (`LoadIndividualWave`
    returns `1` immediately) (`[INFERENCE]` that the SDK function returns nothing, comment in the unit).
  - `func_00182b5c` keeps `extern "C" unsigned func_00182b5c(unsigned, unsigned)` (`game/functions.h`); its
    only accepted caller, `src/sdk/gx/gx_ctr_get_physical_addr.c` (`func_00182b5c(address, 1)`), is unchanged.
- `tools/interfaces.py check --allow-unchecked-cpp` on the composed ledger (`3,078` units): `0` disagreements,
  `0` policy findings (C++ units ODR-checked only).

## Interface Notes and Qualifications for Reviewers

- **Same-TU inline helpers (qualification, as in the accepted `snd_SoundArchiveFile`/`lyt` native units that
  "select located C++ definitions and used inline helpers").** The retail compiler inlined same-file members into
  their callers; one-definition-per-file units reproduce that with `inline` out-of-class definitions of the
  upstream bodies: `FileHeader::GetReferenceBy` in the four `FileHeader` units, `GetFileBlockOffset` in the
  `GetFileBlock` unit and `GetInfoBlockOffset` in the `GetInfoBlock` unit (both also defined out of line in
  their own units, `0x00183c54`/`0x001440ec`, with the same body), and `WaveArchiveFileReader::GetWaveFileCount`
  in the `GetWaveFile` and `SetWaveFile` units (as in c036's `InitializeFileTable`; retail "`0` when unavailable"
  body; no out-of-line copy exists in the image). The `inline` spelling is output-shaping (packager probes):
  without it `GetWaveFileCount` and `GetReferenceBy` are emitted out of line and called (no such functions exist
  in the image; the match fails on the unresolved symbol), and `GetFileBlock`'s unit, although its function still
  matches, would emit a second strong `GetFileBlockOffset` beside the credited one at `0x00183c54` (likewise
  `GetInfoBlockOffset`). With `inline` no unit emits any of these helpers (the build's sole-definition check
  passes). Defining `GetFileBlockOffset`/`GetInfoBlockOffset` inline in one unit and non-inline in another is
  ill-formed, no diagnostic required, under ISO C++ [dcl.fct.spec] (likewise the header's non-inline
  `GetWaveFileCount` declaration); this follows the accepted `lyt` precedent cited by claude-c037-b F03 (`Pane::GetMaterial` inline in
  `lyt_Pane__Animate`/`FindMaterialByName`/`UnbindAnimation`, strong in `lyt_Pane__GetMaterial`;
  `Layout::UnbindAnimation`, QUALIFIED in c007).
  All four `GetReferenceBy` copies and all three `GetWaveFileCount` copies (with c036's `InitializeFileTable`) are
  token-identical; the retail `GetWaveFileCount` body is byte-required in `InitializeFileTable` and kept identical
  in the two other copies.
- **`func_00183bfc`, `func_00183bc8` (qualification, output-shaping guards):** the explicit leading
  `if (!IsAvailable())` tests of `GetWaveFile` and `SetWaveFile` repeat the test inside the inline
  `GetWaveFileCount`, but are byte-required (reviewer probes: without them `0x54/0x58` MISMATCH at `+0x8` and
  `0x38/0x34` MISMATCH at `+0x0`). They are the retail availability tests named in the dated notices.
- **Retail differences from the pinned upstream bodies** (each stated in the unit's dated notice, all evidenced
  by the matched bytes): the reader members test the `+0x0c` availability byte first and return `0`/`NULL`/`false`
  for an unavailable reader; `LoadIndividualWave` looks the archive up through `GetFileAddressImpl` (vtable
  `+0x10`) instead of `GetFileAddressFromTable` (`+0x0c`) and returns `false` for a `NULL` allocation;
  `GetLowestPrioritySound` keeps upstream's identifiers but spells the `for` loop as the equivalent `while` loop.
- **`func_001d4464` (qualification, output-shaping spelling):** the `while` loop is required: the verbatim
  upstream `for (…; …; ++it)` loop compiles to `0x54` bytes and mismatches at `+0x0c` (packager probe); the
  `while` form gives the retail `0x4c`-byte block order. Behaviour is identical.
- **`func_0016a888` (qualification):** the reader's `isIndividual` argument is `group.isLoadIndividual` (`bool`),
  passed exactly as before; the native constructor (`0x00183c84`) is uncredited and only named. Its inherited,
  unchanged calls of `WaveSoundFileReader(const void*)` (`0x00185820`, C provider `func_00185820.c`) and
  `SoundArchive::ReadWaveArchiveInfo` (`0x00183eb0`, provider `ArchiveAccess::read_resource_info`) resolve to
  non-native providers (see the C-view section).
- **`func_00183d3c` behaviour note:** for an unavailable reader (invalid CWAR) the retail function allocates
  `0x20` bytes, reads `0` bytes and returns `true` (upstream would assert); the source reproduces this retail
  behaviour and needs no `ORIGINAL BUG:` comment (no undefined behaviour).
- **`SequencePlayer::reserved_wave_archive_readers`:** opaque storage for the four native readers inside the
  inherited C view of `driver::SequenceSoundPlayer`; no source accesses it, and storing native objects there is
  not modelled by any credited code.
- **New local `extern` declarations:** none. Every callee of the snd units comes from the upstream `nw/snd`
  headers; the `src/sdk/` units use `include/nn/os.h`, `include/nn/snd.h`, `game/memory_arena.h`
  (`data_00242d68`), `game/audio_dsp.h` (`func_00183034`) and `game/sdk_init.h` (`data_00243798`).

## Preserved `ORIGINAL BUG:` Comments

- `src/nw4c/snd_SoundArchiveLoader__LoadIndividualWave.cpp` (`func_00183d3c`): the `IndividualWaveInfo`
  constructor leaves `padding` (20 bytes) uninitialized and the whole 0x20-byte record, indeterminate stack bytes
  included, is copied into the buffer (the original builds the record at `sp + 0x18` with three word stores and
  copies `0x20` bytes).
- `src/nw4c/snd_WaveArchiveFileReader__GetWaveFileSize.cpp` (`func_00140dac`) and
  `…__GetWaveFileOffsetFromFileHead.cpp` (`func_00140dd4`): `waveIndex` is not checked against
  `GetWaveFileCount()`; an out-of-range index reads past the serialized wave table.
- `src/nw4c/snd_WaveArchiveFile__FileHeader_GetFileBlockOffset.cpp`, `…_GetFileBlock.cpp`,
  `…_GetInfoBlockOffset.cpp`, `…_GetInfoBlock.cpp` (`func_00183c54`, `func_001440b8`, `func_001440ec`,
  `func_0014a2f0`): a header without the `0x6801`/`0x6800` reference dereferences `NULL` (as the replaced C units
  recorded).
- `src/checkpoint10/func_0016a888.cpp` (revised): the existing comment on the ignored `ReadNoteInfo` failure is
  kept.

No other new, moved or revised body dereferences an unchecked pointer, indexes out of range, relies on integer or
shift UB, reads uninitialized storage or loops without bound (`GetWaveFile`/`SetWaveFile` check the index
against `GetWaveFileCount()` before indexing; the six unchanged `sys_pilot_a_mixed_helpers.c` bodies are as
accepted).

## Author Decisions Resolved

- **Added by the packager:** `func_001440ec`/`func_0014a2f0` (the `WaveArchiveFile::FileHeader` info-block
  members) were still C providers over `struct ArchiveFile`; adopting them leaves no C view of the class.
- **Taken from the claude-snd overlays:** only the five game headers of `out/provider_adoption/include` and the
  three `nw/snd` edits above. Not taken: the claude-a5 `LoadStreamSoundPrefetch` declaration, the
  `ut_LinkList.h` assertion variant, and the remaining overlay headers (no unit here needs them).
- **Restored upstream identifiers** in `GetLowestPrioritySound` (`lowestPrio`, `pLowest`, `it`, `priority`) and
  corrected its notice (the upstream file does define the body; only the loop spelling differs).
- **Removed** the unused `inline GetWaveFileCount` copies from the `GetWaveFileSize`,
  `GetWaveFileOffsetFromFileHead` and `HasIndividualLoadTable` units (no codegen change; all re-MATCH).

## Targets Not Packaged

claude-snd's `provider_adoption.not_adopted` families stay held (unchanged from c036): the `SoundArchive`
parameters hook (blocks `0x0016a29c`, `0x0018d728`, `0x00192ec8`, `0x0014077c`), `Util::Reference`/`BankFile`
accessors (`0x0018d51c`, `0x001d417c`), `driver::Voice` (`0x00153960`, `0x0017e500`), `nn::snd::CTR::Voice`
(`0x0014eec8`), `ut::internal::LinkListImpl` (`0x001d5528`) and the `SoundDataManager` cells (`0x0014381c`).

## Revisions from c037

c037 (`accept/c037-snd-native-providers/`, prepared at `f1eafe81d`) received `claude-c037-a` **FAIL** (F01 major)
and `claude-c037-b` **PASS_WITH_QUALIFICATIONS** (F01 major). Its stage commit was reverted on main (`5b552eb3d`);
r2 re-applies it with the changes below. No function body, unit, move, profile, credited function or ledger row
changes; every changed file is a notice, a comment or this document, and every unit re-MATCHes.

| Finding | Severity | Resolution in r2 |
| --- | --- | --- |
| claude-c037-a F01, claude-c037-b F01 | major | `src/nw4c/snd_SoundArchiveFileReader__GetItemFileId.cpp`: the notice no longer cites the nonexistent `sources/libraries/snd/snd_SoundArchiveFileReader.cpp` or says "selected"; it cites only the upstream header declaration (`include/nw/snd/snd_SoundArchiveFileReader.h`), states that the pinned commit defines no `SoundArchiveFileReader` member and that the body was written for this project from the original's behaviour. The provenance sentence (Moved functions) now lists the thirteen upstream-derived units by file and states the exception. Candidate reason updated. |
| claude-c037-a F02 | minor | `func_001d2cf0` (`ExternalSoundPlayer::RemoveSound`, `[INFERENCE]`) and `func_001d2d14` (`BasicSound::DetachExternalSoundPlayer`, `[INFERENCE]`) with their `struct PoolList *` / `SoundInstance` views are added to the inherited C-view table; the claim that `ExternalSoundPlayer` has no C view is corrected. Not adopted here (no native name is bound to them and no c037 unit calls them). |
| claude-c037-a F03 | minor | `func_0016a888`'s inherited calls of `WaveSoundFileReader(const void*)` (`0x00185820`, C `func_00185820.c`) and `SoundArchive::ReadWaveArchiveInfo` (`0x00183eb0`, `ArchiveAccess::read_resource_info` in `func_00183eb0.cpp`) are disclosed in the C-view section and as a qualification; the `include/game/sound_loader.h` comment now names both bindings. |
| claude-c037-a F04, claude-c037-b F08 (comment) | note | `include/game/archive.h`: the `ArchiveResourceTable` comment no longer mentions the removed CWAR reader; the `ArchiveFile` comment says C++ units read only its fixed fields and none indexes `blocks`. Layouts unchanged. |
| claude-c037-a F05, F06, F08, F10 | note | Confirmations; F06's second `IsLoaded` inline (`0x0016a7d8`) is cited in the header evidence. No change otherwise. |
| claude-c037-a F07 | note | The byte-required explicit `IsAvailable()` guards of `GetWaveFile`/`SetWaveFile` are declared as a qualification. |
| claude-c037-a F09 | note | Header re-verification counts restated with the reviewer's closure: `2,188` units / `2,219` functions (`2,173` outside the review scope plus `15` in scope). |
| claude-c037-a F11 | note | `SIGNATURE_WARC_TABLE` is stated to be a data definition, not credited data (names section). |
| claude-c037-b F02 | note | Dated notices completed: `SetWaveFile` and `GetWaveFile` name their inline `GetWaveFileCount` (retail body); `GetFileBlock`/`GetInfoBlock` name their inline `GetReferenceBy` and `GetFileBlockOffset`/`GetInfoBlockOffset` redefinitions. The qualification now says the retail count body is byte-required in c036's `InitializeFileTable` and kept token-identical in the other copies. |
| claude-c037-b F03 | note | The inline-helper qualification states the ill-formed-NDR status under [dcl.fct.spec] and the accepted `lyt` precedent. |
| claude-c037-b F04, F09, F10 | note | Confirmations; no change. |
| claude-c037-b F05 | note | `func_001c52e8`'s unit-local `PathCursor` noted as a candidate for later canonicalisation; the caller's `ldrsb` of the finished byte is cited. |
| claude-c037-b F06 | note | Names section states that caller lists are exhaustive only where they say "sole caller", with the missing callers of `GetFileBlockOffset` and `FlushDataCache`. |
| claude-c037-b F07 | note | The retail unavailable-reader behaviour of `LoadIndividualWave` is recorded (no `ORIGINAL BUG:` needed). |
| claude-c037-b F08 (`memcpy`) | note | The `LoadIndividualWave` evidence now cites `bl 0x001a000c` as the routine named both `__aeabi_memcpy4` and `__aeabi_memcpy` (the name `std::memcpy` references). |

## Post-review corrections

Minor documentation findings from the accepted reviews (`claude-c037r2-a`, `claude-c037r2-b`). Sources are
unchanged here; the one source comment is corrected in the next checkpoint that revises the unit.

- **`SoundArchiveFileReader` members (claude-c037r2-a F01):** the statement above and in the notice of
  `src/nw4c/snd_SoundArchiveFileReader__GetItemFileId.cpp` that the pinned commit "defines no
  `SoundArchiveFileReader` member" is wrong. The upstream header defines the destructor and six getters
  inline in the class. What holds is that the pinned commit has no out-of-class definition of any
  member, and none of `GetItemFileId` anywhere. The source notice is reworded in `c038-wave3-authors`.
- **Inherited C-view table (claude-c037r2-a F02):** the `struct SoundArchive` row also covers ten accepted
  C++ users that spell the type without `struct` (among them `func_001d4124`, `func_00185b44`,
  `func_001858dc`), and `func_001d4124` also belongs in the `SoundLoaderState` row through
  `CachedSoundLoaderState`.
- **Inherited qualification (claude-c037r2-b F11):** the reopened R1 row `func_001a40bc` keeps its
  output-shaping `static inline init_phases` helper (written in place it gives MISMATCH 0x304/0x2fc).
- **Candidate file (claude-c037r2-b):** the Moved functions section names
  `config/candidates/c037-snd-native-providers.json`; the r2 file's `moves[]` are identical.
