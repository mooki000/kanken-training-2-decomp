# Known Issues — `c042-snd-native-family-r3`

## Scope & Summary

`c042-snd-native-family-r3` remediates `c042-snd-native-family-r2` (review `claude-c042r2-b` FAIL on F01; answers in
**Revisions from c042-r2** at the end), which remediated `c042-snd-native-family` (reviews `claude-c042-a` FAIL and
`claude-c042-b` FAIL, both on F01; answers in **Revisions from c042**). It adopts native `nw::snd` providers for the
sound-archive, wave-sound and bank family (claude-snd's provider-adoption round 2, lanes 1a + 1b), so that the
native `SoundArchiveLoader`, the wave-sound and bank readers and the archive accessors can be credited without
binding any native member name onto a C provider. Work of agent claude-snd
(`scratch/workers/claude-snd/out/provider_adoption_r2/`), two functions authored by Nw4cNames, packaged by PackSnd and
C042Finish (packager changes are listed under **Packager Decisions** and the two **Revisions** sections).

**Base.** The commit sits on main `c57d0ba50`: Seq 36 (`c040-names-rehome-r4`, finalized at `d94a6b4d5`, STATUS
entry `3791a8b18`, over Seq 35 `c041-drift-wave`) plus the records of the failed `c042-snd-native-family-r2` (stage
`23e5bc821`, prepare recorded at `8eb2d77a9`, reviews at `18aa0e006`, reverted at `c57d0ba50`). This commit
re-applies that stage with the fixes (as r2 re-applied the c042 stage `314dcdc22`, reverted at `c360f9cb3`). The
gates and the candidate build compose `config/matches.json` (Seq 36) **plus**
`config/candidates/c042-snd-native-family-r3.json`, the ledger
`prepare` composes. Seq 36 is Seq 35's `3,191` functions with `120` units at descriptive paths (`125` moves) and
names `+321` / `-6` (`7` evidence-only edits); none of it touches a function, source, path, name key or name address
of this checkpoint. Models: **`armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`** (no model
transition).

It lands **`12`** brand-new Phase 2 functions, **`+3,436 B`** (sizes from `config/catalogue.json`). Projected
candidate totals, not LIVE progress: Seq 36 is `3,191 / 4,545` functions (`70.21%`) and `435,172 / 1,120,082 B`
(`38.85%`); with c042-r3 **`3,203 / 4,545` (`70.47%`)** and **`438,608 / 1,120,082 B` (`39.16%`)**. The packager's
candidate build `pk-c042-snd-native-family-r3` on that composed ledger reports exactly these totals (`PASS`,
`code.bin` and ExeFS `.code` identical).

**Review footprint: `196` functions** = `12` new + `117` moved (native rewrites at new paths, `7,312 B`) + `4`
functions of `4` units revised in place (`512 B`) + `63` reopened unchanged R1 callers (`28,616 B`).

### New functions (`12`, `3,436 B`)

| Function | Size | Profile | Source | Author | Native identity |
| --- | ---: | --- | --- | --- | --- |
| `func_001252b0` | 432 B | `middleware` | `src/nw4c/snd_SoundArchiveLoader__LoadSequenceSound.cpp` | nw4c-names | `SoundArchiveLoader::LoadSoundGroup(unsigned int, SoundMemoryAllocatable*, unsigned int, unsigned int)` |
| `func_00138f38` | 108 B | `middleware` | `src/nw4c/snd_WaveSoundFile__FileHeader_GetInfoBlock.cpp` | claude-snd | `WaveSoundFile::FileHeader::GetInfoBlock() const` |
| `func_0014077c` | 392 B | `middleware` | `src/nw4c/snd_SoundArchiveLoader__LoadWaveArchiveTable.cpp` | claude-snd | `SoundArchiveLoader::LoadWaveArchiveTable(unsigned int, SoundMemoryAllocatable*, unsigned int)` |
| `func_0016a29c` | 228 B | `middleware` | `src/nw4c/snd_SoundArchiveLoader__detail_GetFileAddressByItemId.cpp` | claude-snd | `SoundArchiveLoader::detail_GetFileAddressByItemId(unsigned int) const` |
| `func_0016a708` | 296 B | `middleware` | `src/nw4c/snd_Util__IsLoadedWaveArchive.cpp` | claude-snd (retyped by PackSnd) | `Util::IsLoadedWaveArchive(LoadItemInfo*, bool*, void const*, SoundArchive const&, SoundArchiveLoader const&)` |
| `func_00185a88` | 100 B | `middleware` | `src/nw4c/snd_BankFileReader__BankFileReader.cpp` | claude-snd | `BankFileReader::BankFileReader(void const*)` |
| `func_0018d51c` | 524 B | `middleware` | `src/nw4c/snd_SoundArchiveLoader__LoadWaveArchiveImpl.cpp` | claude-snd | `SoundArchiveLoader::LoadBank(unsigned int, SoundMemoryAllocatable*, unsigned int, unsigned int)` |
| `func_0018d728` | 296 B | `middleware` | `src/nw4c/snd_SoundArchiveLoader__LoadImpl.cpp` | claude-snd | `SoundArchiveLoader::LoadImpl(unsigned int, SoundMemoryAllocatable*, unsigned int, bool)` |
| `func_001d417c` | 288 B | `middleware` | `src/nw4c/snd_SoundArchiveLoader__LoadWaveArchiveImpl.cpp` | claude-snd | `SoundArchiveLoader::detail_LoadWaveArchiveByBankFile(void const*, SoundMemoryAllocatable*)` |
| `func_001f1934` | 236 B | `middleware` | `src/nw4c/snd_WaveSoundFile__WaveSoundInfo_GetSendValue.cpp` | nw4c-names | `WaveSoundFile::WaveSoundInfo::GetSendValue(unsigned char*, unsigned char*, unsigned char) const` |
| `func_001f1b64` | 396 B | `middleware` | `src/nw4c/snd_BankFileReader__ReadVelocityRegionInfo.cpp` | claude-snd | `BankFileReader::ReadVelocityRegionInfo(VelocityRegionInfo*, int, int, int) const` |
| `func_001f2b04` | 140 B | `middleware` | `src/nw4c/snd_SoundArchiveFileReader__ReadGroupInfo.cpp` | claude-snd | `SoundArchiveFileReader::ReadGroupInfo(unsigned int, SoundArchive::GroupInfo*) const` |
| **Total (12)** | **3,436 B** | | | | |

Seven of the twelve are on the ruled held-contract residue list (next section). `func_0016a708` is the retail form
of upstream `Util::IsLoadedWaveArchive(bankFile, arc, mgr)` (`sources/libraries/snd/snd_Util.cpp:656`), with two
leading out parameters (the archive's native `LoadItemInfo` and its `isLoadIndividual` flag) and an `int` status;
`docs/RESIDUE-TABLE.md` line 909 (`never_matched_exhausted`) tags it `[INFERENCE] canonical_header,
native_owner_identity` (**Revisions from c042**, F01).

### Moved functions (`117`, `7,312 B`; every one re-MATCHes at its new path)

Each accepted C (or C-view C++) provider is replaced by a native definition at a new path and listed in the
candidate's `moves[]`. `114` sources leave the ledger: `108` retired C/C-view providers, plus six path changes of
accepted units that are rewritten or extended here (`snd_func_00143f04.c`, the NoteOn `.c`, the two
`snd_SoundArchiveLoader__<hash>.cpp` units and the two `collect-r2` initializer units; see **Packager
Decisions**). Profile column: selected (accepted).

| Function | Size | From (retired) | To | Native identity | Profile (was) |
| --- | ---: | --- | --- | --- | --- |
| `func_00125460` | 228 B | `src/nw4c/snd_SoundArchiveLoader__2d4f33d2d29a.cpp` | `src/nw4c/snd_SoundArchiveLoader__LoadSequenceSound.cpp` | `SoundArchiveLoader::LoadSequenceSound(unsigned int, SoundMemoryAllocatable*, unsigned int, unsigned int)` | `middleware` (`middleware`) |
| `func_001311c4` | 192 B | `src/nw4c/snd_SoundArchiveLoader__b94b2919de9e.cpp` | `src/nw4c/snd_SoundArchiveLoader__LoadWaveArchiveImpl.cpp` | `SoundArchiveLoader::LoadWaveArchiveImpl(unsigned int, unsigned int, SoundMemoryAllocatable*, unsigned int, unsigned int)` | `middleware` (`middleware`) |
| `func_00131824` | 88 B | `src/retries/func_00131824.cpp` | `src/nw4c/snd_SoundArchive__detail_ReadSoundGroupInfo.cpp` | `SoundArchive::detail_ReadSoundGroupInfo(unsigned int, SoundArchive::SoundGroupInfo*) const` | `middleware` (`middleware`) |
| `func_00131920` | 8 B | `src/nw4c/snd/snd_func_00131920.c` | `src/nw4c/snd_SoundArchive__GetSoundType.cpp` | `SoundArchive::GetSoundType(unsigned int) const` | `middleware` (`game`) |
| `func_00131928` | 32 B | `src/wave9/func_00131928.c` | `src/nw4c/snd_SoundArchiveFileReader__GetSoundType.cpp` | `SoundArchiveFileReader::GetSoundType(unsigned int) const` | `middleware` (`game`) |
| `func_00131948` | 8 B | `src/nw4c/snd/snd_func_00131948.c` | `src/nw4c/snd_SoundArchive__GetItemPrefetchFileId.cpp` | `SoundArchive::GetItemPrefetchFileId(unsigned int) const` | `middleware` (`middleware`) |
| `func_00131950` | 8 B | `src/nw4c/snd/snd_func_00131950.c` | `src/nw4c/snd_SoundArchiveFileReader__GetItemPrefetchFileId.cpp` | `SoundArchiveFileReader::GetItemPrefetchFileId(unsigned int) const` | `middleware` (`game`) |
| `func_00138edc` | 92 B | `src/wave18/func_00138edc.cpp` | `src/nw4c/snd_SoundArchive__detail_ReadFileInfo.cpp` | `SoundArchive::detail_ReadFileInfo(unsigned int, SoundArchive::FileInfo*) const` | `middleware` (`middleware`) |
| `func_00138fa4` | 12 B | `src/wave9/func_00138fa4.c` | `src/nw4c/snd_WaveSoundFile__InfoBlockBody_GetWaveIdTable.cpp` | `WaveSoundFile::InfoBlockBody::GetWaveIdTable() const` | `middleware` (`game`) |
| `func_00138fb0` | 52 B | `src/wave9/func_00138fb0.c` | `src/nw4c/snd_WaveSoundFile__InfoBlockBody_GetWaveSoundData.cpp` | `WaveSoundFile::InfoBlockBody::GetWaveSoundData(unsigned int) const` | `middleware` (`game`) |
| `func_00138fe4` | 60 B | `src/sdk2/func_00138fe4.c` | `src/nw4c/snd_WaveSoundFile__WaveSoundData_GetNoteInfo.cpp` | `WaveSoundFile::WaveSoundData::GetNoteInfo(unsigned int) const` | `middleware` (`middleware`) |
| `func_00139020` | 60 B | `src/wave9/func_00139020.c` | `src/nw4c/snd_WaveSoundFile__NoteInfo_GetAdshrCurve.cpp` | `WaveSoundFile::NoteInfo::GetAdshrCurve() const` | `middleware` (`game`) |
| `func_0013905c` | 40 B | `src/wave9/func_0013905c.c` | `src/nw4c/snd_WaveSoundFile__NoteInfo_GetOriginalKey.cpp` | `WaveSoundFile::NoteInfo::GetOriginalKey() const` | `middleware` (`game`) |
| `func_00139084` | 44 B | `src/wave9/func_00139084.c` | `src/nw4c/snd_WaveSoundFile__NoteInfo_GetSurroundPan.cpp` | `WaveSoundFile::NoteInfo::GetSurroundPan() const` | `middleware` (`game`) |
| `func_001390b0` | 40 B | `src/wave9/func_001390b0.c` | `src/nw4c/snd_WaveSoundFile__NoteInfo_GetPan.cpp` | `WaveSoundFile::NoteInfo::GetPan() const` | `middleware` (`game`) |
| `func_0013914c` | 40 B | `src/wave9/func_0013914c.c` | `src/nw4c/snd_WaveSoundFile__NoteInfo_GetVolume.cpp` | `WaveSoundFile::NoteInfo::GetVolume() const` | `middleware` (`game`) |
| `func_00139174` | 100 B | `src/checkpoint11/archive_stream_property-r6.cpp` | `src/nw4c/snd_SoundArchiveFile__InfoBlockBody_GetItemPrefetchFileId.cpp` | `SoundArchiveFile::InfoBlockBody::GetItemPrefetchFileId(unsigned int) const` | `middleware` (`middleware`) |
| `func_00139214` | 40 B | `src/nw4c/snd/snd_func_00139214.c` | `src/nw4c/snd_SoundArchiveFileReader__ReadBankInfo.cpp` | `SoundArchiveFileReader::ReadBankInfo(unsigned int, SoundArchive::BankInfo*) const` | `middleware` (`game`) |
| `func_0013923c` | 116 B | `src/nw4c/snd/snd_func_0013923c.c` | `src/nw4c/snd_SoundArchiveFileReader__ReadSoundInfo.cpp` | `SoundArchiveFileReader::ReadSoundInfo(unsigned int, SoundArchive::SoundInfo*) const` | `middleware` (`game`) |
| `func_001392b0` | 108 B | `src/retries/func_001392b0.cpp` | `src/nw4c/snd_SoundArchiveFileReader__ReadWaveSoundInfo.cpp` | `SoundArchiveFileReader::ReadWaveSoundInfo(unsigned int, SoundArchive::WaveSoundInfo*) const` | `middleware` (`middleware`) |
| `func_0013931c` | 60 B | `src/nw4c/snd/snd_func_0013931c.c` | `src/nw4c/snd_SoundArchiveFileReader__ReadSoundGroupInfo.cpp` | `SoundArchiveFileReader::ReadSoundGroupInfo(unsigned int, SoundArchive::SoundGroupInfo*) const` | `middleware` (`game`) |
| `func_00139358` | 112 B | `src/retries/func_00139358.cpp` | `src/nw4c/snd_SoundArchiveFileReader__ReadSequenceSoundInfo.cpp` | `SoundArchiveFileReader::ReadSequenceSoundInfo(unsigned int, SoundArchive::SequenceSoundInfo*) const` | `middleware` (`middleware`) |
| `func_001409cc` | 60 B | `src/nw4c/snd/snd_func_001409cc.c` | `src/nw4c/snd_SoundArchiveFile__InfoBlockBody_GetBankInfo.cpp` | `SoundArchiveFile::InfoBlockBody::GetBankInfo(unsigned int) const` | `middleware` (`game`) |
| `func_00140b9c` | 40 B | `src/nw4c/snd/snd_func_00140b9c.c` | `src/nw4c/snd_SoundArchiveFile__WaveSoundInfo_GetChannelPriority.cpp` | `SoundArchiveFile::WaveSoundInfo::GetChannelPriority() const` | `middleware` (`game`) |
| `func_00140bc4` | 44 B | `src/nw4c/snd/snd_func_00140bc4.c` | `src/nw4c/snd_SoundArchiveFile__WaveSoundInfo_GetIsReleasePriorityFix.cpp` | `SoundArchiveFile::WaveSoundInfo::GetIsReleasePriorityFix() const` | `middleware` (`game`) |
| `func_00140bf0` | 96 B | `src/nw4c/snd/snd_func_00140bf0.c` | `src/nw4c/snd_SoundArchiveFile__SequenceSoundInfo_GetBankIds.cpp` | `SoundArchiveFile::SequenceSoundInfo::GetBankIds(unsigned int*) const` | `middleware` (`game`) |
| `func_00140c50` | 32 B | `src/nw4c/snd/snd_func_00140c50.c` | `src/nw4c/snd_SoundArchiveFile__SequenceSoundInfo_GetStartOffset.cpp` | `SoundArchiveFile::SequenceSoundInfo::GetStartOffset() const` | `middleware` (`game`) |
| `func_00140c70` | 40 B | `src/nw4c/snd/snd_func_00140c70.c` | `src/nw4c/snd_SoundArchiveFile__SequenceSoundInfo_GetChannelPriority.cpp` | `SoundArchiveFile::SequenceSoundInfo::GetChannelPriority() const` | `middleware` (`game`) |
| `func_00140c98` | 52 B | `src/nw4c/snd/snd_sound_type1_is_enabled.c` | `src/nw4c/snd_SoundArchiveFile__SequenceSoundInfo_IsReleasePriorityFix.cpp` | `SoundArchiveFile::SequenceSoundInfo::IsReleasePriorityFix() const` | `middleware` (`middleware`) |
| `func_00140ccc` | 36 B | `src/nw4c/snd/snd_func_00140ccc.c` | `src/nw4c/snd_SoundArchiveFile__SoundInfo_GetPanMode.cpp` | `SoundArchiveFile::SoundInfo::GetPanMode() const` | `middleware` (`game`) |
| `func_00140cf0` | 44 B | `src/nw4c/snd/snd_func_00140cf0.c` | `src/nw4c/snd_SoundArchiveFile__SoundInfo_GetPanCurve.cpp` | `SoundArchiveFile::SoundInfo::GetPanCurve() const` | `middleware` (`game`) |
| `func_00140d1c` | 36 B | `src/nw4c/snd/snd_func_00140d1c.c` | `src/nw4c/snd_SoundArchiveFile__SoundInfo_IsFrontBypass.cpp` | `SoundArchiveFile::SoundInfo::IsFrontBypass() const` | `middleware` (`game`) |
| `func_00140d40` | 44 B | `src/nw4c/snd/snd_func_00140d40.c` | `src/nw4c/snd_SoundArchiveFile__SoundInfo_GetActorPlayerId.cpp` | `SoundArchiveFile::SoundInfo::GetActorPlayerId() const` | `middleware` (`game`) |
| `func_00140d6c` | 12 B | `src/nw4c/snd/snd_func_00140d6c.c` | `src/nw4c/snd_SoundArchiveFile__SoundInfo_GetWaveSoundInfo.cpp` | `SoundArchiveFile::SoundInfo::GetWaveSoundInfo() const` | `middleware` (`game`) |
| `func_00140d78` | 40 B | `src/nw4c/snd/snd_func_00140d78.c` | `src/nw4c/snd_SoundArchiveFile__SoundInfo_GetPlayerPriority.cpp` | `SoundArchiveFile::SoundInfo::GetPlayerPriority() const` | `middleware` (`game`) |
| `func_00140da0` | 12 B | `src/nw4c/snd/snd_func_00140da0.c` | `src/nw4c/snd_SoundArchiveFile__SoundInfo_GetSequenceSoundInfo.cpp` | `SoundArchiveFile::SoundInfo::GetSequenceSoundInfo() const` | `middleware` (`game`) |
| `func_00140e14` | 116 B | `src/sdk2/func_00140e14.c` | `src/nw4c/snd_SoundArchiveFileReader__ReadFileInfo.cpp` | `SoundArchiveFileReader::ReadFileInfo(unsigned int, SoundArchive::FileInfo*, int) const` | `middleware` (`sdk`) |
| `func_00140e88` | 60 B | `src/nw4c/snd/snd_func_00140e88.c` | `src/nw4c/snd_SoundArchiveFileReader__ReadWaveArchiveInfo.cpp` | `SoundArchiveFileReader::ReadWaveArchiveInfo(unsigned int, SoundArchive::WaveArchiveInfo*) const` | `middleware` (`sdk`) |
| `func_00140ec4` | 8 B | `src/nw4c/snd/snd_func_00140ec4.c` | `src/nw4c/snd_SoundArchive__detail_GetWaveArchiveIdTable.cpp` | `SoundArchive::detail_GetWaveArchiveIdTable(unsigned int) const` | `middleware` (`game`) |
| `func_00140fc0` | 12 B | `src/nw4c/snd/snd_func_00140fc0.c` | `src/nw4c/snd_BankFile__InfoBlockBody_GetWaveIdTable.cpp` | `BankFile::InfoBlockBody::GetWaveIdTable() const` | `middleware` (`game`) |
| `func_00143df4` | 272 B | `src/nw4c/snd/snd_sound_archive_open_stream.cpp` | `src/nw4c/snd_SoundArchive__OpenExtStreamImpl.cpp` | `SoundArchive::OpenExtStreamImpl(void*, int, char const*, void*, int, unsigned int) const` | `middleware` (`middleware`) |
| `func_00143f04` | 32 B | `src/nw4c/snd/snd_func_00143f04.c` | `src/nw4c/snd_SoundDataManager__GetRequiredMemSize.cpp` | `SoundDataManager::GetRequiredMemSize(SoundArchive const*) const` | `middleware` (`game`) |
| `func_00144114` | 44 B | `src/nw4c/snd/snd_func_00144114.c` | `src/nw4c/snd_SoundArchiveFile__InfoBlockBody_GetFileInfo.cpp` | `SoundArchiveFile::InfoBlockBody::GetFileInfo(unsigned int) const` | `game` (`game`) |
| `func_00144140` | 60 B | `src/nw4c/snd/snd_func_00144140.c` | `src/nw4c/snd_SoundArchiveFile__InfoBlockBody_GetWaveArchiveInfo.cpp` | `SoundArchiveFile::InfoBlockBody::GetWaveArchiveInfo(unsigned int) const` | `middleware` (`game`) |
| `func_0014417c` | 12 B | `src/nw4c/snd/snd_func_0014417c.c` | `src/nw4c/snd_SoundArchiveFile__InfoBlockBody_GetSoundGroupInfoReferenceTable.cpp` | `SoundArchiveFile::InfoBlockBody::GetSoundGroupInfoReferenceTable() const` | `middleware` (`game`) |
| `func_00144188` | 32 B | `src/nw4c/snd/snd_func_00144188.c` | `src/nw4c/snd_SoundArchiveFile__WaveArchiveInfo_GetWaveCount.cpp` | `SoundArchiveFile::WaveArchiveInfo::GetWaveCount() const` | `middleware` (`game`) |
| `func_001441a8` | 44 B | `src/nw4c/snd/snd_func_001441a8.c` | `src/nw4c/snd_SoundArchiveFile__FileInfo_GetExternalFileInfo.cpp` | `SoundArchiveFile::FileInfo::GetExternalFileInfo() const` | `middleware` (`sdk`) |
| `func_001441f8` | 40 B | `src/nw4c/snd/snd_func_001441f8.c` | `src/nw4c/snd_SoundArchiveFile__FileInfo_GetInternalFileInfo.cpp` | `SoundArchiveFile::FileInfo::GetInternalFileInfo() const` | `middleware` (`middleware`) |
| `func_0014a298` | 88 B | `src/sdk2/func_0014a298.cpp` | `src/nw4c/snd_SoundArchive__ReadPlayerInfo.cpp` | `SoundArchive::ReadPlayerInfo(unsigned int, SoundArchive::PlayerInfo*) const` | `middleware` (`middleware`) |
| `func_0014a35c` | 8 B | `src/nw4c/snd/snd_func_0014a35c.c` | `src/nw4c/snd_SoundArchive__detail_GetFileCount.cpp` | `SoundArchive::detail_GetFileCount() const` | `middleware` (`game`) |
| `func_0014a364` | 20 B | `src/nw4c/snd/snd_func_0014a364.c` | `src/nw4c/snd_SoundArchiveFileReader__GetFileCount.cpp` | `SoundArchiveFileReader::GetFileCount() const` | `middleware` (`game`) |
| `func_0014a378` | 8 B | `src/wave7/func_0014a378.cpp` | `src/nw4c/snd_SoundArchive__GetPlayerCount.cpp` | `SoundArchive::GetPlayerCount() const` | `middleware` (`game`) |
| `func_0014a380` | 20 B | `src/checkpoint12/intake-r32/archive_player_counts/func_0014a380.cpp` | `src/nw4c/snd_SoundArchiveFileReader__GetPlayerCount.cpp` | `SoundArchiveFileReader::GetPlayerCount() const` | `middleware` (`sdk`) |
| `func_0014a394` | 48 B | `src/checkpoint12/intake-r32/archive_player_counts/func_0014a380.cpp` | `src/nw4c/snd_SoundArchiveFileReader__ReadPlayerInfo.cpp` | `SoundArchiveFileReader::ReadPlayerInfo(unsigned int, SoundArchive::PlayerInfo*) const` | `middleware` (`sdk`) |
| `func_0014a3c4` | 124 B | `src/checkpoint12/intake-r32/archive_player_counts/func_0014a380.cpp` | `src/nw4c/snd_SoundArchiveFileReader__ReadSoundArchivePlayerInfo.cpp` | `SoundArchiveFileReader::ReadSoundArchivePlayerInfo(SoundArchive::SoundArchivePlayerInfo*) const` | `middleware` (`sdk`) |
| `func_0014c23c` | 32 B | `src/nw4c/snd/snd_func_0014c23c.c` | `src/nw4c/snd_SoundArchiveFile__PlayerInfo_GetPlayerHeapSize.cpp` | `SoundArchiveFile::PlayerInfo::GetPlayerHeapSize() const` | `middleware` (`game`) |
| `func_0014c25c` | 60 B | `src/nw4c/snd/snd_func_0014c25c.c` | `src/nw4c/snd_SoundArchiveFile__InfoBlockBody_GetPlayerInfo.cpp` | `SoundArchiveFile::InfoBlockBody::GetPlayerInfo(unsigned int) const` | `middleware` (`game`) |
| `func_0014c298` | 12 B | `src/nw4c/snd/snd_func_0014c298.c` | `src/nw4c/snd_SoundArchiveFile__InfoBlockBody_GetFileInfoReferenceTable.cpp` | `SoundArchiveFile::InfoBlockBody::GetFileInfoReferenceTable() const` | `middleware` (`game`) |
| `func_0014c2a4` | 12 B | `src/nw4c/snd/snd_func_0014c2a4.c` | `src/nw4c/snd_SoundArchiveFile__InfoBlockBody_GetSoundArchivePlayerInfo.cpp` | `SoundArchiveFile::InfoBlockBody::GetSoundArchivePlayerInfo() const` | `middleware` (`game`) |
| `func_0014c2b0` | 12 B | `src/nw4c/snd/snd_func_0014c2b0.c` | `src/nw4c/snd_SoundArchiveFile__InfoBlockBody_GetPlayerInfoReferenceTable.cpp` | `SoundArchiveFile::InfoBlockBody::GetPlayerInfoReferenceTable() const` | `middleware` (`game`) |
| `func_0015276c` | 84 B | `src/sdk2/func_0015276c.cpp` | `src/nw4c/snd_BankFileReader__Initialize.cpp` | `BankFileReader::Initialize(void const*)` | `middleware` (`sdk`) |
| `func_0016a938` | 72 B | `src/wave6/func_0016a938.cpp` | `src/nw4c/snd_SoundArchive__GetItemLabel.cpp` | `SoundArchive::GetItemLabel(unsigned int) const` | `middleware` (`game`) |
| `func_00181334` | 80 B | `src/sdk2/func_00181334.cpp` | `src/nw4c/snd_SoundArchive__ReadSoundArchivePlayerInfo.cpp` | `SoundArchive::ReadSoundArchivePlayerInfo(SoundArchive::SoundArchivePlayerInfo*) const` | `middleware` (`middleware`) |
| `func_00181eac` | 328 B | `src/nw4c/snd/snd_sound_archive_open_stream.cpp` | `src/nw4c/snd_SoundArchive__detail_OpenFileStream.cpp` | `SoundArchive::detail_OpenFileStream(unsigned int, void*, int, void*, int, char const*, unsigned int)` | `middleware` (`middleware`) |
| `func_00182760` | 60 B | `src/nw4c/snd/snd_func_00182760.c` | `src/nw4c/snd_SoundArchiveFile__InfoBlockBody_GetSoundGroupInfo.cpp` | `SoundArchiveFile::InfoBlockBody::GetSoundGroupInfo(unsigned int) const` | `middleware` (`game`) |
| `func_0018279c` | 124 B | `src/checkpoint12/intake-r17/068-nf220/func_001f1af4_shared.cpp` | `src/nw4c/snd_Util__BitFlag_GetValue.cpp` | `Util::BitFlag::GetValue(unsigned int*, unsigned int) const` | `middleware` (`middleware`) |
| `func_0018341c` | 60 B | `src/nw4c/snd/snd_func_0018341c.c` | `src/nw4c/snd_SoundArchiveFile__InfoBlockBody_GetSoundInfo.cpp` | `SoundArchiveFile::InfoBlockBody::GetSoundInfo(unsigned int) const` | `middleware` (`game`) |
| `func_00183eb0` | 88 B | `src/retries/func_00183eb0.cpp` | `src/nw4c/snd_SoundArchive__ReadWaveArchiveInfo.cpp` | `SoundArchive::ReadWaveArchiveInfo(unsigned int, SoundArchive::WaveArchiveInfo*) const` | `middleware` (`middleware`) |
| `func_00185820` | 100 B | `src/wave18/func_00185820.c` | `src/nw4c/snd_WaveSoundFileReader__WaveSoundFileReader.cpp` | `WaveSoundFileReader::WaveSoundFileReader(void const*)` | `middleware` (`game`) |
| `func_00185884` | 88 B | `src/wave18/func_00185884.cpp` | `src/nw4c/snd_SoundArchive__detail_ReadWaveSoundInfo.cpp` | `SoundArchive::detail_ReadWaveSoundInfo(unsigned int, SoundArchive::WaveSoundInfo*) const` | `middleware` (`middleware`) |
| `func_001858dc` | 88 B | `src/checkpoint10/func_001858dc_recovery.cpp` | `src/nw4c/snd_SoundArchive__ReadSoundInfo.cpp` | `SoundArchive::ReadSoundInfo(unsigned int, SoundArchive::SoundInfo*) const` | `middleware` (`middleware`) |
| `func_00185a6c` | 28 B | `src/nw4c/snd/snd_func_00185a6c.c` | `src/nw4c/snd_BankFileReader__GetWaveIdTable.cpp` | `BankFileReader::GetWaveIdTable() const` | `middleware` (`game`) |
| `func_00185aec` | 88 B | `src/retries/func_00185aec.cpp` | `src/nw4c/snd_SoundArchive__ReadBankInfo.cpp` | `SoundArchive::ReadBankInfo(unsigned int, SoundArchive::BankInfo*) const` | `middleware` (`middleware`) |
| `func_00185b44` | 88 B | `src/wave18/func_00185b44.cpp` | `src/nw4c/snd_SoundArchive__ReadSequenceSoundInfo.cpp` | `SoundArchive::ReadSequenceSoundInfo(unsigned int, SoundArchive::SequenceSoundInfo*) const` | `middleware` (`middleware`) |
| `func_0018d850` | 16 B | `src/nw4c/snd/snd_func_0018d850.c` | `src/nw4c/snd_SoundArchive__IsAvailable.cpp` | `SoundArchive::IsAvailable() const` | `middleware` (`game`) |
| `func_001d1c10` | 132 B | `src/nw4c/snd/snd_SoundArchivePlayer_SequenceNoteOnCallback_NoteOn.c` | `src/nw4c/snd/snd_SoundArchivePlayer_SequenceNoteOnCallback_NoteOn.cpp` | `func_001d1c10` | `middleware` (`middleware`) |
| `func_001d4124` | 80 B | `src/wave16/func_001d4124.cpp` | `src/nw4c/snd_PlayerHeapDataManager__Initialize.cpp` | `PlayerHeapDataManager::Initialize(SoundArchive const*)` | `middleware` (`middleware`) |
| `func_001d4174` | 8 B | `src/wave8/func_001d4174.c` | `src/nw4c/snd_SoundArchiveLoader__SetSoundArchive.cpp` | `SoundArchiveLoader::SetSoundArchive(SoundArchive const*)` | `middleware` (`game`) |
| `func_001f16f8` | 88 B | `src/checkpoint10/func_001f16f8_recovery.cpp` | `src/nw4c/snd_SoundArchive__detail_ReadGroupInfo.cpp` | `SoundArchive::detail_ReadGroupInfo(unsigned int, SoundArchive::GroupInfo*) const` | `middleware` (`middleware`) |
| `func_001f1750` | 88 B | `src/nw4c/snd/snd_sound_archive_read_stream_info.c` | `src/nw4c/snd_SoundArchive__detail_ReadStreamSoundInfo.cpp` | `SoundArchive::detail_ReadStreamSoundInfo(unsigned int, SoundArchive::StreamSoundInfo*) const` | `middleware` (`middleware`) |
| `func_001f17a8` | 88 B | `src/nw4c/snd/snd_sound_archive_read_stream_ext_info.c` | `src/nw4c/snd_SoundArchive__detail_ReadStreamSoundInfo2.cpp` | `SoundArchive::detail_ReadStreamSoundInfo2(unsigned int, SoundArchive::StreamSoundInfo2*) const` | `middleware` (`middleware`) |
| `func_001f1904` | 12 B | `src/nw4c/snd/snd_func_001f1904.c` | `src/nw4c/snd_WaveSoundFile__WaveSoundData_GetWaveSoundInfo.cpp` | `WaveSoundFile::WaveSoundData::GetWaveSoundInfo() const` | `middleware` (`game`) |
| `func_001f1910` | 36 B | `src/nw4c/snd/snd_func_001f1910.c` | `src/nw4c/snd_WaveSoundFile__WaveSoundInfo_GetLpfFreq.cpp` | `WaveSoundFile::WaveSoundInfo::GetLpfFreq() const` | `middleware` (`game`) |
| `func_001f1a20` | 56 B | `src/nw4c/snd/snd_WaveSoundFile_GetDefaultAdshrCurve.c` | `src/nw4c/snd_WaveSoundFile__WaveSoundInfo_GetAdshrCurve.cpp` | `WaveSoundFile::WaveSoundInfo::GetAdshrCurve() const` | `middleware` (`game`) |
| `func_001f1a58` | 40 B | `src/nw4c/snd/snd_func_001f1a58.c` | `src/nw4c/snd_WaveSoundFile__WaveSoundInfo_GetBiquadType.cpp` | `WaveSoundFile::WaveSoundInfo::GetBiquadType() const` | `middleware` (`game`) |
| `func_001f1a80` | 40 B | `src/nw4c/snd/snd_func_001f1a80.c` | `src/nw4c/snd_WaveSoundFile__WaveSoundInfo_GetBiquadValue.cpp` | `WaveSoundFile::WaveSoundInfo::GetBiquadValue() const` | `middleware` (`game`) |
| `func_001f1aa8` | 40 B | `src/nw4c/snd/snd_func_001f1aa8.c` | `src/nw4c/snd_WaveSoundFile__WaveSoundInfo_GetSurroundPan.cpp` | `WaveSoundFile::WaveSoundInfo::GetSurroundPan() const` | `middleware` (`game`) |
| `func_001f1ad0` | 36 B | `src/nw4c/snd/snd_func_001f1ad0.c` | `src/nw4c/snd_WaveSoundFile__WaveSoundInfo_GetPan.cpp` | `WaveSoundFile::WaveSoundInfo::GetPan() const` | `middleware` (`game`) |
| `func_001f2030` | 60 B | `src/nw4c/snd/snd_func_001f2030.c` | `src/nw4c/snd_SoundArchiveFile__InfoBlockBody_GetGroupInfo.cpp` | `SoundArchiveFile::InfoBlockBody::GetGroupInfo(unsigned int) const` | `middleware` (`game`) |
| `func_001f206c` | 576 B | `src/nw4c/snd/snd_func_001f206c.c` | `src/nw4c/snd_SoundArchiveFile__InfoBlockBody_GetItemStringId.cpp` | `SoundArchiveFile::InfoBlockBody::GetItemStringId(unsigned int) const` | `middleware` (`game`) |
| `func_001f22ac` | 12 B | `src/nw4c/snd/snd_func_001f22ac.c` | `src/nw4c/snd_SoundArchiveFile__InfoBlockBody_GetWaveArchiveInfoReferenceTable.cpp` | `SoundArchiveFile::InfoBlockBody::GetWaveArchiveInfoReferenceTable() const` | `middleware` (`game`) |
| `func_001f22c4` | 28 B | `src/nw4c/snd/snd_func_001f22c4.c` | `src/nw4c/snd_SoundArchiveFile__StreamSoundInfo_GetTrackInfoTable.cpp` | `SoundArchiveFile::StreamSoundInfo::GetTrackInfoTable() const` | `middleware` (`middleware`) |
| `func_001f22e0` | 40 B | `src/nw4c/snd/snd_func_001f22e0.c` | `src/nw4c/snd_SoundArchiveFile__StreamSoundInfo_GetStreamSoundExtension.cpp` | `SoundArchiveFile::StreamSoundInfo::GetStreamSoundExtension() const` | `middleware` (`game`) |
| `func_001f2308` | 44 B | `src/nw4c/snd/snd_func_001f2308.c` | `src/nw4c/snd_SoundArchiveFile__StringBlockBody_GetString.cpp` | `SoundArchiveFile::StringBlockBody::GetString(unsigned int) const` | `middleware` (`sdk`) |
| `func_001f2334` | 32 B | `src/nw4c/snd/snd_func_001f2334.c` | `src/nw4c/snd_SoundArchiveFile__LegacyStreamSoundInfo_GetLoopEndFrame.cpp` | `SoundArchiveFile::LegacyStreamSoundInfo::GetLoopEndFrame() const` | `middleware` (`game`) |
| `func_001f2354` | 32 B | `src/nw4c/snd/snd_func_001f2354.c` | `src/nw4c/snd_SoundArchiveFile__LegacyStreamSoundInfo_GetLoopStartFrame.cpp` | `SoundArchiveFile::LegacyStreamSoundInfo::GetLoopStartFrame() const` | `middleware` (`game`) |
| `func_001f2374` | 40 B | `src/nw4c/snd/snd_func_001f2374.c` | `src/nw4c/snd_SoundArchiveFile__LegacyStreamSoundInfo_GetStreamType.cpp` | `SoundArchiveFile::LegacyStreamSoundInfo::GetStreamType() const` | `middleware` (`game`) |
| `func_001f239c` | 28 B | `src/nw4c/snd/snd_func_001f239c.c` | `src/nw4c/snd_SoundArchiveFile__LegacyStreamSoundInfo_GetTrackInfoTable.cpp` | `SoundArchiveFile::LegacyStreamSoundInfo::GetTrackInfoTable() const` | `middleware` (`middleware`) |
| `func_001f23b8` | 52 B | `src/nw4c/snd/snd_func_001f23b8.c` | `src/nw4c/snd_SoundArchiveFile__LegacyStreamSoundInfo_IsLoop.cpp` | `SoundArchiveFile::LegacyStreamSoundInfo::IsLoop() const` | `middleware` (`game`) |
| `func_001f23ec` | 12 B | `src/nw4c/snd/snd_func_001f23ec.c` | `src/nw4c/snd_SoundArchiveFile__SoundInfo_GetStreamSoundInfo.cpp` | `SoundArchiveFile::SoundInfo::GetStreamSoundInfo() const` | `middleware` (`game`) |
| `func_001f23f8` | 12 B | `src/nw4c/snd/snd_func_001f23f8.c` | `src/nw4c/snd_SoundArchiveFile__SoundInfo_GetLegacyStreamSoundInfo.cpp` | `SoundArchiveFile::SoundInfo::GetLegacyStreamSoundInfo() const` | `middleware` (`game`) |
| `func_001f2700` | 192 B | `src/retries/func_001f2700.c` | `src/nw4c/snd_WaveSoundFileReader__ReadWaveSoundInfo.cpp` | `WaveSoundFileReader::ReadWaveSoundInfo(WaveSoundInfo*, unsigned int) const` | `sdk` (`sdk`) |
| `func_001f2ac8` | 60 B | `src/nw4c/snd/snd_func_001f2ac8.c` | `src/nw4c/snd_SoundArchiveFileReader__GetItemLabel.cpp` | `SoundArchiveFileReader::GetItemLabel(unsigned int) const` | `middleware` (`game`) |
| `func_001f2b90` | 8 B | `src/nw4c/snd/snd_func_001f2b90.c` | `src/nw4c/snd_SoundArchive__GetWaveArchiveCount.cpp` | `SoundArchive::GetWaveArchiveCount() const` | `middleware` (`game`) |
| `func_001f2b98` | 20 B | `src/nw4c/snd/snd_func_001f2b98.c` | `src/nw4c/snd_SoundArchiveFileReader__GetWaveArchiveCount.cpp` | `SoundArchiveFileReader::GetWaveArchiveCount() const` | `middleware` (`game`) |
| `func_001f2e3c` | 188 B | `src/wave12/func_001f2e3c.c` | `src/nw4c/snd_SoundArchiveFileReader__ReadStreamSoundInfo2.cpp` | `SoundArchiveFileReader::ReadStreamSoundInfo2(unsigned int, SoundArchive::StreamSoundInfo2*) const` | `middleware` (`middleware`) |
| `func_001f4500` | 12 B | `src/nw4c/snd/snd_func_001f4500.c` | `src/nw4c/snd_BankFile__InfoBlockBody_GetInstrumentReferenceTable.cpp` | `BankFile::InfoBlockBody::GetInstrumentReferenceTable() const` | `middleware` (`game`) |
| `func_001f450c` | 44 B | `src/nw4c/snd/snd_func_001f450c.c` | `src/nw4c/snd_BankFile__VelocityRegion_GetKeyGroup.cpp` | `BankFile::VelocityRegion::GetKeyGroup() const` | `middleware` (`game`) |
| `func_001f4538` | 60 B | `src/nw4c/snd/snd_BankFile_VelocityRegion_GetAdshrCurve.c` | `src/nw4c/snd_BankFile__VelocityRegion_GetAdshrCurve.cpp` | `BankFile::VelocityRegion::GetAdshrCurve() const` | `middleware` (`game`) |
| `func_001f4574` | 40 B | `src/nw4c/snd/snd_func_001f4574.c` | `src/nw4c/snd_BankFile__VelocityRegion_GetOriginalKey.cpp` | `BankFile::VelocityRegion::GetOriginalKey() const` | `middleware` (`game`) |
| `func_001f459c` | 44 B | `src/nw4c/snd/snd_func_001f459c.c` | `src/nw4c/snd_BankFile__VelocityRegion_IsIgnoreNoteOff.cpp` | `BankFile::VelocityRegion::IsIgnoreNoteOff() const` | `middleware` (`middleware`) |
| `func_001f45c8` | 24 B | `src/nw4c/snd/snd_func_001f45c8.c` | `src/nw4c/snd_BankFile__VelocityRegion_GetRegionParameter.cpp` | `BankFile::VelocityRegion::GetRegionParameter() const` | `middleware` (`game`) |
| `func_001f45e0` | 44 B | `src/nw4c/snd/snd_func_001f45e0.c` | `src/nw4c/snd_BankFile__VelocityRegion_GetInterpolationType.cpp` | `BankFile::VelocityRegion::GetInterpolationType() const` | `middleware` (`game`) |
| `func_001f460c` | 40 B | `src/nw4c/snd/snd_func_001f460c.c` | `src/nw4c/snd_BankFile__VelocityRegion_GetPan.cpp` | `BankFile::VelocityRegion::GetPan() const` | `middleware` (`game`) |
| `func_001f46a8` | 40 B | `src/nw4c/snd/snd_func_001f46a8.c` | `src/nw4c/snd_BankFile__VelocityRegion_GetVolume.cpp` | `BankFile::VelocityRegion::GetVolume() const` | `middleware` (`game`) |
| `func_00210900` | 44 B | `src/checkpoint10/collect-r2/func_00210900.cpp` | `src/nw4c/snd_BankFile__DEFAULT_ADSHR_CURVE.cpp` | `__sti___37_snd_BankFile__DEFAULT_ADSHR_CURVE_cpp` | `middleware` (`game`) |
| `func_0021443c` | 44 B | `src/checkpoint10/collect-r2/func_0021443c.cpp` | `src/nw4c/snd_WaveSoundFile__DEFAULT_ADSHR_CURVE.cpp` | `__sti___42_snd_WaveSoundFile__DEFAULT_ADSHR_CURVE_cpp` | `middleware` (`game`) |
| **Total (117)** | **7,312 B** | | | | |

**Notices.** Every `src/nw4c/snd_*` unit carries the SPDX identifier, the pinned commit
`15ddb5632db5a6f0d2f46e3827fc78df468684bd` and a dated notice (2026-12-07; 2026-12-08 for the units added or
changed in the rebases and in r2). `83` units adapt upstream bodies and cite the upstream file they come from (all
verified to exist at the pin): `snd_SoundArchiveFile.cpp` (32), `snd_SoundArchive.cpp` (20),
`snd_WaveSoundFile.cpp` (15), `snd_SoundArchiveLoader.cpp` (6), `snd_BankFileReader.cpp` (4),
`snd_WaveSoundFileReader.cpp` (2), `snd_Util.cpp` (1, `Util::IsLoadedWaveArchive`, r2), `snd_SoundDataManager.cpp`
(1), `snd_PlayerHeapDataManager.cpp` (1) and `include/nw/snd/snd_Util.h` (1, `BitFlag::GetValue`). `42` units
define members that the pinned commit only declares (every `SoundArchiveFileReader` member: the pin has no
`snd_SoundArchiveFileReader.cpp`) or that it lacks (retail-only members); each of these says "Written for this
project 2026-12-07 from the original's behaviour at <address>" and names the header that declares the member. One
of them, `snd_SoundArchiveFile__InfoBlockBody_GetItemPrefetchFileId.cpp` (`func_00139174`), also carries three
helpers copied unchanged from upstream `snd_SoundArchiveFile.cpp` (the file-local `GetItemTypeEnum` and the inline
`InfoBlockBody::GetSoundInfoReferenceTable`/`GetSoundInfo`) and now cites that file (r2); the other `41` carry no
upstream text (their inline helpers, e.g. `ReadFileInfo` in `ReadGroupInfo` and `ReadPlayerInfoField`, are
themselves written for this project). The NoteOn unit (`func_001d1c10`, `src/nw4c/snd/`, no notice) contains no
upstream text: it is the accepted project C view of the lane-1d note-on code (`[INFERENCE]` the retail
`SoundArchivePlayer::SequenceNoteOnCallback::NoteOn`, upstream `snd_SoundArchivePlayer.cpp:1170`; inherited
C-view table below), not game-side code.

**Profiles.** Every profile-changed unit was also compiled under its accepted profile
(`scratch/pk/c042/was-profile-match.txt`, private, plus `SetSoundArchive`): `80` of `84` match under both, and the
family profile `middleware` is selected (the profile of every accepted native `nw::snd` unit and of c043-r3's
`SoundDataManager` constructor). `middleware` is the only profile that matches `GetBankIds` (`func_00140bf0`,
was `game`) and `BankFileReader::Initialize` (`func_0015276c`, was `sdk`); the two initializer units need it for
their initializer names (below). Kept profiles: `InfoBlockBody::GetFileInfo` (`func_00144114`) matches only under
`game` and `WaveSoundFileReader::ReadWaveSoundInfo` (`func_001f2700`) only under `sdk` (packager probes under all
three), both their accepted profiles. `SoundDataManager::GetRequiredMemSize` and `SoundArchiveLoader::SetSoundArchive`
(was `game`) match under all three and take `middleware` with their classes; `PlayerHeapDataManager::Initialize`
matches only under `middleware`, its accepted profile. The r2 units match only under `middleware`
(`Util::IsLoadedWaveArchive`, `Util::BitFlag::GetValue`, `ReadStreamSoundInfo2` and the revised `func_001d860c`
MISMATCH under `game` and `sdk`; packager probes, re-run on r3's address-named `func_001d860c`).

### Revised existing units (`4` units, `4` functions, `512 B`; all re-MATCH, same path and profile)

| Unit | Function | Change |
| --- | --- | --- |
| `src/checkpoint10/collect-r2/func_001d860c.cpp` (`middleware`) | `func_001d860c` (44 B) | `[INFERENCE]` the retail `SequenceSound::LoadInfo` constructor. r3 (**Revisions from c042-r2**, F01): defined as `extern "C" SoundPreparationParameters *func_001d860c(SoundPreparationParameters *, arc, mgr, seq, banks, wave_info)`, returning the record as a constructor returns `this`, under its address name; the c010 and r2 `SoundPreparationParameters` C1/C2 keys are gone from `config/names.json`, so the project stand-in record has no names identity. Parameter types: archive `SoundArchiveAccessors *` → `const nw::snd::SoundArchive *` (c042), manager `SoundFileProvider *` → `const nw::snd::SoundDataManager *` and sequence/bank records `SoundPreparationInfo`/`SoundFileReference` → `const nw::snd::internal::LoadItemInfo *` (r2). The sole caller `0x001d1c94` is uncredited and no credited object references the address |
| `src/wave7/func_00144088.cpp` (`game`) | `func_00144088` (48 B) | calls `SoundArchive::ReadSoundArchivePlayerInfo` (was C `func_00181334` over the `SoundArchive`/`SoundPlayerResult` views). c043-r3 named this address `SoundArchivePlayer::GetRequiredStreamBufferSize(const SoundArchive*)`; adopting that native definition is blocked (see **Qualifications**) |
| `src/engine/audio/audio_manager_loader_thread.c` (`game`) | `func_0010a704` (256 B) | the retired `SoundArchivePlayerView *` field becomes an opaque `const void *` (never accessed); still calls C `func_00192ec8` (LoadData is not packaged) |
| `src/checkpoint10/func_0016a888.cpp` (`middleware`) | `func_0016a888` (164 B) | calls the now native `SoundArchiveLoader::detail_GetFileAddressByItemId`; loader parameter retyped `SoundLoaderState *` → `const nw::snd::internal::SoundArchiveLoader *` (no accepted caller); its two inherited non-native bindings (c037-r2) are gone. Like `func_0016a708`, it is (`[INFERENCE]`) the retail form of an upstream `Util::IsLoadedWaveArchive` overload, the wave-sound one (`wsdFile, index, arc, mgr`, `snd_Util.cpp:691`; called at `0x001d5720`/`0x001d575c` in `WaveSound::DataLoadTask::Execute` `0x001d5694`, as `snd_WaveSound.cpp:177`, and at `0x001d0530` in `0x001d03b0`); its retail result is the note's wave file (`WaveArchiveFileReader::GetWaveFile`, `NULL` when the archive is not loaded) rather than `bool`. It keeps its inherited `extern "C"` address name and has no upstream notice (accepted since `c010-r6`; not renamed here). r3 (**Revisions from c042-r2**, F09): `snd_Util.h` declares that overload with the retail `const void*` result, as it does for `0x0016a708`; no unit calls or defines the member |

`func_001d4124`, revised in place in the first packaging, is now a move: c043-r3 named it
`PlayerHeapDataManager::Initialize(const SoundArchive*)`, and the upstream body matches (`0x50`, `1` `branchnop`, the
tail call to `SetSoundArchive`), so it is defined natively together with its callee `SetSoundArchive` (`0x001d4174`).

## Held-Contract Residue Discharged (`docs/rulings/2026-10-25-held-contract-residue.json`)

Seven new functions are on the ruled list. The ruling credits nothing and changes no gate, and states: "New evidence
reopens a function through an ordinary checkpoint: an owner identity, an ABI proof, a recovered key-function TU, or a
lawful matching source." Each is reopened on that basis (no rule is relaxed):

| Function | Ruled entry | `docs/RESIDUE-TABLE.md` | Recorded blocker available in the repository |
| --- | --- | --- | --- |
| `func_001252b0` `LoadSoundGroup` | `functions[35]` | line 1355 | pointer to private `WAVES.json#/stable_residue_candidates/112` only |
| `func_00138f38` `WaveSoundFile::FileHeader::GetInfoBlock` | `functions[53]` | line 1373 | private `…/47` only |
| `func_0014077c` `LoadWaveArchiveTable` | `functions[56]` | line 1376 | private `…/46` only |
| `func_00185a88` `BankFileReader(const void*)` | `functions[166]` | line 1486 | private `…/46` only |
| `func_0018d51c` `LoadBank` | `functions[170]` | line 1490 | `config/candidates/c012.json#/holds/24` (below) |
| `func_0018d728` `LoadImpl` | `functions[171]` | line 1491 | private `…/46` only |
| `func_001d417c` `detail_LoadWaveArchiveByBankFile` | `functions[340]` | line 1663 | private `…/46` only |

The six `WAVES.json` pointers name a private integrator file that is not present on this machine
(`scratch/integrator/contract-waves/` is absent; V21Sweep's residue lookup records it as missing), so their exact
blocker text could not be re-read; the residue table classifies all seven as "User ruled documented residue; no
C/library credit". The one recorded contract in the repository, `c012` hold 24 for `LoadBank`, reads: *"The bank
loader declares native00183d3c as a separate C ArchiveLoader operation and constructs a competing BankReader/BankFile
view. The exact native loader/archive/allocator family is not adopted."* That is resolved here: `LoadBank` is the
native member, calls the native `LoadIndividualWave` (credited native since c037-r2) through its upstream
declaration, and constructs the native `BankFileReader`; `struct BankReader`, `struct BankFile` and every other bank
C view are removed (next section). For all seven the new evidence is the same kind: each is now a native member of
an upstream-declared class (owner identity; `LoadSoundGroup`, `LoadWaveArchiveTable`, `LoadBank`, `LoadImpl`,
`detail_LoadWaveArchiveByBankFile` and the two bank/wave-sound members are declared in the pinned headers), its body
is a lawful source (upstream-derived or written-for-this-project, per notice), every credited callee is a native
provider (the alias scan below finds no native-name-onto-C binding in any of their units), and the complete body
MATCHes under this checkpoint's headers.

## C Views Removed, and Inherited Ones Left

**Removed** (no source or header uses them any more; checked by word search over `src/` and `include/`, where
`BankFile`, `SoundArchive` and `WaveSoundData` now name only the native classes; other views of the same objects
under other tags remain, listed under **Other inherited C views left in place**, r3):
`69` C/C++ view types from `game/archive.h`, `game/sound_format.h`, `game/item_text.h`, `game/font_resource.h`,
`game/sound_loader.h`, `game/archive_runtime.h` and the two deleted headers `game/archive_resource.h` and
`game/sound_archive.h`, among them the archive views `ArchiveAccess`, `ArchiveIndex`, `ArchiveResourceTable`,
`SoundArchiveInfo`, `SoundArchiveReader`, `SoundArchivePlayerView`, `SoundArchiveAdapter`, `SoundArchiveAccessors`,
`SoundArchiveAddon` with its partly opaque `SoundArchiveAddonVTable`, the C `struct SoundArchive` and
`struct ArchiveHandle`, the bank views `BankFile`, `BankReader`, `BankBlock`, `BankInstrumentInfo`,
`BankWaveArchiveTable`, the wave-sound views `WaveSoundReader`, `WaveSoundInfoBlock`, `WaveSoundData`,
`WaveNoteInfo`, `WaveIdentifierTable`, the stream-sound views `W12cSoundDetail`/`W12cSoundOption`/
`W12cSoundOptionResult`, the hook views `SoundArchiveHook`/`SoundArchiveSupplement`, and the loader-lane views
`SoundArchiveRequestState`, `CachedSoundLoaderState` and `SoundLoaderCacheEntry` (users `func_001d4174`/
`func_001d4124`, now native); and the C prototypes of `96` `func_` addresses that are native members. The archive
hook these views left partly unnamed is now the native `internal::SoundArchiveParametersHook` (qualifications
below). Only a comment in `game/archive_ipc.h` ("distinct from the sound ArchiveHandle") still mentions the removed
tag (header not touched).

**Alias-binding scan (new gate).** For every credited object of the candidate build, every undefined symbol was
resolved through `config/names.json` (or its `func_` address) to the providing unit, and flagged when the provider
does not define that symbol (`scratch/pk/c042r2/tools/alias_full.py`, private). Against the Seq 36 build
`build/c040-names-rehome-r4-a` (c040-r4's prepare build of the Seq 36 ledger) with the Seq 36 names (`226` rows
ledger-wide), the candidate build `pk-c042-snd-native-family-r3`
**removes `20` rows and adds `0`**: the two c037-r2 bindings of `func_0016a888` and of the `d01f…` loader unit
(`WaveSoundFileReader` constructor, `SoundArchive::ReadWaveArchiveInfo`), the `b94b…`/`2d4f…` loader units'
`ReadWaveArchiveInfo`/`ReadSequenceSoundInfo`, the eight `WaveSoundFile` accessor bindings of
`snd_WaveSoundFileReader.cpp`, the C callers of `SoundInfo::GetSoundType` (4), `FileInfo::GetFileLocationType` and
`BankFile::FileHeader::GetInfoBlock` that are themselves rewritten, and the `PlayerHeapDataManager::Finalize`
reference to `SetSoundArchive` (`0x001d4174`, formerly provided by the C `func_001d4174.c`). `206` rows remain, all
inherited; the `nw::snd` ones:

| Caller (source) | Symbol it references | Provider (defines instead) | Kind |
| --- | --- | --- | --- |
| `src/wave14/func_001f1800.cpp`, `src/wave14/func_001f4dd8.cpp` (game `EventDispatcher`/`EventRoute::dispatch`) | `func_001f261c` | `src/nw4c/snd_SoundArchiveLoader.cpp` (`SoundArchiveLoader::GetFileAddressFromSoundArchive`) | C address name into a native provider (identical-code use by game code) |
| `src/wave18/func_001469a8.c` | `func_0014a31c` | `…SoundArchiveFile__SoundArchiveFile_FileHeader_GetFileBlockOffset.cpp` | C address name into a native provider; the caller itself is the C view of `SoundArchive::Initialize` (below) |
| `src/wave8/func_0017e2e8.c` | `func_00153de8`, `func_00153e54` | `src/nw4c/snd_SequenceSoundFile.cpp` (`FileHeader::GetDataBlock`/`GetLabelBlock`) | C address names into a native provider (SequenceSoundFile family) |
| `src/retries/func_001d3c78.c` (`SoundWaveReader`/`SoundWaveFile` C view, `WaveFile` family) | `func_001f47b4`, `func_001f481c` | `src/nw4c/snd_WaveFile.cpp` (`WaveFile::FileHeader::GetDataBlock`/`GetInfoBlock`) | C address names into a native provider |
| `src/wave13/func_001d9090.cpp` | `func_0017dfdc` | `src/nw4c/snd_InstancePool.cpp` (`PoolImpl::AllocImpl`) | C address name into a native provider |
| `src/wave13/func_00143db4.cpp` | `TaggedPoolList::TaggedPoolList()` | `src/nw4c/snd_FrameHeap.cpp` (`FrameHeap` C1/C2) | game name onto a native provider |
| `src/wave18/func_001d94a0.c` | `func_001d2d68` | `src/nw4c/snd_CurveAdshr.cpp` (`CurveAdshr::Reset`) | C address name into a native provider |
| `src/retries/func_0014bd20.cpp`, `src/retries/func_001492fc.cpp` | `SoundVoiceElement()`, `SoundPlaybackState()` | game C++ views | game names (not `nw::snd` symbols) |
| `src/engine/layout/list_controller_release.cpp` | `W6ListVec2D`/`InputRectangle` D1 | `src/nw4c/snd/snd_func_0018f7f0.c` | game names onto one C provider |

None of these sources, names or providers is touched by this checkpoint. No credited object references the c043-r3
names at `0x00144088` (`SoundArchivePlayer::GetRequiredStreamBufferSize`, below), `0x001469a8`
(`SoundArchive::Initialize`) or `0x0014d288` (`LoadItemInfo::LoadItemInfo()`); the last two are provided by C views
(below).

**Other inherited C views left in place** (no unit of this checkpoint introduces a use):

| C view (header) | Native object | Accepted users |
| --- | --- | --- |
| `SoundLoaderState`, `DirectSoundLoaderState`, `SoundLoaderVTable` (`game/sound_loader.h`, C++) | `SoundArchiveLoader` and its owner `SoundDataManager` (loader lane) | `src/wave16/func_001d0324.cpp`, `src/wave16/func_001d4324.cpp` (named by c043-r3 `SoundDataManager::~SoundDataManager` (D0) and `SoundArchiveLoader::~SoundArchiveLoader` (D2); untouched) |
| `W24eSoundLoader` (`{vtable, archive}`) and its container `W24eSoundLoadContext` (`loader` at `+0x0c`), local to `src/engine/audio/audio_manager_loader_thread.c` | `SoundArchiveLoader` (vptr at `+0`, `m_pSoundArchive` at `+4`, the word `SetSoundArchive` `0x001d4174` stores) and a `SoundDataManager`/`PlayerHeapDataManager` owner whose `SoundArchiveLoader` base is at `+0x0c` (`[INFERENCE]`, as `add r0, sb, #0xc` before LoadData at `0x001d83ec`) | `func_0010a704` (revised here: c042 retyped the `archive` field from the retired `SoundArchivePlayerView *` to an opaque `const void *`, comment "native nw::snd::SoundArchive, not accessed here"); the view is the receiver of the C-declared `func_00192ec8` (`SoundArchiveLoader::LoadData`, not packaged). Retargeting needs LoadData and the `SoundHeap` lane (**Targets Not Packaged**) |
| `SoundRuntime` (forward declaration local to `src/wave7/func_00144088.cpp`) | `SoundArchivePlayer` | `func_00144088` (revised here; never dereferenced; adoption blocked, **Qualifications**) |
| `RegionHeapOwner` (`game/region_heap.h`) | `SoundHeap` | `src/engine/audio/audio_manager_loader_thread.c` (passes it as LoadData's allocator; reason LoadData is not packaged) and the region-heap providers |
| `SoundPreparationParameters` (local to `src/checkpoint10/collect-r2/func_001d860c.cpp`, C++) with the opaque tag `SoundWaveInfo` | the retail `SequenceSound::LoadInfo` record (constructor `0x001d860c`) and the unrecovered type of its fifth pointer | `func_001d860c` (revised here; r2: its manager and sequence/bank records are the native `SoundDataManager` and `LoadItemInfo`; r3: a plain record with an address-named `extern "C"` initializer and no `names.json` key). The record stays a project stand-in: `nw/snd/snd_SequenceSound.h` does not compile in this project (`snd_BasicSoundPlayer.h`, `snd_SoundThread.h`, `snd_HardwareManager.h`, `snd_Channel.h`, `snd_Task.h` errors; packager probe), and the retail record (one pointer per bank, a fifth pointer, a constructor) differs from the pinned aggregate `{arc, mgr, seq, banks}`. The former stand-ins `SoundFileProvider` (in this unit), `SoundPreparationInfo` and `SoundFileReference` are removed |
| `WordPair` (`game/archive.h`) in `src/nw4c/snd/snd_func_0014d288.c` | `LoadItemInfo` (default constructor `0x0014d288`, named `_ZN2nw3snd8internal12LoadItemInfoC1Ev`; `{INVALID_ID, NULL}`) | `func_0014d288` (`void *func_0014d288(void *)`, untouched); its uses are the `__aeabi_vec_ctor_nocookie_nodtor` pool words `0x001d21f8`/`0x001d85d4` (no credited object references the name). Adoption needs an emitted out-of-line inline constructor; not attempted |
| `W24eSoundLayer`, `W24eSoundChannel`, `W24eInstrumentSource` (local to the NoteOn unit) | `SoundArchivePlayer`, its note-on callback and sequence-player data (lane 1d) | `func_001d1c10` (moved `.c` → `.cpp` here; only its archive test is retargeted to native `SoundArchive::IsAvailable`) |
| `ArchiveFile`, `ResourceBlock`, `RelativeReference`, `ArchiveBlockReference` (`game/archive.h`) | stream-file headers (StreamSoundFile family) | the stream-file providers (untouched) |
| `SoundWaveReader`, `SoundWaveFile` (`game/archive.h`) | `WaveFileReader`/`WaveFile` | `src/retries/func_001d3c78.c` (table above) |
| `SoundArchiveAccess` (local to `src/wave18/func_001469a8.c`) | `SoundArchive` (the function is named `SoundArchive::Initialize(SoundArchiveFileReader*)` in `config/names.json` by c043-r3, Seq 34: a native name on a C-view provider) | `func_001469a8` (untouched): the upstream body (reader at `+4`, `GetFileBlockOffset()` at `+0x10c`) plus the retail initialisation of `SoundArchive`'s own lock at `+0x110` (`b 0x00195ec4`). c042 said the owner of `+0x110` was unknown; `SoundArchive::SoundArchive()` `0x00148b9c` writes `+0x110..+0x118`, so the lock is `SoundArchive`'s, and r2 adds its storage to the header (**Headers**). Not adopted: the SDK lock type and its `Initialize` (`0x00195ec4`, C name `CTR_OS_MutexInitialize`) are not modelled in `include/nn/os.h`. The view's `+0x10c`/`+0x110` offsets agree with the header |
| `SequencePlayer` (`game/sequence.h`), `SoundInstance`, `PoolList` (`game/sound_runtime.h`) | `driver::SequenceSoundPlayer`, `BasicSound`, `ExternalSoundPlayer` | as recorded in c037-r2 (`func_001d2cf0`, `func_001d2d14`, …); `SequencePlayer`'s four embedded bank readers become opaque bytes here |
| `SoundFileProvider` (local to `src/wave8/func_0016a92c.cpp`, C++: five reserved virtual slots, `get_file` at slot 5, reserved bytes, a `SoundFileCache`) | `SoundDataManager` (the object `func_001d860c` types as `const nw::snd::SoundDataManager *`) | `func_0016a92c` (`game`, untouched), named `SoundDataManager::detail_GetFileAddress(u32) const` by c043-r3, defined as `extern "C" func_0016a92c(SoundFileProvider *, unsigned)` (r3; c042-r1 review b-F02) |
| `SoundArchiveHeader` (`game/sound_archive_header.h`: signature, byte order, header size, version, file size, block count, three `ArchiveBlockReference`s) | `SoundArchiveFileReader` (its leading CSAR file header) and the CSAR `SoundArchiveFile::FileHeader` | `func_00147054` (`middleware`, `src/checkpoint11/sound_archive_header-r5.cpp`, untouched), named `SoundArchiveFileReader::Initialize(const void*)` by c043-r3; the receiver is typed as the header record it is copied into (r3) |
| `SoundContainerFile` (`game/archive.h`: `reserved00[0x14]`, three `ArchiveBlockReference`s; kept when this checkpoint removes the sibling archive views from that header) | `SoundArchiveFile::FileHeader` | `func_0014766c`, `func_001476ac` (`game`, `src/wave9/`, untouched), named `SoundArchiveFile::FileHeader::GetInfoBlockSize`/`GetInfoBlockOffset() const` by c043-r3, each with an inherited `ORIGINAL BUG:` comment (r3) |
| `SoundArchiveLoaderW9J`, `SoundArchiveLoaderStateW9J` (`game/sound_archive_loader.h`: `reserved00[0x100]`, then a `ResourceFile` at `+0x11c` and `union { SoundContainerFile info; MemoryFileReaderW9J memory; }`, a pun of the embedded file reader and its header) | `RomSoundArchive` (its file stream and embedded `SoundArchiveFileReader`) | `func_00143b28` (`sdk`, `src/sdk2/func_00143b28.cpp`, untouched), named `RomSoundArchive::LoadHeader(void*, unsigned long)` by c043-r3; it calls the C names of the two `FileHeader` getters above and of `SoundArchiveFileReader::SetInfoBlock` (`0x001470bc`, provided by the C `src/nw4c/snd/snd_func_001470bc.c` over a local `MemoryFileReaderW9J`) (r3) |
| `FileSoundController001d40a8` (`game/sound_controller.h`) with its base `ResourceState001d0164` (`game/audio_voice.h`: `{vtable, field04, reserved08, mask, flags}`, i.e. `SoundArchive`'s first `0x10` bytes: vptr, `m_pFileReader`, `m_pParametersHook`, and the `'/'`, `0` stored into `m_ExtFileRoot` at `+0x0c`/`+0x0d`), a `ResourceOwner` at `+0x11c` and a `ResetState001d4850` | `RomSoundArchive` over `SoundArchive` (the `+0x11c` owner agrees with the `0x11c`-byte `SoundArchive` of this checkpoint) | `func_001d40a8` (`game`, `src/wave13/func_001d40a8.cpp`, untouched, inherited `__forceinline` helpers), named `RomSoundArchive::~RomSoundArchive()` (D1) by c043-r3; it installs `data_002247f0` and calls by C name `SoundArchiveFileReader::Finalize` (`0x001d4850`, C `snd_func_001d4850.c` over `ResetState001d4850`), `SoundArchive::Finalize` (`0x001d0164`, C `snd_func_001d0164.c`) and `SoundArchive::~SoundArchive` (D2, `0x001d017c`, `src/wave15/func_001d017c.cpp`), the last two over `ResourceState001d0164`. The unnamed `func_001d01cc` (`src/wave13/func_001d01cc.cpp`) calls `func_001d40a8` and then `Engine_DeleteWrapper` over the same view (r3) |
| `SoundResourceFactory` (opaque class tag local to `src/wave8/func_001f2614.cpp`) | `RomSoundArchive` | `func_001f2614` (`game`, untouched), named `RomSoundArchive::detail_GetFileAddress(u32) const` by c043-r3, defined as `extern "C" void *func_001f2614(SoundResourceFactory *)` returning `0` without the file-id parameter (r3) |

The last six rows (r3; **Revisions from c042-r2**, F02) are views of objects this checkpoint models natively, each
provider bound in `config/names.json` to a c043-r3 native name while defining an `extern "C"` `func_` symbol over a
view. No unit of this checkpoint uses them, and the alias-binding scan has no row for them because no credited
object references those native names. They are not retired here: each would be a further native rewrite with its
own moves and review rows (the `__forceinline` destructor and the `LoadHeader` stream calls among them).

## Headers (`19` modified, `0` new, `2` removed)

Re-verification: **`287`** units of the composed ledger (`316` functions) include a modified header (closure over
`#include`): `130` of this checkpoint's units (the `126` candidate units and the `4` revised ones), `9` units of
reopened R1 callers (`9` functions; the other `54` R1 callers include no modified header) and `148` accepted units
outside the review scope (`174` functions, the count c042's review b-F07 gave on the Seq 35 ledger; one of them,
`menu_item_get_table2_entry.c`, is at the path c040-r4 moved it to). All `287`
re-MATCH with `tools/match.py` under their ledger profiles; nine units need their zero-credit companion helpers
passed as `--extra-source` (helpers as recorded in the Seq 35 receipt
`accept/c041-drift-wave/receipts/c041-drift-wave-a.json`: `question_handwriting_refresh_item.c`,
`question_choice_text_controller.c`, `question_handwriting_toggle_answer_view.c`, `question_prompt_header_init.c`,
`scene_11_question_setup.cpp`, `scene_12_question_setup.cpp`, `training_item_category_step.c`, `func_001ddde4.c`,
`func_00169018.c`; each references zero-credit helper symbols absent from `names.json`, so a standalone run cannot
link it with or without this checkpoint), and all are also verified by the full candidate build. No unit reports
`MISMATCH` or `EXTENT`. The most-included modified headers are `snd_Util.h` (`165` units), `snd_SoundArchive.h`
(`109`) and `game/archive.h` (`98`).

Removed (no includer left): `include/game/archive_resource.h`, `include/game/sound_archive.h`. Game headers modified:
`game/archive.h`, `game/archive_queries.h`, `game/event_route.h`, `game/font_resource.h`, `game/item_text.h`,
`game/sound_format.h`, `game/archive_runtime.h` (removals of the views and prototypes above only),
`game/sequence.h` and `game/sound_loader.h` (below). Every modified `include/nw/snd/` header (`10`) carries a dated
GPL-3.0 §5(a) notice.

Layout changes and every original access found for them (callers located by an ARM `bl` scan of the image;
credited accessors MATCH under these headers):

| Header: member | Offset, type | Original accesses |
| --- | --- | --- |
| `snd_SoundArchive.h`: `m_pParametersHook` (`[INFERENCE]` name) | `+0x08`, pointer | `ldr r0, [r4, #8]` in every `SoundArchive` `Read*`/`detail_Read*` member (e.g. `0x001858f8`); uncredited `0x001d0614` `ldr r0, [r0, #8]` at `0x001d13b4`; the constructor `0x00148b9c` clears it (`str r2, [r0, #8]`, `0x00148bac`) |
| `snd_SoundArchive.h`: `m_ExtFileRoot` (moved by the hook) | `+0x0c`, `char[256]` | `add r0, r5, #0xc` / `add r1, r5, #0xc` in `OpenExtStreamImpl` (`0x00143e30`, `0x00143e5c`) |
| `snd_SoundArchive.h`: `m_FileBlockOffset` (moved by the hook) | `+0x10c`, `u32` | credited `detail_OpenFileStream` reads it (MATCH); accepted C `func_001469a8` (`SoundArchiveAccess` view, `block_offset` at `0x10c`) `str r0, [r4, #0x10c]` (`0x001469bc`) |
| `snd_SoundArchive.h`: `m_LockStorage[3]` (r2; `[INFERENCE]` name; retail size `0x11c`) | `+0x110`, `+0x114`, `+0x118`, `u32` each | constructor `0x00148b9c`: `str r2, [r0, #0x110]` (`0x00148bb0`, `0`), `add r1, r0, #0x110` then `strd r2, r3, [r1, #4]` (`0x00148bb8`, `0` and `-1`); `SoundArchive::Initialize` (C `func_001469a8`) tail-calls `0x00195ec4` on `this + 0x110`, which sets word `+0` to `1` through `0x0012e560` (`ldrex`/`strex`) and stores `0` at `+4`/`+8` (`0x00195ed4`/`0x00195ed8`); the derived `RomSoundArchive` constructor `0x00146f44` calls `0x00148b9c` and stores its own members from `+0x11c` (`str r1, [r0, #0x11c]`, `0x00146f7c`). No credited unit accesses these words (sizes: `sizeof(SoundArchive)` `0x11c`, `sizeof(MemorySoundArchive)` `0x164`; packager probe) |
| `snd_SoundArchive.h`: `SoundArchiveParametersHook::m_IsEnabled` | `+0x04`, `bool` | `ldrb r3, [r0, #4]` in each wrapper (e.g. `0x00185904`); uncredited `strb fp, [r0, #4]` at `0x001d13b8` and `ldrbne r1, [r0, #4]` at `0x001d1368`/`0x001d13cc` |
| `snd_SoundArchive.h`: `SoundArchivePlayerInfo::streamBufferTimes` | `+0x1c`, `int` | writer `ReadSoundArchivePlayerInfo` `strls r0, [r4, #0x1c]` / `strhi r1, [r4, #0x1c]` (`0x0014a42c`/`0x0014a434`); the five callers of `SoundArchive::ReadSoundArchivePlayerInfo` (`0x0014385c` ×2, `0x00143f24`, `0x00144088`, `0x00146a68`) reserve the 0x20-byte record on their stacks and read only `+0x00`/`+0x04`/`+0x08`/`+0x10`/`+0x14` (stack loads re-read over each whole function) |
| `snd_SoundArchiveFile.h`: `SoundArchivePlayerInfo::streamBufferTimes`, `padding` | `+0x0e` `u8`, `+0x0f` `u8` (was `u16 padding`) | `ldrbls r0, [r0, #0xe]` (`0x0014a428`); `+0x0f` is read by nothing |
| `snd_SoundArchive.h`: `GroupInfo::groupFileSize` | `+0x04`, `u32` | writer `ReadGroupInfo` `str r5, [r4, #4]` (`0x001f2b80`); the constructor inlined in `detail_GetFileAddressByItemId` clears both words, `stm sp, {r0, r2}` (`0x0016a344`) |
| `snd_SoundArchive.h`: `StreamSoundInfo2` `{isLoop, loopStartFrame, loopEndFrame}` | `+0x00` `bool`, `+0x04` `u32`, `+0x08` `u32` | writer `ReadStreamSoundInfo2` `strb r1, [r4]`, `str [r4, #4]`, `str [r4, #8]` (`0x001f2ea0`-`0x001f2eb0`, `0x001f2ed0`/`0x001f2edc`); the only reader, uncredited `0x001d15d8` (record passed from `0x001d0614` at `0x001d12c0`): `ldrsb r0, [r0]`, `ldr [r0, #4]`, `ldr [r0, #8]` (`0x001d18b8`-`0x001d18d8`) |
| `snd_SoundArchiveFile.h`: `StreamSoundInfo` (retail) | `allocTrackCount` `+0` u16, `allocChannelCount` `+2` u16, `toTrackInfoTable` `+4` Reference, `pitch` `+0x0c` f32, `toSendValue` `+0x10`, `toStreamSoundExtension` `+0x18`, `prefetchFileId` `+0x20` u32 | `GetTrackInfoTable` `ldrh [r0, #4]`/`ldr [r0, #8]` (`0x001f22c4`); `GetStreamSoundExtension` `ldrh [r0, #0x18]`/`ldr [r0, #0x1c]` (`0x001f22e0`); `0x001f22b8` `ldr [r0, #0x14]`; `GetItemPrefetchFileId` `ldr r2, [r0, #0x20]` (`0x001391cc`) |
| `snd_SoundArchiveFile.h`: `StreamSoundExtension` | `+0` u32 (byte 0 stream type, byte 1 loop flag), `+4`, `+8` u32 | `ldr r1, [r0]` then `lsl #16; lsr #24` (byte 1), `ldr [r0, #4]`, `ldr [r0, #8]` (`0x001f2e8c`-`0x001f2eac`) |
| `snd_SoundArchiveFile.h`: `LegacyStreamSoundInfo` | `toTrackInfoTable` `+4`, `reserved[3]` `+0x0c`, `optionParameter` `+0x18` | `0x001f239c` `ldrh [r0, #4]`/`ldr [r0, #8]`; `add r0, r0, #0x18` in `0x001f2374`, `0x001f23b8`, `0x001f2354`, `0x001f2334`; `GetLegacyStreamSoundInfo` `ldr [r0, #0x10]` (`0x001f23f8`, same reference as `GetStreamSoundInfo`) |
| `snd_BankFileReader.h`: `m_IsInitialized` (`[INFERENCE]` name); 12-byte reader | `+0x08`, `bool` | `strb` `0x00185a9c`/`0x00185ad8` (constructor), `0x001527b0` (`Initialize`); `ldrb` `0x00185a6c` (`GetWaveIdTable`), `0x001f1b70` (`ReadVelocityRegionInfo`) |
| `game/sequence.h`: `SequencePlayer::banks` → `reserved_bank_file_readers[4][0xc]` | same offset and size (the old `struct BankReader` was `{ptr, ptr, u8}` = 12 bytes) | no source accesses the member |
| `snd_WaveSoundFileReader.h`: `WaveSoundInfo::lpfFreq`, `biquadType`, `biquadValue` (`[INFERENCE]` names) | `+0x0e`, `+0x0f`, `+0x10`, `u8` | writer `ReadWaveSoundInfo` `strb` `+0x0e`/`+0x0f`/`+0x10` (`0x001f2784`-`0x001f27b4`); its sole caller `0x001d5864` reads only the envelope bytes `+4`..`+8` (`ldrb` `0x001d5938`-`0x001d5968`) |

Other header changes (no layout effect): `snd_SoundArchive.h` declares the hook class, `detail_ReadStreamSoundInfo2`,
`GetItemPrefetchFileId` and the retail `detail_OpenFileStream`/`OpenExtStream`/`OpenExtStreamImpl` signatures (the
`MemorySoundArchive`/`RomSoundArchive` overrides follow); `snd_SoundArchiveFileReader.h` declares the retail
`GetItemPrefetchFileId` and `ReadStreamSoundInfo2`; `snd_SoundArchiveFile.h` the retail accessors listed under
**Qualifications**; `snd_BankFileReader.h` `Initialize` and a pointer-returning `GetWaveIdTable` (NULL for an
unread file, `0x00185a6c`); `snd_BankFile.h`/`snd_WaveSoundFile.h` the shared `DEFAULT_ADSHR_CURVE` statics (retail
objects `0x002437f8`/`0x0024380a`, built by the initializers `0x00210900`/`0x0021443c`) and the three
`WaveSoundInfo` option-bit-2 getters; `snd_Util.h` makes `BitFlag::GetValue` a declaration (the original calls one
shared copy at `0x0018279c`; every accepted includer re-MATCHes with the call). `game/sound_loader.h`: the
`func_0016a888` prototype takes native types and its comment no longer lists the two bindings this checkpoint
removes; the `func_001d4124`/`func_001d4174` prototypes and `CachedSoundLoaderState`/`SoundLoaderCacheEntry` are
removed with their users. `SoundArchive` grows from the pinned `0x10c` to its retail `0x11c` bytes (the hook
pointer at `+0x08` and, r2, the lock words at `+0x110`), so derived-class members shift; no credited unit accesses
a `MemorySoundArchive`/`RomSoundArchive` data member (the credited `snd_MemorySoundArchive.cpp` holds only
`MemoryFileStream` members and re-MATCHes), and the retail `RomSoundArchive` places its first member at `+0x11c`.
`snd_Util.h` (r2) also replaces the bank-file `Util::IsLoadedWaveArchive` declaration with the retail one, and (r3)
declares the wave-sound overload with its retail `const void*` result (`[INFERENCE]` `0x0016a888`, which keeps its
address name; dated notice line; no unit calls or defines the member, so no object changes). None of these headers
defines a partially opaque `*VTable`.

## `config/names.json`

`+122` entries, `-8`, `0` other changes, applied on the Seq 36 names (Seq 35, which includes c043-r3's `431` and
c041's additions, plus c040-r4's `+321` / `-6`): no added key exists on main, every removed key is a Seq 35 key, and
no added address is named by any entry added since Seq 33 except `0x001f24f8`, whose c043-r3 key this checkpoint
removes and re-keys (below). Removed: `ArchiveAccess::read_resource_info` (`0x00183eb0`),
`SoundArchiveAdapter::readRange` (`0x00131824`), `SoundArchiveAccessors::readBankFileId` (`0x00185aec`), c010's two
`SoundPreparationParameters` C1/C2 spellings over `SoundArchiveAccessors *`/`SoundFileProvider *` (`0x001d860c`;
r2 re-added them over the native parameter types, r3 drops that re-add: the address keeps its address name,
**Revisions from c042-r2**, F01), c043-r3's `RomSoundArchive::OpenExtStream(void*, int, const char*,
unsigned, unsigned) const` (`0x001f24f8`, re-added with the retail signature `(void*, int, const char*, void*, int,
unsigned) const`, r2: **Revisions from c042**, a-F03), and the two hash-suffixed initializer names
`__sti___17_func_00210900_cpp_475e889f` / `__sti___17_func_0021443c_cpp_b254dc20` (re-added as
`__sti___37_snd_BankFile__DEFAULT_ADSHR_CURVE_cpp` / `__sti___42_snd_WaveSoundFile__DEFAULT_ADSHR_CURVE_cpp`, the
names ARMCC 4.1 derives from the new file names under `middleware`). r2 adds
`Util::IsLoadedWaveArchive(LoadItemInfo*, bool*, const void*, const SoundArchive&, const SoundArchiveLoader&)` at
`0x0016a708` (`function`; evidence: its three call sites `0x001d84c0`/`0x001d8518` in
`SequenceSound::DataLoadTask::Execute` `0x001d8398` and `0x001d2030` in the uncredited `0x001d1c94`).

Every added name except the re-keyed `RomSoundArchive::OpenExtStream` is referenced or defined by a credited object
of the candidate build (checked over all objects); that one, like the key it replaces, is an uncredited name that no
credited object references. Every added entry's evidence carries `[INFERENCE]` (except the catalogued library
identity `strncat`), the identity basis (declared in the pinned upstream header; "declared upstream with a different
signature/return type; the retail signature is project-declared" for `OpenExtStreamImpl`, `detail_OpenFileStream`
and `BankFileReader::GetWaveIdTable`, r2; or "not declared at the pinned commit (retail-only member; project
name)"), the crediting unit, and the original references re-read from the image: every `bl`/tail-`b` site with its
containing function, address words (pool or data), or, for the six `SoundArchiveFileReader` members that have no
call site (`GetSoundType`, `GetItemPrefetchFileId`, `GetWaveArchiveIdTable`, `GetFileCount`, `GetPlayerCount`,
`GetWaveArchiveCount`), the fall-through from the `SoundArchive` member before them (the `branchnop` row at `+4`).
Eleven added names are at uncredited addresses (callee names only; kind `unmatched_function` for the nine
functions, r2): `strncat` (Thumb, `blx` at `0x00143ed0`), `SoundArchiveLoader::LoadWaveSound` (`0x00131030`),
`SoundArchiveFileReader::GetWaveArchiveIdTable` (`0x00140ecc`) and `ReadStreamSoundInfo` (`0x001f2bac`),
`WaveSoundFile::WaveSoundInfo::GetPitch` (`0x001f1af4`), `BankFile::Instrument::GetKeyRegion` (`0x001f4408`),
`BankFile::KeyRegion::GetVelocityRegion` (`0x001f46d0`), `BankFile::VelocityRegion::GetPitch` (`0x001f4634`),
`RomSoundArchive::OpenExtStream` (`0x001f24f8`, r2), and the data objects `BankFile::DEFAULT_ADSHR_CURVE`
(`0x002437f8`) and `WaveSoundFile::DEFAULT_ADSHR_CURVE` (`0x0024380a`).

**Names on shared addresses (c043-r3 wins).** c043-r3 names three addresses whose providers this checkpoint
rewrites, all with upstream mangled names, and this checkpoint adds no name at any of them: `0x00143f04`
`SoundDataManager::GetRequiredMemSize(const SoundArchive*) const`, now defined under that name with the upstream body
(`snd_SoundDataManager__GetRequiredMemSize.cpp`) instead of the accepted `func_00143f04` C view over
`struct SoundChannelState` (which also used `static __forceinline`); `0x001d4124`
`PlayerHeapDataManager::Initialize(const SoundArchive*)`, now defined natively with the upstream body, together
with its tail callee `0x001d4174` `SoundArchiveLoader::SetSoundArchive(const SoundArchive*)` (named before Seq 33,
so far provided by the C `func_001d4174.c`); and `0x00144088`
`SoundArchivePlayer::GetRequiredStreamBufferSize(const SoundArchive*)`, whose accepted provider stays
`func_00144088` (revised here; **Qualifications**).

## Gates Run by the Packager

- `tools/match.py`: all `130` in-scope units MATCH (`126` candidate units, `4` revised in place) under their
  ledger profiles; all `287` header-affected units re-MATCH as above (`316` functions).
- `tools/interfaces.py check --allow-unchecked-cpp` on the composed ledger (`3,134` units): `0` disagreements,
  `0` policy findings (`2,043` checked, C++ units ODR-checked only).
- `tools/argcheck.py`: see **Caller-Contract Audit**.
- Candidate build `pk-c042-snd-native-family-r3` (fresh, on this commit's sources): `PASS`, `3,203`
  functions / `438,608 B`, `credited_functions_exact`, `code_bin_identical`, `exefs_code_identical`.
- Alias-binding scan: `0` rows added, `20` removed (above).
- `tools/readability_report.py --check`: passes (it reads `config/matches.json`, Seq 36).
- `git diff --check`: clean.

## Reopened Removed-Helper (R1) Callers

Every header change reopens every credited R1 caller (`accept.linker_review_summary` over-binds revised headers).
The composed ledger has **`63`** R1 callers (`28,616 B`): the `56` of c036–c037-r2 and the `7` added by c041
(`5,556 B`); c040-r4 (Seq 36) added none and moved none of their sources. `accept.linker_review_summary` over
`pk-c042-snd-native-family-r3` returns these `63` and no other, and every rewrite row of every function in that
build equals the Seq 36 receipt `accept/c040-names-rehome-r4/receipts/c040-names-rehome-r4-a.json` (`330` functions
with rows, object paths and the link-order `section_index` of the one L1 rebinding normalized; `216` `branchnop`
rows, `51` removed callees, `22` U1 removals, `1` literal rebinding, `22` section rewrites, one L1 function in both;
the Seq 35 receipt `accept/c041-drift-wave/receipts/c041-drift-wave-a.json` gives the same rows). All
`106` caller and helper sources are unchanged by this checkpoint. This checkpoint adds no R1 caller or helper.

**Qualification for every R1 row (`[INFERENCE]`):** the selected `armlink5-inline-branchnop-v20` R1 rewrites
establish the surviving instructions only, not the historical existence, identity or outlining of the removed
candidate-only helpers named in each row. No helper receives credit; every caller carries a visible
`[INFERENCE]` note.

| Function | Size | Profile | Caller source | Removed helper(s) (R1 rows) | Helper source(s) | Notes |
| --- | ---: | --- | --- | --- | --- | --- |
| `func_0010be58` | 60 B | `game` | `src/models/func_0010be58/func_0010be58.c` | `result_failure_bits` (1 `inline_insn`) | `src/models/func_0010be58/result_failure_bits.c` |  |
| `func_00112628` | 36 B | `sdk` | `src/models/linear_buffer/func_00112628.c` | `InitializeLinearBufferAllocator` (1 `inline_insn`) | `src/models/linear_buffer/linear_buffer_allocator.c` |  |
| `func_00112b5c` | 36 B | `sdk` | `src/models/linear_buffer/func_00112b5c.c` | `InitializeLinearBufferAllocator` (1 `inline_insn`) | `src/models/linear_buffer/linear_buffer_allocator.c` |  |
| `func_001131d4` | 36 B | `sdk` | `src/models/linear_buffer/func_001131d4.c` | `InitializeLinearBufferAllocator` (1 `inline_insn`) | `src/models/linear_buffer/linear_buffer_allocator.c` |  |
| `func_00134190` | 124 B | `game` | `src/wave20/func_00134190.cpp` | `destroy_text_writer_copy` (1 `inline_nop`) | `src/engine/scene/helpers/destroy_text_writer_copy.c` |  |
| `func_0013f06c` | 164 B | `middleware` | `src/models/func_0013f06c/func_0013f06c_unbound.cpp` | `frame_heap_release_lock`, `frame_heap_release_unlock` (2 `inline_nop`) | `src/models/func_0013f06c/frame_heap_unbound_hooks.c` |  |
| `func_0015f890` | 44 B | `game` | `src/models/func_0015f890/func_0015f890.cpp` | `completeTextResourceDestruction` (1 `inline_nop`) | `src/models/func_0015f890/text_base_destruction.c` | installs explicit `ItemPageVTable` `data_00223508` |
| `func_0015f8f0` | 500 B | `game` | `src/game/scenes/scene_12_question_setup.cpp` | `r41279_item_identifier`, `tier4_page_count`, `tier4_panel_set_answer_id` (4 `inline_insn`) | `src/game/common/item_page_count_accessor.c`, `src/game/common/panel_answer_id_setter.c`, `src/models/func_001ddde4/item_identifier.c` |  |
| `func_00161650` | 168 B | `game` | `src/game/scenes/scene_12_exit_impl.cpp` | `release_choice_transient` (1 `inline_nop`) | `src/engine/scene/helpers/release_choice_transient.c` |  |
| `func_001616f8` | 984 B | `game` | `src/game/scenes/scene_12_init.cpp` | `TU924_page_count`, `TU924_reset_prompts` (1 `inline_insn`, 1 `inline_nop`) | `src/models/func_001e0afc/removed_initializers.c` | added by c041 |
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
| `func_00179ad8` | 624 B | `game` | `src/game/question/question_choice_text_controller.c` | `tier4_item_hint_detail_text`, `tier4_item_hint_id`, `tier4_item_name_count`, `tier4_page_count` (7 `inline_insn`) | `src/game/common/item_page_count_accessor.c`, `src/game/common/question_hint_accessor.c`, `src/game/common/question_item_accessors.c` | added by c041 |
| `func_001819f4` | 88 B | `game` | `src/wave18/func_001819f4.c` | `register_drawing_input_cleanup` (1 `inline_nop`) | `src/models/object_registration/drawing_input.c` | plus 1 non-R1 `inline_nop` (bound callee) |
| `func_00185bfc` | 92 B | `game` | `src/wave7/func_00185bfc.c` | `register_stream_manager_cleanup` (1 `inline_nop`) | `src/models/object_registration/stream_manager.c` | plus 1 non-R1 `inline_nop` (bound callee) |
| `func_00185d1c` | 88 B | `game` | `src/wave4/func_00185d1c.c` | `register_object_manager_cleanup` (1 `inline_nop`) | `src/models/object_registration/object_manager.c` | plus 1 non-R1 `inline_nop` (bound callee) |
| `func_001916e8` | 88 B | `game` | `src/wave7/func_001916e8.c` | `register_stream_manager_cleanup` (1 `inline_nop`) | `src/models/object_registration/stream_manager.c` | plus 1 non-R1 `inline_nop` (bound callee) |
| `func_001a00f8` | 264 B | `game` | `src/models/func_001a00f8/func_001a00f8.c` | `r4040_transition_active` (1 `inline_insn`) | `src/models/func_001a00f8/transition_active.c` |  |
| `func_001a0250` | 768 B | `game` | `src/game/scenes/scene_07_init.cpp` | `initialize_category_panel`, `initialize_handle_panel`, `initialize_selector` (3 `inline_nop`) | `src/models/func_001ed874/category_initializers.c`, `src/models/func_001ed874/handle_panel_initializer.c`, `src/models/func_001ed874/selector_initializer.c` | added by c041 |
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
| `func_001b8c14` | 908 B | `game` | `src/game/scenes/scene_15_init.cpp` | `initialize_category_panel`, `initialize_handle_panel`, `initialize_selector` (3 `inline_nop`) | `src/models/func_001ed874/category_initializers.c`, `src/models/func_001ed874/handle_panel_initializer.c`, `src/models/func_001ed874/selector_initializer.c` | added by c041 |
| `func_001b9f18` | 700 B | `game` | `src/models/func_001b9f18/func_001b9f18.cpp` | `scene_drawing_state` (1 `inline_insn`) | `src/models/func_001b9f18/drawing_state.c` |  |
| `func_001ba338` | 640 B | `game` | `src/game/scenes/scene_02_init.cpp` | `initialize_user_geometry` (1 `inline_nop`) | `src/engine/scene/helpers/init_user_geometry.c` |  |
| `func_001bbfc4` | 604 B | `game` | `src/game/scenes/scene_16_detail_update.cpp` | `tier4_menu_row_selected` (2 `inline_insn`) | `src/game/common/menu_row_accessors.c` |  |
| `func_001bc5ac` | 924 B | `game` | `src/game/scenes/scene_16_init.cpp` | `initialize_category_panel`, `initialize_handle_panel`, `initialize_selector`, `set_message_layout_ready` (1 `inline_insn`, 3 `inline_nop`) | `src/engine/layout/helpers/message_layout_set_ready.c`, `src/models/func_001ed874/category_initializers.c`, `src/models/func_001ed874/handle_panel_initializer.c`, `src/models/func_001ed874/selector_initializer.c` | added by c041 |
| `func_001bd68c` | 696 B | `game` | `src/models/func_001bd68c/func_001bd68c.cpp` | `r41262_drawing_state` (1 `inline_insn`) | `src/models/func_001bd68c/drawing_state.c` | revised in c035 (`query[0]`), unchanged here |
| `func_001bdc7c` | 252 B | `game` | `src/game/scenes/scene_17_init.cpp` | `initialize_handle_panel`, `initialize_selector` (2 `inline_nop`) | `src/models/func_001ed874/handle_panel_initializer.c`, `src/models/func_001ed874/selector_initializer.c` | direct `__forceinline` |
| `func_001c09e8` | 840 B | `game` | `src/game/user/user_setup_name_input_update.c` | `scene_drawing_state` (1 `inline_insn`) | `src/models/func_001b9f18/drawing_state.c` | direct `__forceinline` |
| `func_001c21c8` | 184 B | `game` | `src/game/menu/menu_calendar_view_get_instance.cpp` | `register_display_collection_cleanup` (1 `inline_nop`) | `src/models/object_registration/display_collection.c` | added by c035-r2 (new helper unit); plus 1 non-R1 `inline_nop` (`func_00215ec4`, guard release) |
| `func_001ddde4` | 464 B | `game` | `src/models/func_001ddde4/func_001ddde4.c` | `r41279_item_category`, `r41279_item_identifier` (3 `inline_insn`) | `src/models/func_001ddde4/item_accessors.c`, `src/models/func_001ddde4/item_identifier.c` |  |
| `func_001ddfb4` | 780 B | `game` | `src/game/question/question_handwriting_toggle_answer_view.c` | `r41279_item_category`, `r41279_item_identifier`, `tier4_panel_set_answer_id` (4 `inline_insn`) | `src/game/common/panel_answer_id_setter.c`, `src/models/func_001ddde4/item_accessors.c`, `src/models/func_001ddde4/item_identifier.c` | added by c041 |
| `func_001de2c0` | 568 B | `game` | `src/game/question/question_prompt_header_init.c` | `r41279_item_category`, `tier4_page_count` (2 `inline_insn`) | `src/game/common/item_page_count_accessor.c`, `src/models/func_001ddde4/item_accessors.c` | added by c041 |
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
| **Total (63)** | **28,616 B** | | | | | |

**Inherited output-shaping qualifications of reopened rows** (sources unchanged; each row stays `QUALIFIED` with
the qualification of the checkpoint that accepted it; r2, **Revisions from c042**, b-F08):

- `func_001a40bc` (`scene_09_init.cpp`, c036/c037-r2): the output-shaping `static inline init_phases` helper
  (written in place it gives MISMATCH `0x304`/`0x2fc`).
- `func_001a0250` (`scene_07_init.cpp`, c041): the inline member `ExamScene::set_stage` is output-shaping (direct
  stores or a static helper schedule the `secondary_selection` load earlier).
- `func_001b8c14` (`scene_15_init.cpp`, c041): direct member spelling and the `enable_control_reset` wrapper (a
  `this` alias or an inlined static helper swaps `r6`/`r7` in the colour loop).
- `func_001de2c0` (`question_prompt_header_init.c`, c041): the tens digit comes from the static out-parameter
  helper `extract_tens_digit` (author's `__inline` dropped), and the kanji digit table is struct-copied to a local.
- `func_001616f8` (`scene_12_init.cpp`, c041): `static inline` `init_layer`/`set_state` helpers (the `screen =
  this` alias is not output-shaping).
- `func_001bc5ac` (`scene_16_init.cpp`, c041): `static inline` layer helpers.
- `func_00179ad8` (`question_choice_text_controller.c`) and `func_001ddfb4`
  (`question_handwriting_toggle_answer_view.c`), c041: page/item lookups in static helpers (old shape), and for
  `func_001ddfb4` a `set_pair` wrapper.

## Explicit Dispatch / Callback Tables (`docs/rulings/2026-10-25-explicit-dispatch-tables.md`)

- **Reopened unchanged R1 function `func_0015f890`** (`src/models/func_0015f890/func_0015f890.cpp`): installs the
  explicit typed dispatch table `data_00223508` into `ItemPage::vtable` (`include/game/item_pages.h`), whose typed
  `destroy` slot is consumed by `func_00172f50`. Requires a `QUALIFIED` row; historical class spelling remains
  `[INFERENCE]`.
- **No new, moved or revised unit** defines, installs or calls through an explicit table. The parameters hook is a
  C++ class with pure virtual slots called through its vtable pointer (`ldr r3, [r0]`; `ldr r3, [r3, #slot]`;
  `blx r3`); no unit writes, types or emits a table for it (no constructor or key function is defined, so no vtable
  is emitted). The loader members call the genuine virtuals `GetFileAddressImpl` (`+0x10`) and
  `SoundMemoryAllocatable::Alloc` (`+0x08`) of the upstream classes. The removed `SoundArchiveAddonVTable`,
  `ArchiveProviderVTable` and `SoundLookupVTable` were the C stand-ins of these.

## Documented ARMCC Compiler Extensions (`docs/rulings/2026-10-17-armcc-extensions.md`)

Checked by grepping every new, moved, revised and reopened source for the extension keywords.

- **Reopened unchanged R1 callers** (each requires a `QUALIFIED` row): direct `__forceinline` in `func_001b8908`,
  `func_001bdc7c`, `func_001c09e8`, `func_001e52a8` and `func_001b8424`; `__schedule_barrier()` in `func_00214d18`
  (output-shaping, as recorded in c035 through c041). The `7` R1 callers added by c041 use none.
- **None in this checkpoint's own functions.** The accepted `snd_func_00143f04.c` used `static __forceinline
  align_word`; its replacement is the upstream body (no extension). The `inline` member definitions listed under
  **Qualifications** are standard C++.

## Linker & Literal Model Uses (`armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`)

- **Moved functions with rows**, all identical to their accepted units' rows: `1` `branchnop` at offset `4` in each
  of `SoundArchive::GetSoundType` (`func_00131920` → `0x00131928`), `GetItemPrefetchFileId` (`func_00131948` →
  `0x00131950`), `detail_GetWaveArchiveIdTable` (`func_00140ec4` → `0x00140ecc`), `detail_GetFileCount`
  (`func_0014a35c` → `0x0014a364`), `GetPlayerCount` (`func_0014a378` → `0x0014a380`) and `GetWaveArchiveCount`
  (`func_001f2b90` → `0x001f2b98`): each loads `m_pFileReader` and falls into the next function, the
  `SoundArchiveFileReader` member of the same name; `1` `branchnop` at offset `76` in
  `PlayerHeapDataManager::Initialize` (`func_001d4124`, the tail call to `SetSoundArchive` `0x001d4174`); and `2`
  non-R1 `inline_nop` rows in `func_001d1c10` (offsets `60`, `112`, bound callee `0x00125b54`).
- **All other new, moved and revised functions:** `0` rewrites, `0` literal rebindings.
- **Whole-ledger model uses unchanged:** the build and the Seq 36 receipt have identical rewrite rows for all
  `330` functions with rewrites (`216` `branchnop` rows), `63` R1 callers, `51` removed-helper records, `22` U1
  removals with their own-unwind companions (`22` section rewrites), `1` L1 function and `1` literal rebinding
  (`descriptors_question_prompts.cpp`). No model transition, so no `model_reviews` rows.

## Caller-Contract Audit (`tools/argcheck.py`)

- Whole-ledger argcheck on the composed ledger (flock'd) exits `2` solely for inherited outside-scope findings:
  `58` flagged functions / `100` issue records / `590` notes (`3,203` functions, `857` unchecked). Its issue rows
  (kind, registers, sites) are identical row for row to the c041 packager's run on the Seq 35 ledger (`58` / `100` /
  `640`, `3,191` functions), and its note rows differ only as below; Seq 36 (c040-r4, moves and names only) changes
  no row, and the run is identical row for row to the packager's r2 run on this ledger (r3 changes no C
  declaration). The r2 run on the c045-composed ledger (`59` / `102` / `593`, `3,237` functions) differed only by
  c045's own rows, gone with its revert.
- **No function of this checkpoint's own `133` (new, moved, revised) has an issue row or a note. No reopened R1
  caller has an issue row**; `11` of them keep `18` inherited `declared_inputs_not_observed` (`r0`) note records,
  identical to the Seq 35 run: `func_00112628`, `func_00112b5c`, `func_001a00f8`, `func_001a3ee0`, `func_001a8048`,
  `func_001ab680`, `func_001b8424`, `func_001b8908`, `func_001bbfc4`, `func_001dfcb0`, `func_001e6df8`. They are
  the tool's local-window false positives on unchanged callers: the sole callers forward or tail-call with `r0`
  live (e.g. `b 0x001a8048` at `0x001a77f8`, `b 0x001dfcb0` at `0x001debec`; c042 reviews a-F06/b-F07).
- Compared with the Seq 35 run this run has `50` fewer note records (`31` distinct function/kind/register
  rows), all removals with the retired C declarations: functions now moved to C++ (unparsed by the tool, so
  `unchecked`) and the C prototypes of the native `FileInfo::GetFileLocationType` (`0x001441d4`) and
  `SoundInfo::GetSoundType` (`0x001833ec`) that the removed `game/archive.h` views declared. No note is added.
- C++ units are not parsed by the tool; their contracts are the upstream declarations (or the retail ones listed
  under **Headers**), with every original call site of a credited member re-read for the names evidence above.
  The retyped C/C++ boundaries: `func_0010a704` (C) still calls `func_00192ec8` with the unchanged `RegionHeapOwner`
  allocator view; `func_0016a888` takes native pointers in the same registers as before (no accepted caller);
  `PlayerHeapDataManager::Initialize` and `SetSoundArchive` keep the registers of the replaced C prototypes (`r0` =
  the object, `r1` = the archive; `Initialize` passes `r1` on unchanged to `SetSoundArchive`, whose body stores it at
  `+4`, `m_pSoundArchive`).

## Interface Notes and Qualifications for Reviewers

- **Same-TU inline helpers (qualification; ill-formed NDR).** `21` units define header-declared members as `inline`
  out-of-class definitions because the original inlined them into the credited function. Packager probes (the
  same unit with `inline` removed, `scratch/pk/c042/inline-probes.txt`, private) show the spelling is output-shaping
  in every case: either the helper is then emitted out of line and called, and no such function exists in the image
  (the match fails on the unresolved symbol: `LoadWaveArchive` in the `LoadWaveArchiveImpl` unit, `LoadFile` in
  `LoadImpl`, `GetWaveSoundDataReferenceTable`, `Get{Sound,Bank,Group}InfoReferenceTable`, `GetBankIdTable`,
  `StringBlockBody::GetSection`, the six `*Info::GetStringId`), or the helper is a credited function of another
  unit and the unit would emit a second strong definition beside it (`BankFileReader::Initialize` `0x0015276c`,
  `SoundArchiveFileReader::ReadFileInfo` `0x00140e14`, `SoundArchive::detail_ReadFileInfo` `0x00138edc`,
  `FileInfo::GetFileLocationType` `0x001441d4`, `InfoBlockBody::Get{File,WaveArchive,Player,SoundGroup}InfoReferenceTable`
  `0x0014c298`/`0x001f22ac`/`0x0014c2b0`/`0x0014417c`, `InfoBlockBody::Get{Sound,Bank,WaveArchive,SoundGroup,Group,Player}Info`
  `0x0018341c`/`0x001409cc`/`0x00144140`/`0x00182760`/`0x001f2030`/`0x0014c25c`, and
  `WaveSoundData::GetNoteInfoReferenceTable` `0x001f22b8`); `ReadSoundArchivePlayerInfo`'s file-local
  `ReadPlayerInfoField` MISMATCHes without it. Every copy is token-identical to the other copies and to the
  credited definition (packager check). A member defined `inline` in one translation unit and non-inline in another
  (or declared non-inline in the header) is ill-formed, no diagnostic required, under ISO C++ [dcl.fct.spec]; this
  follows the accepted `lyt` precedent (claude-c037-b F03: `Pane::GetMaterial` inline in `lyt_Pane__Animate`/
  `FindMaterialByName`/`UnbindAnimation`, strong in `lyt_Pane__GetMaterial`; `Layout::UnbindAnimation`, QUALIFIED
  in c007) and the c037-r2 `GetFileBlockOffset`/`GetInfoBlockOffset` rows. Units:
  `snd_BankFileReader__BankFileReader.cpp`, `snd_SoundArchiveLoader__LoadWaveArchiveImpl.cpp`, `snd_SoundArchiveLoader__LoadImpl.cpp`, `snd_SoundArchiveFileReader__ReadGroupInfo.cpp`, `snd_WaveSoundFile__InfoBlockBody_GetWaveSoundData.cpp`, `snd_WaveSoundFile__WaveSoundData_GetNoteInfo.cpp`, `snd_SoundArchiveFile__InfoBlockBody_GetItemPrefetchFileId.cpp`, `snd_SoundArchiveFile__InfoBlockBody_GetBankInfo.cpp`, `snd_SoundArchiveFile__SequenceSoundInfo_GetBankIds.cpp`, `snd_SoundArchiveFile__InfoBlockBody_GetFileInfo.cpp`, `snd_SoundArchiveFile__InfoBlockBody_GetWaveArchiveInfo.cpp`, `snd_SoundArchiveFile__FileInfo_GetExternalFileInfo.cpp`, `snd_SoundArchiveFile__FileInfo_GetInternalFileInfo.cpp`, `snd_SoundArchiveFileReader__ReadSoundArchivePlayerInfo.cpp`, `snd_SoundArchiveFile__InfoBlockBody_GetPlayerInfo.cpp`, `snd_SoundArchive__detail_OpenFileStream.cpp`, `snd_SoundArchiveFile__InfoBlockBody_GetSoundGroupInfo.cpp`, `snd_SoundArchiveFile__InfoBlockBody_GetSoundInfo.cpp`, `snd_SoundArchiveFile__InfoBlockBody_GetGroupInfo.cpp`, `snd_SoundArchiveFile__InfoBlockBody_GetItemStringId.cpp`, `snd_SoundArchiveFile__StringBlockBody_GetString.cpp`.
- **Same-TU non-inline grouping (not ill-formed).** `LoadBank` and `detail_LoadWaveArchiveByBankFile` share
  `snd_SoundArchiveLoader__LoadWaveArchiveImpl.cpp` with the non-inline `LoadWaveArchiveImpl` (`0x001311c4`), and
  `LoadSoundGroup` shares `snd_SoundArchiveLoader__LoadSequenceSound.cpp` with `LoadSequenceSound` (`0x00125460`),
  because the original inlines those members into them; with an `inline` copy in separate units the code differed
  (claude-snd probes).
- **Parameters hook (`internal::SoundArchiveParametersHook`, `include/nw/snd/snd_SoundArchive.h`; qualification).**
  The pinned commit has no such class and no public upstream file names it. Class, member and `m_pParametersHook`
  names are `[INFERENCE]` (stated in the header). Slots with an original caller through `SoundArchive+0x08`:
  `+0x0c` `GetItemLabel` (`0x0016a938`), `+0x14` `GetSoundType` by label (inlined in `0x001d0614`), `+0x18`..`+0x34`
  and `+0x3c`..`+0x48` (each `SoundArchive` `Read*`/`detail_Read*` member). Slots no recovered code calls through
  it: `+0x00`/`+0x04` (taken as the virtual destructor pair), `+0x08`, `+0x10` and `+0x38`; their signatures are
  chosen by analogy and marked `[INFERENCE]`, and no emitted hook vtable exists to evidence them. For `+0x08` the
  analogy is cited in the header (r2, a-F09): the sibling object at `SoundArchivePlayer+0x114` has the same vptr /
  `+4` enabled-byte shape, and in `0x001d0614` its slot `+0x08` is called with the label that `GetItemLabel`
  returned (`bl 0x0016a938` at `0x001d065c`, `r1 = r6` at `0x001d0690`) and its result tested for zero
  (`0x001d06a0`-`0x001d06b0`), which supports `IsTargetItemImpl(const char*)`; `+0x10` could equally be a
  label-to-id slot (upstream `SoundArchive` orders `GetItemLabel`, `GetItemId`, `GetItemFileId`). All slots are
  pure virtual. The `SoundArchivePlayer+0x114` object itself is not modelled.
- **Output-shaping spellings (qualification; each noted in its unit).** `WaveSoundFileReader::ReadWaveSoundInfo`
  keeps the accepted C provider's jump layout under its selected profile `sdk`: both if/else orders MISMATCH under
  `sdk` (reviewer b, first difference `+0x78`), and also under `game` and `middleware` (packager probes);
  `ReadSoundArchivePlayerInfo` copies every field through one version-gated helper; the bank and wave-sound
  `IsValidFileHeader` test the version as one unsigned range (each of the three units' notices says so; r3 adds the
  sentence to `func_00185a88`'s, a-F03: upstream's two tests MISMATCH there under `middleware`, `game` and `sdk`,
  reviewer a and packager probes); `GetItemPrefetchFileId` and `GetStreamSoundExtension`
  read through a named local or compare `typeId` directly; `Util::BitFlag::GetValue` restates `GetTrueCount` through
  a file-local `CountTrueBits` (the header form MISMATCHes at `+0x5` under `middleware`, reviewer b) and, r2, reads
  the value with the upstream expression `*reinterpret_cast<const nw::ut::ResU32*>(ut::AddOffsetToPtr(this, count *
  sizeof(nw::ut::ResU32)))` (the c042 `(&bitFlag)[count]` respelling was not required; notice updated);
  `ReadGroupInfo` inlines `ReadFileInfo`. r2 also writes `ReadStreamSoundInfo2`'s loop flag as
  `info->isLoop = (Util::DevideBy8bit(extension->streamTypeInfo, 1) == 1);`, the form of
  `LegacyStreamSoundInfo::IsLoop` (a-F11; MATCH `0xbc`).
- **Retail differences from the pinned upstream bodies** (each in its unit's dated notice, all evidenced by the
  matched bytes): `WaveSoundFile::FileHeader::GetInfoBlock` uses block type `0x6800` (the pin has `0x7000`); the
  `BankFileReader` constructor and `Initialize` set the validity byte; `GetWaveIdTable` returns `NULL` for an unread
  file; `detail_OpenFileStream`/`OpenExtStream` take the retail cache-buffer parameters; the default-envelope
  objects are shared statics (upstream: file-local constants); `Util::IsLoadedWaveArchive` (r2) has two leading out
  parameters and an `int` status (`-2` no wave id table or no first wave id, `1` empty table, `-1` wave archive not
  loaded, `2` an individual wave not loaded, `0` loaded) and tests the table pointer and the empty table before
  `GetWaveId(0)`.
- **`0x001f22b8` is probably misnamed (inherited, unchanged).** It is bound on main to
  `WaveSoundFile::WaveSoundData::GetNoteInfoReferenceTable`; its only caller is `SoundArchiveFileReader::
  ReadStreamSoundInfo` (`0x001f2bac`) and it reads the reference offset at `+0x14`, which is `StreamSoundInfo`'s
  `toSendValue` (or the same instructions of a folded identical function). The inline `GetNoteInfoReferenceTable`
  copy of the `WaveSoundData::GetNoteInfo` unit is token-identical to the credited one, so the binding does not
  change any byte; renaming it is left to the owner of `ReadStreamSoundInfo`.
- **`func_001d1c10` (NoteOn) declares `notes[1]` and indexes past it (struct hack, new here).** The accepted `.c`
  unit declared the C99 flexible array member `notes[]`, which C++ lacks; the `.c` → `.cpp` move introduced the
  one-element declaration (c042 called it inherited; a-F12). Layout and bytes are unchanged, and the unit comment
  says so. Otherwise this checkpoint changes only its archive availability test.
- **`func_00144088` keeps its C-view definition under c043-r3's native name (qualification).** c043-r3 bound
  `0x00144088` to `SoundArchivePlayer::GetRequiredStreamBufferSize(const SoundArchive*)` (upstream fingerprint)
  while the accepted provider defines `extern "C" func_00144088(const SoundRuntime *, const nw::snd::SoundArchive *)`
  over a never-dereferenced forward-declared `SoundRuntime`. This checkpoint revises the body only to call the native
  `SoundArchive::ReadSoundArchivePlayerInfo`. The upstream body (`DATA_BLOCK_SIZE_MAX * DEFAULT_STREAM_BLOCK_COUNT *
  streamChannelMax`, `0xa000 *` the `+0x10` field) was tried as a native unit and does not compile: the include
  closure of `nw/snd/snd_SoundArchivePlayer.h` fails in `snd_HardwareManager.h` (`NN_SND_VOICE_NUM`, `AuxBusData`,
  `AuxCallback` undefined), `snd_Task.h` (`LightEvent`) and incomplete types in `snd_Channel.h`,
  `snd_BasicSoundPlayer.h`, `snd_SoundThread.h` and `snd_StreamTrack.h` (packager probe); no accepted unit includes
  that header. Adoption is left to the `SoundArchivePlayer` header work. No credited object references the native
  name (alias scan), so the binding does not change any byte.
- **`func_0016a888` has two models (qualification, r3; a-F01, b-F09).** `[INFERENCE]` it is the retail wave-sound
  `Util::IsLoadedWaveArchive(wsdFile, index, arc, mgr)`: `WaveSound::DataLoadTask::Execute` `0x001d5694` calls it
  at `0x001d5720`/`0x001d575c` where upstream `snd_WaveSound.cpp:177` calls the member, and `0x001d03b0` at
  `0x001d0530` (all three callers uncredited). `nw/snd/snd_Util.h` now declares that member with the retail
  `const void*` result, while the credited definition stays the C-linkage `func_0016a888(const void*, unsigned, const
  nw::snd::SoundArchive*, const nw::snd::internal::SoundArchiveLoader*)` declared in `game/sound_loader.h` (native
  parameter types; pointers pass as the member's references do). The member is not defined natively: that would add
  a `names.json` key and an upstream-derived body whose retail result differs; no unit calls or defines it, so no
  object or binding changes.
- **`SoundPreparationParameters` is a project-named stand-in record for a library internal (qualification, r3;
  a-F02, b-F01).** `func_001d860c` (`[INFERENCE]` the retail `SequenceSound::LoadInfo` constructor) initialises a
  file-local `SoundPreparationParameters` record through an address-named `extern "C"` function; the record type,
  its fields and the opaque `SoundWaveInfo` tag are project spellings, and nothing in `config/names.json` binds them.
  The native class cannot be spelled here: `nw/snd/snd_SequenceSound.h` does not compile in this project, a nested
  `LoadInfo` needs its enclosing class, and the retail record differs from the pinned aggregate (both reviewers'
  and the packager's probes; **Other inherited C views left in place**).

## Preserved `ORIGINAL BUG:` Comments

- `src/nw4c/snd_Util__IsLoadedWaveArchive.cpp` (`func_0016a708`, r2): one label. Every loop iteration tests the
  first table entry's wave (`ldr r1, [r4, #4]` with `r4` fixed, loop `0x0016a7d8`-`0x0016a808`), so a bank whose
  first wave is loaded is reported as loaded although another of its waves in an individually loaded archive is
  not; the behaviour is upstream's own (`snd_Util.cpp:656-689`), and the comment now says "as upstream". It is
  reachable from both callers whenever a bank's wave archive is individually loaded and its table has two or more
  entries. c042's second label (the unchecked `ReadWaveArchiveInfo`, `bl 0x00183eb0` at `0x0016a798`, `r0`
  overwritten at `0x0016a79c`) is withdrawn and replaced by a plain comment: upstream only asserts the result
  (`NW_ASSERTMSG`, empty in this build); a failed file-reader read writes nothing, so `warcInfo` keeps its
  constructor defaults; and `[INFERENCE]` both callers pass the archive through which `mgr` has just resolved the
  same id (`detail_GetFileAddressByItemId`, whose own read falls back to `INVALID_ID`), so the failure is not
  expected there. Upstream's `SequenceSound::DataLoadTask::Execute` (`snd_SequenceSound.cpp:520`) calls it at the
  same site.
- `src/nw4c/snd_BankFileReader__BankFileReader.cpp` (`func_00185a88`) and `…__Initialize.cpp` (`func_0015276c`): a
  missing info block yields an invalid body pointer (`add r0, r0, #8` after `GetInfoBlock` without a test,
  `0x00185ad4`/`0x001527ac`), as upstream.
- `src/nw4c/snd_SoundArchiveFile__SequenceSoundInfo_IsReleasePriorityFix.cpp`: the absent-option default is the
  channel-priority default (64), which converts to `true` (upstream line 702).
- `src/nw4c/snd_WaveSoundFileReader__ReadWaveSoundInfo.cpp` (`func_001f2700`): an out-of-range index makes
  `GetWaveSoundData` yield a null reference that is used unchecked, as upstream.
- `src/checkpoint10/func_0016a888.cpp` (revised): the inherited (c010-r6) label on the ignored `ReadNoteInfo` result
  is withdrawn (r3, a-F05) and replaced by a plain comment, for the reason given for `func_0016a708` above: upstream
  only asserts the result (`NW_ASSERT`, `snd_Util.cpp:696`, empty in this build); `ReadNoteInfo` fails only when
  note 0's wave-id index lies outside the file's own wave-id table; and `[INFERENCE]` both calling functions pass the
  wave sound's own index in the file they have just loaded (upstream `snd_WaveSound.cpp:177`), so the failure is not
  expected there.

## Packager Decisions

- **Eight extra moves (`117` instead of claude-snd's `109`).** `compose_units` forbids listing an accepted, unmoved
  source as a candidate unit, and keeps an unmoved unit's accepted profile. So:
  `snd_SoundArchiveLoader__b94b2919de9e.cpp` → `snd_SoundArchiveLoader__LoadWaveArchiveImpl.cpp` (gains `LoadBank`
  and `detail_LoadWaveArchiveByBankFile`) and `snd_SoundArchiveLoader__2d4f33d2d29a.cpp` →
  `snd_SoundArchiveLoader__LoadSequenceSound.cpp` (gains `LoadSoundGroup`), each with a move of its accepted
  function; the two initializer units `collect-r2/func_00210900.cpp`/`func_0021443c.cpp` →
  `src/nw4c/snd_BankFile__DEFAULT_ADSHR_CURVE.cpp`/`snd_WaveSoundFile__DEFAULT_ADSHR_CURVE.cpp` so that their
  `game` → `middleware` profile change takes effect (their initializer names follow the file names, renamed in
  `names.json`); the two `.c` → `.cpp` rewrites; and, in the rebase onto Seq 35, `PlayerHeapDataManager::Initialize`
  (`func_001d4124`, previously revised in place) and `SoundArchiveLoader::SetSoundArchive` (`func_001d4174`), defined
  natively under their existing names (author PackSnd) so that neither the revised unit nor the `Finalize` reference
  keeps a native name on a C provider.
- **`SoundDataManager::GetRequiredMemSize`** adopted under c043-r3's name (above); the unit is the upstream body,
  author PackSnd.
- **`func_0016a708`** (r2) is the native `Util::IsLoadedWaveArchive` over `LoadItemInfo` (F01; the c042 shadow
  `WaveArchiveLoadOut` and the address name are gone); it calls the upstream inline `WaveArchiveFileReader::IsLoaded`
  instead of a file-local copy of it (c042; still MATCHes), the second retail inline of `IsLoaded` recorded in c037-r2.
  Its file name follows the `snd_<Class>__<Member>.cpp` convention of the family (`git mv` from
  `src/nw4c/snd/snd_bank_load_wave_archive.cpp`; a new function, so no move row).
- **Names evidence** rewritten with `[INFERENCE]`, identity basis and original references (above).
- Normalized two notice dates (`2026-12-08` → `2026-12-07`) and stripped trailing whitespace (lines carried over
  into the renamed `snd_SoundArchiveLoader__LoadWaveArchiveImpl.cpp`).

## Targets Not Packaged

- `SoundArchiveLoader::LoadData` (`0x00192ec8`) MATCHes but stays out: its only accepted caller, the C
  `func_0010a704`, passes the `RegionHeapOwner` view as the allocator; retargeting needs the native `SoundHeap` lane
  or a cast between a C view and a native type. Its `LoadStreamSoundPrefetch` and `PostProcessForLoadedGroupFile`
  names are not added.
- Near misses: `WaveSoundInfo::GetPitch` (`0x001f1af4`), `NoteInfo::GetPitch` (`0x001390d8`) and
  `VelocityRegion::GetPitch` (`0x001f4634`) are about 19-22 rows off (the inline `GetValueF32` differs);
  `0x00143710` needs lane 1d (`SoundDataManager`); `SoundArchiveFileReader::ReadStreamSoundInfo` (`0x001f2bac`)
  was not attempted.

## Coordination

- c043-r3 (Seq 34) and c041 (Seq 35): rebased onto; nothing of the reverted c043-r1 stage is carried; names applied on
  the main-HEAD file (no shared key or address; c043-r3's upstream names win at `0x00143f04`, `0x00144088` and
  `0x001d4124`; c043-r3's `RomSoundArchive::OpenExtStream` key is corrected, a-F03). c043-r3's `SoundDataManager`
  constructor unit includes two of the modified headers (`snd_SoundArchive.h`, `snd_Util.h`) and re-MATCHes.
- c040-r4 (Seq 36, finalized at `d94a6b4d5`): rebased onto. It shares no function, source, path, name key or name
  address with this checkpoint and changes no header; its one header-affected unit (`menu_item_get_table2_entry.c`,
  through `game/archive.h` and `game/item_text.h`) re-MATCHes at the path it moved it to. None of the six c040-r3
  names that r4 dropped (`0x0020e32c`, `0x0019dd28`, `0x00216130`, `0x00193620`, `0x00194d58`, `0x001950ec`) is used
  by any unit, header, name or document of this checkpoint. `c040-names-rehome-r3` (stage `524597c38`) failed review
  and was reverted at `47c2d6593`.
- `c042-snd-native-family-r2` (stage `23e5bc821` on Seq 36, prepare recorded at `8eb2d77a9`): reviewer b FAIL (F01),
  reviewer a PASS_WITH_QUALIFICATIONS (reviews at `18aa0e006`), reverted at `c57d0ba50`; this commit re-applies it with
  the fixes (**Revisions from c042-r2**).
- `c045-astra-wave` was reverted on main (`f805c332c`) after r2 was first packaged on it; it is not composed. Its
  candidate touched no function, source, path or name of this checkpoint; a later c045 re-composes over it.
- V21Sweep #7 (`LinkListImpl`) shares no unit or header with this checkpoint. Whichever lands second re-MATCHes
  `snd_SoundArchivePlayer_SequenceNoteOnCallback_NoteOn.cpp` (`sound_runtime.h`, `object_manager.h`) and
  `audio_manager_loader_thread.c` (`region_heap.h`).

## Revisions from c042

Both blind reviews of `c042-snd-native-family` failed (`accept/c042-snd-native-family/reviews/claude-c042-a.json`,
`…-b.json`); the stage was reverted at `c360f9cb3`. r2 re-applied the commit (`314dcdc22`) with these changes; it was
packaged on main `58850a81f`, rebased onto `67040b2c8` and landed as `23e5bc821` on Seq 36. Totals of new, moved and
revised functions are unchanged (`12` / `117` / `4`; `63` R1 callers).

| Finding | Change in r2 |
| --- | --- |
| **a-F01 / b-F01** (blocker / major): `func_0016a708` typed its out record by the shadow `WaveArchiveLoadOut`, and was called game-side code | Rewritten as native `nw::snd::internal::Util::IsLoadedWaveArchive(LoadItemInfo*, bool*, const void* bankFile, const SoundArchive&, const SoundArchiveLoader&)` in `src/nw4c/snd_Util__IsLoadedWaveArchive.cpp` (`git mv` of the c042 file): the out record is the native `LoadItemInfo` (reset with `*loadedWarc = LoadItemInfo();`), the body follows upstream `snd_Util.cpp:656` (`isReadWarcInfo` and its `NW_ASSERTMSG` kept), and the unit carries the SPDX / pinned-commit / "Modified 2026-12-08" notice listing the retail differences (two out parameters, `int` status codes, NULL-table and empty-table tests). `snd_Util.h` declares the retail overload instead of the pinned bank-file one (dated notice line). MATCH `0x128`/`0x128` under `middleware` only (`game`/`sdk` MISMATCH). Upstream mangled name bound at `0x0016a708` with its three call sites. `ORIGINAL BUG:` labels re-checked: the loop label is exact and reachable (kept, now "as upstream"); the unchecked-read label is withdrawn (upstream only asserts; `[INFERENCE]` not expected to fail at either call site; **Preserved `ORIGINAL BUG:` Comments**). The "game-side, no upstream" statements are removed (**New functions**, **Notices**) |
| **a-F02 / b-F04**: names evidence said the retail `OpenExtStreamImpl`/`detail_OpenFileStream` signatures are declared upstream | Evidence now says the member is declared upstream with a different signature and the retail signature is project-declared; the same correction for `BankFileReader::GetWaveIdTable` (pointer return) |
| **a-F03**: c043-r3's key for `0x001f24f8` contradicts the checkpoint's `OpenExtStream` declaration | Re-keyed to `_ZNK2nw3snd15RomSoundArchive13OpenExtStreamEPviPKcS2_ij` (`(void*, int, const char*, void*, int, u32) const`, kind `unmatched_function`) with the stack evidence: `add r1, sp, #0x28` (`0x001f2504`) and `ldm r1, {r6, r7, r8}` (`0x001f250c`) read three stack words; `r8` is compared with `0`/`1`/`2` (`0x001f2568`-`0x001f2578`); `r6`/`r7` are passed on as `r1`/`r2` (`0x001f25ec`/`0x001f25f0`); `OpenExtStreamImpl` copies the same three trailing words (`0x00143e10`/`0x00143e14`). Listed under **`config/names.json`** |
| **a-F04 / b-F03**: `SoundArchive` stopped at `0x110`; the doc said the owner of `+0x110` was unknown | `snd_SoundArchive.h` adds `u32 m_LockStorage[3]` at `+0x110` (retail size `0x11c`, dated notice line), with the constructor / `Initialize` / `RomSoundArchive` evidence in the header comment and the **Headers** width table; all `109` includers re-MATCH (`287` header-affected units in total). The `SoundArchiveAccess` / `func_001469a8` row now says the function is `SoundArchive::Initialize` (named by c043-r3) and that the lock is `SoundArchive`'s own |
| **a-F05**: `W24eSoundLoader` missing from the inherited C-view table | Added with its container `W24eSoundLoadContext` (`SoundArchiveLoader` view; owner's loader base at `+0x0c`) |
| **a-F06 / b-F07(a)**: "no function in the review scope has an issue row or a note" | Restated: no issue row in scope; `11` R1 callers keep `18` inherited `declared_inputs_not_observed` notes, listed (**Caller-Contract Audit**) |
| **b-F07(b)**: outside-scope count included `9` R1 callers | Restated as `130` own + `9` R1 + `148` outside (`174` functions, as b-F07 counted on the Seq 35 ledger; **Headers**) |
| **b-F07(c)**: the `ReadWaveSoundInfo` note gave the `middleware` result, but `sdk` is selected | The note now gives `sdk` (if/else forms MISMATCH at `+0x78`, reviewer b) and the packager's `game`/`middleware` probes |
| **a-F07 / b-F06**: `0x00139174` copies three upstream bodies without citing their file | The notice cites upstream `sources/libraries/snd/snd_SoundArchiveFile.cpp` for `GetItemTypeEnum`, `GetSoundInfoReferenceTable` and `GetSoundInfo`; **Notices** counts updated |
| **a-F08 / b-F05**: `BitFlag::GetValue` respelled the value read without need | Uses the upstream read `*reinterpret_cast<const nw::ut::ResU32*>(ut::AddOffsetToPtr(this, count * sizeof(nw::ut::ResU32)))`; only `CountTrueBits` remains a restatement; notice updated; MATCH `0x7c` |
| **a-F09** (note): cite the `SoundArchivePlayer+0x114` analogue for hook slot `+0x08` | Cited in the header and in **Interface Notes** |
| **a-F11** (note): `ReadStreamSoundInfo2` loop-flag spelling not required | Written as `info->isLoop = (Util::DevideBy8bit(extension->streamTypeInfo, 1) == 1);` (MATCH `0xbc`) |
| **a-F12** (note): NoteOn `notes[1]` was called inherited | Described as introduced by the `.c` → `.cpp` move (struct hack for the C99 flexible array member), in the doc and the unit comment |
| **a-F13** (note): empty preprocessor / `extern "C"` blocks in `game/archive.h`; eight uncredited names of kind `function` | Empty blocks and the orphan comment removed; the eight names (`strncat` included) take kind `unmatched_function`, as does the re-keyed `OpenExtStream` |
| **b-F02**: `func_001d860c` is the retail `SequenceSound::LoadInfo` constructor over project stand-ins | Its manager and sequence/bank records are now the native `SoundDataManager` and `LoadItemInfo` (MATCH under `middleware`); the class `SoundPreparationParameters` and the opaque `SoundWaveInfo` stay project stand-ins because `snd_SequenceSound.h` does not compile here, and are listed in the inherited C-view table; C1/C2 names re-keyed with new evidence |
| **b-F08**: inherited R1 output-shaping qualifications not restated | Listed after the R1 table (`func_001a40bc`, `func_001a0250`, `func_001b8c14`, `func_001de2c0`, `func_001616f8`, `func_001bc5ac`, `func_00179ad8`, `func_001ddfb4`) |
| **a-F10, b-F09..b-F16** (notes) | No change required. b-F15's `82` upstream-derived units are now `83` (`snd_Util.cpp`); b-F10's names delta is now `+124` / `-8` on the main-HEAD file; b-F16's `func_0016a708` labels are revised as above |

Other r2 changes: the r2 base was main `67040b2c8` with the staged c040-r4 composed (r2 was first packaged on main
`58850a81f` with the staged c045 composed; c045 has since been reverted); the candidate file and this document
carried the `-r2` suffix
(`config/candidates/c042-snd-native-family-r2.json`, same `126` units and `117` moves, the `func_0016a708` unit
path changed); the `func_0016a888` row records it as the retail wave-sound `IsLoadedWaveArchive` overload; the
inherited C-view table adds the `LoadItemInfo` default-constructor C provider (`WordPair` view, `func_0014d288`).

## Revisions from c042-r2

Reviewer `claude-c042r2-b` failed `c042-snd-native-family-r2` on F01 and reviewer `claude-c042r2-a` passed it with
qualifications (`scratch/review/c042-snd-native-family-r2/claude-c042r2-{a,b}/review.json`, recorded at `18aa0e006`);
the stage was reverted at `c57d0ba50`. r3 re-applies it (`23e5bc821`) on Seq 36 with these changes. Totals of new,
moved and revised functions, bytes and R1 callers are unchanged (`12` / `117` / `4`; `63` R1 callers); the names
delta is now `+122` / `-8`.

| Finding | Change in r3 |
| --- | --- |
| **b-F01** (blocker) / **a-F02** (minor): two `names.json` keys bind the project class `SoundPreparationParameters` to the NintendoWare constructor `0x001d860c` (`SequenceSound::LoadInfo`) | Both keys dropped. `func_001d860c` is defined as `extern "C" SoundPreparationParameters *func_001d860c(SoundPreparationParameters *params, arc, mgr, seq, banks, wave_info)` over the same native parameter types, returning the record as the constructor returns `this` (reviewer b's probe form; MATCH `0x2c` under `middleware`, MISMATCH under `game`/`sdk`). The record stays the listed project stand-in, now with no `names.json` identity, and is stated as a qualification (**Revised existing units**, **Other inherited C views**, **`config/names.json`**, **Interface Notes**) |
| **b-F02** (minor): six remaining C views of SoundArchive-family objects undisclosed | Listed with their native names and providers in **Other inherited C views left in place** (`SoundFileProvider`/`0x0016a92c`, `SoundArchiveHeader`/`0x00147054`, `SoundContainerFile`/`0x0014766c`, `0x001476ac`, `SoundArchiveLoaderW9J`/`0x00143b28`, `FileSoundController001d40a8`/`0x001d40a8` with the C callees `0x001d0164`, `0x001d017c`, `0x001d4850`, and `SoundResourceFactory`/`0x001f2614`); the "now name only the native classes" sentence points to them. Not retired: each is a separate native rewrite with its own moves |
| **b-F03** (minor): base text said c040-r4 was staged, not finalized | Base and **Coordination** restated as Seq 36 (`d94a6b4d5`); the gates compose `config/matches.json` (Seq 36) plus this candidate, as `prepare` does |
| **b-F08** (note): `GetRegionParameter` formed a one-past-the-member pointer | Written as `ut::AddOffsetToPtr(&optionParameter, sizeof(Util::BitFlag))` (the reviewer's probe; MATCH `0x18` under `middleware`, also under `game`/`sdk`) |
| **b-F09** (note) / **a-F01** (minor): `snd_Util.h` kept the upstream `bool` declaration of the wave-sound overload whose retail form `0x0016a888` returns a pointer; one retail function, two models | `snd_Util.h` declares it with the retail `const void*` result (dated notice line, `[INFERENCE]` comment); `0x0016a888` keeps its C-linkage address name, with an `[INFERENCE]` comment naming the member, and the two models are listed as a qualification (**Interface Notes**). Not defined natively: no unit calls or defines the member |
| **a-F03** (minor): `func_00185a88`'s notice did not say its single unsigned range test is output-shaping | The notice now says so, as its two sibling units' do (upstream's two tests MISMATCH under `middleware`, `game` and `sdk`; packager probe reproduces reviewer a's) |
| **a-F04** (note): `SoundFileProvider` survives in `src/wave8/func_0016a92c.cpp`, while the stand-in row called it removed | The row now says it is removed from `func_001d860c`'s unit only, and `SoundFileProvider`/`func_0016a92c` has its own row (with b-F02) |
| **a-F05** (note): `func_0016a888` kept `ORIGINAL BUG:` on an ignored, only-asserted result, against r2's reasoning for `func_0016a708` | Withdrawn and replaced by a plain comment with the same rationale (upstream `NW_ASSERT`; fails only for a note outside its own file's wave-id table; callers pass the wave sound just loaded) (**Preserved `ORIGINAL BUG:` Comments**) |
| **b-F04..b-F07**, **a-F06..a-F09** (notes) | No change required |

Other r3 changes: the candidate file and this document carry the `-r3` suffix
(`config/candidates/c042-snd-native-family-r3.json`, same `126` units and `117` moves; checkpoint name and
description updated).

## Post-review corrections (seq 37 finalize)

Both blind reviews (`claude-c042r3-a`, `claude-c042r3-b`) returned `PASS_WITH_QUALIFICATIONS` with no blocker or major finding. Open items, none with a byte effect:

- **a-F02 (qualification):** 19 of the 122 added `config/names.json` keys are project-chosen names on retail-only `nw::snd` members and data that the pinned upstream does not declare (the `GetItemPrefetchFileId` members, `ReadStreamSoundInfo2`, the `LegacyStreamSoundInfo` getters, `BankFileReader::Initialize`, the two `DEFAULT_ADSHR_CURVE` objects and their siblings). A native member definition needs a symbol to link; each entry's evidence says "retail-only member; project name". Recorded as a qualification of this checkpoint: the seq 36 rule (no project names on library internals) applies where an upstream name exists.
- **b-F01:** the inherited C-views table also misses `SoundArchiveFileReader::SoundArchiveFileReader()` at `0x00149374` (`StreamDecodeState`), `SoundDataManager::GetFileAddressFromTable` at `0x001f1864` (`PointerTableOwner`), `PlayerHeapDataManager::GetFileAddressFromTable` at `0x001f27c0` (`ObjectLookupW19G`), the `MemorySoundArchive::MemoryFileStream` Tell/CanRead/CanSeek/GetSize views (`MemoryInputStream`), and the four `RomSoundArchive::RomFileStream` Read/Seek/Tell/GetSize views (which name `+0x40` four different ways). They are retired with the next sound-library checkpoint.
- **a-F01:** `ORIGINAL BUG:` labels follow two rules: `func_0016a888`'s was withdrawn for an asserted index, while `func_001f2700` keeps one for the same trigger and `func_00185a88` / `func_0015276c` keep theirs for malformed files. One rule is chosen and applied to all four in the next sound-library checkpoint.
- **a-F03:** a native `const void *Util::IsLoadedWaveArchive(...)` for `0x0016a888` matches `0xa4` under `middleware` with one names key, so the disclosed two-model qualification can be removed then too.
- **b notes:** the two `__sti___` initializer entries keep c010's stale "Native spelling" wording; seq 36 did add game names at 12 of the reopened R1 callers (the doc says it touches none); three R1 callers are C functions at addresses that carry native `nw::snd` names from seq 34; `func_00192ec8`'s prototype in `func_0010a704` misnames LoadData's last two parameters. `scene_12_init.cpp` re-matches with both `removed_initializers.c` and `training_initialize_grouped_reset.cpp` as extra sources.
