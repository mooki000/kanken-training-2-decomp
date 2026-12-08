# Known Issues — `c043-nw4c-names`

## Scope & Summary

`c043-nw4c-names` is staged on main `708305bda` (finalized seq 33, `c039-small-wave-names-r2`; the c040 stage
reverted). `c040-names-rehome-r2`, `c041-drift-wave` and `c042-snd-native-family` are in flight; this checkpoint
binds no address or name that any of them binds (see Names not added) and will be rebased onto whichever lands
first. It is composed and gated over `config/matches.json` (seq 33: `3,160` functions / `421,812 B`) plus this
checkpoint's candidates, under the live models **`armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`**.

It adds real upstream names for statically linked NintendoWare (NW4C) library code, taken from the public
NintendoWare4Ctr sources at the pinned commit `15ddb5632db5a6f0d2f46e3827fc78df468684bd` (the commit the accepted
`src/nw4c/` units already cite; the game links NW4C 3.7.5, upstream is 3.7.4), plus seven upstream function bodies
that now MATCH.

- **`7`** brand-new functions, **`+656 B`** (per-function sizes from `config/catalogue.json`), each a native C++
  unit compiled from the upstream body: `4` `nw::lyt`, `1` `nw::io`, `1` `nw::gfx`, `1` `nw::snd`. If finalized
  after seq 33 as prepared, progress would move from `3,160 / 4,545` functions (`69.53%`) and
  `421,812 / 1,120,082 B` (`37.66%`) to **`3,167 / 4,545` (`69.68%`)** and **`422,468 / 1,120,082 B`
  (`37.72%`)**. These are projected candidate totals, not LIVE progress.
- **`config/names.json`: `+433`** entries, `0` renames, `0` removals, `0` kind changes: `390` functions (`277`
  `function` at credited addresses, `6` of them credited here; `113` `unmatched_function`) and `43` data symbols
  (`34` vtables without `kind`, `6` `data`, `3` `rodata`). Every new function name is the **upstream mangled
  name** (as the existing native NW4C names are), so callers and the accepted C views keep their
  `func_XXXXXXXX` spellings; only the seven new units use new names (their own definitions, plus
  `nw::lyt::LoadTexture` `0x001cbc10` called by `ResourceAccessor::LoadTexture`, and the
  `nw::snd::SoundDataManager` vtable stored by its constructor). `173` evidence lines carry `[INFERENCE]`;
  evidence lines average `216.3` UTF-8 bytes (max `300`).
- **No header, existing source, move or profile change.** No `include/` file is modified, so no removed-helper
  (R1) caller is reopened.
- **Projected readability** (`tools/readability_report.py`, LIVE seq 33 -> after this checkpoint; not LIVE):
  semantic names for creditable functions `1,132` -> **`1,521 / 4,545`** (`24.91%` -> `33.47%`); within credited
  matches `949 / 3,160` (`30.03%`) -> `1,227 / 3,167` (`38.74%`); named non-C functions `31` -> `32`; named
  data/BSS addresses `193` -> `236`; units in subsystem folders `2,180 / 3,091` (`70.53%`) -> `2,187 / 3,098`
  (`70.59%`); descriptive filenames `2,256` (`72.99%`) -> `2,263` (`73.05%`).

**Review footprint: `7` function rows** (all new) plus the `433` name entries.

### New functions

| Function | Size | Profile | Source | Name |
| --- | ---: | --- | --- | --- |
| `func_001ce8b8` | 60 B | `game` | `src/nw4c/lyt/lyt_Layout_CreateAnimTransform_buf.cpp` | `nw::lyt::Layout::CreateAnimTransform(const void*, ResourceAccessor*)` |
| `func_001ce998` | 80 B | `game` | `src/nw4c/lyt/lyt_Layout_DeleteAnimTransform.cpp` | `nw::lyt::Layout::DeleteAnimTransform(AnimTransform*)` |
| `func_001cfdb4` | 36 B | `game` | `src/nw4c/lyt/lyt_Material_SetAnimationEnable.cpp` | `nw::lyt::Material::SetAnimationEnable(AnimTransform*, bool)` |
| `func_001cc24c` | 156 B | `game` | `src/nw4c/lyt/lyt_ResourceAccessor_LoadTexture.cpp` | `nw::lyt::ResourceAccessor::LoadTexture(const char*)` |
| `func_0016a380` | 96 B | `middleware` | `src/nw4c/io/io_FileStream_FilePosition_Seek.cpp` | `nw::io::FileStream::FilePosition::Seek(s32, u32)` |
| `func_0012450c` | 164 B | `middleware` | `src/nw4c/gfx/gfx_SceneEnvironment_Reset.cpp` | `nw::gfx::SceneEnvironment::Reset()` |
| `func_0014381c` | 64 B | `middleware` | `src/nw4c/snd_SoundDataManager__SoundDataManager.cpp` | `nw::snd::SoundDataManager::SoundDataManager()` (name already on main) |
| **Total (7)** | **656 B** | | | |

Author of all seven: `nw4c-names`. Each unit carries the repo's GPL-3.0 notice (upstream path, pinned commit,
dated modification line naming what was selected and how it differs from the upstream file).

### Profiles (tested, not assumed)

Every new unit was compiled under all three frozen profiles with the same models:

- `func_001ce8b8`: `game` MATCH, `middleware` MATCH, `sdk` MISMATCH (`+0x20`). `game` like its accepted sibling
  `Layout::CreateAnimTransform(const AnimResource&, ResourceAccessor*)` `0x001ce8f4`, which it calls.
- `func_001ce998`: `game` MATCH, `middleware` MATCH, `sdk` MISMATCH (size `0x58`/`0x50`). `game` like the same
  sibling.
- `func_001cfdb4`: `game`, `middleware` and `sdk` all MATCH. `game` like its accepted neighbours
  `0x001cfd9c` (`Material::AddAnimationLink`, named here) and `0x001cfdac` (`Material::FindAnimationLink`, which
  it calls).
- `func_001cc24c`: `game` MATCH; `middleware` and `sdk` MISMATCH (`+0x0`).
- `func_0016a380`: `middleware` MATCH; `game` MISMATCH (size `0x54`/`0x60`); `sdk` MISMATCH (size `0x64`/`0x60`).
- `func_0012450c`: `middleware` MATCH; `game` MISMATCH (size `0xfc`/`0xa4`); `sdk` MISMATCH (size `0x9c`/`0xa4`).
- `func_0014381c`: `middleware` MATCH; `game` MISMATCH (`+0x1d`); `sdk` MISMATCH (`+0x21`).

## Interface Notes and Qualifications for Reviewers

- **Same-TU inline helpers (qualification, as in the accepted `snd_SoundArchiveFile`/`lyt` native units and
  c037-r2).** Retail inlines same-file members into these callers; the one-definition-per-file units reproduce that
  with `inline` out-of-class definitions of the upstream bodies:
  - `func_0016a380` defines `FileStream::FilePosition::Skip(s32)` inline. Its out-of-line copy is the accepted
    `src/checkpoint10/collect-r2/func_001c5d94.cpp` (`0x001c5d94`), token-identical in body, including its
    `ORIGINAL BUG:` comment (the `u32 + s32` addition wraps before the 64-bit clamp), which is repeated here.
    Defining it inline here and non-inline there is ill-formed, no diagnostic required, under ISO C++
    [dcl.fct.spec]; this follows the accepted precedent cited in `docs/known-issues-c037-snd-native-providers-r2.md`
    (`Pane::GetMaterial`, `GetFileBlockOffset`/`GetInfoBlockOffset`).
  - `func_0012450c` defines the six `SceneEnvironment::Reset*` members (`ResetLightSet`, `ResetAmbientLight`,
    `ResetHemiSphereLight`, `ResetFragmentLights`, `ResetVertexLights`, `ResetFog`, upstream
    `gfx_SceneEnvironment.cpp`) inline; no other unit defines these members, and retail `Reset` has no callees. A 12-byte function storing
    `-1` to the same `+0x9c` field (`m_LightSetIndex`) exists at `0x00116954`, credited as the C view
    `src/nw4c/gfx/gfx_func_00116954.c` (`struct LightList`, caller `func_001074f0`); [INFERENCE] it is the
    out-of-line `ResetLightSet`. That body is too small to pin, so this checkpoint neither names nor changes it.
- **`func_001ce998` (qualification, file-local helpers).** Upstream `DeleteAnimTransform` calls the header template
  `Layout::DeleteObj<T>`, which calls the static `Layout::FreeMemory(void*)` defined in the same upstream file;
  retail inlines `FreeMemory` here. An `inline` out-of-class `Layout::FreeMemory` schedules one move differently
  (MISMATCH), and a non-inline one would emit a second `FreeMemory` beside the named `0x00191aec`. The unit
  therefore restates `DeleteObj<T>` and `FreeMemory` as unnamed-namespace helpers with the upstream bodies
  (`Layout::GetAllocator()->Free(mem)`), called as `lyt::DeleteObj(pAnimTransform)`; internal linkage, so no ODR
  overlap with the header template.
- **New callee and vtable names used by the new units.** `func_001cc24c` calls `nw::lyt::LoadTexture(const void*,
  u32, int)` at `0x001cbc10` (upstream `lyt_Util.cpp:135`; uncredited, `unmatched_function`); the call is
  byte-verified by the MATCH. `func_0014381c` stores `_ZTVN2nw3snd16SoundDataManagerE` + 8 (`0x002244f4`;
  the entry names `0x002244ec`); the MATCH verifies the relocation against that binding.
- **No `ORIGINAL BUG:` site other than the repeated `Skip` comment**, no `[INFERENCE]` in the seven sources (all
  bodies are upstream text), no C view or shadow struct, and no `void *` receiver.

## Explicit Dispatch / Callback Tables (`docs/rulings/2026-10-25-explicit-dispatch-tables.md`)

None. No new unit installs or declares a dispatch table, and no header is touched, so no reopened installer.

## Documented ARMCC Compiler Extensions (`docs/rulings/2026-10-17-armcc-extensions.md`)

None. The seven units use no `__forceinline`, `__inline`, `__attribute__((used))`, `__current_pc`, `__svc` or
CP15 intrinsic, directly or through an included header's inlined function (the `NW_FORCE_INLINE` functions in
`include/nw/gfx/gfx_AnimObject.h` and `gfx_CommandUtil.h` are not reached). No unchanged unit is reopened.

## Linker & Literal Model Uses (`armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`)

All seven MATCH with no linker rewrite (`linker_rewrites` empty), no removed callee and no literal rebinding.

## `config/names.json` (`+433`; `0` renames, removals or kind changes)

Format and conventions follow the accepted native NW4C names: the key is the upstream mangled name (Itanium ABI,
as ARMCC emits it; non-obvious manglings were taken from ARMCC probes of the repo headers), `kind` is `function` at
addresses credited in the composed ledger and `unmatched_function` elsewhere (vtables carry no `kind`, as on
main), and each evidence line starts with the upstream `path:line` of the definition (`NW4C 15ddb56 <lib>/<file>:<line>`)
followed by the binary facts that pin the identity. Each address and each name appears once; no new name collides
(also case-insensitively) with an existing name, and no new name sits at an already-named address.

Identity basis per function name (the last column of the tables below):

- **fingerprint** (`89`): the function compiled from the pinned upstream file (repo ARMCC, `game`/`middleware`
  profile, repo headers or the upstream headers) has a unique relocation-masked byte image of the catalogue size
  at this address (high confidence unless the evidence says medium).
- **vtable slot** (`162`): the address is a slot of an original vtable whose vptr is stored by an identified
  constructor/destructor, and the slot index equals that member's slot in the vtable compiled from upstream; the
  `35` marked `[INFERENCE]` rely on the 3.7.5 slot layout (one extra `BasicSound` virtual, RomFileStream
  derivation) as stated in their evidence.
- **structure** (`138`, all `[INFERENCE]` except two fingerprint pairs): call graph, stored vptrs, field offsets,
  constants and call order against the upstream body, as stated in each evidence line.
- **match callee** (`1`): `nw::lyt::LoadTexture` `0x001cbc10`, the callee of the MATCHed `func_001cc24c`.

Per library: `nw::snd` `259` (fingerprint `73`, vtable slot `81`, structure `105`), `nw::lyt` `69` (`10`/`45`/`13`,
match callee `1`), `nw::gfx` `41` (`3`/`19`/`19`), `nw::font` `17` (`2`/`14`/`1`), `nw::io` `4` (`1`/`3`).

Two delay/reverb names were checked against the image before inclusion: `HardwareManager::AppendEffect(AuxBus,
nn::snd::CTR::FxDelay*)` `0x001504a8` and `(…, FxReverb*)` `0x0015050c` (driver-command cases 53/54). Through
their SDK wrappers (`0x001525c8` -> `0x0015343c`, `0x001525dc` -> `0x001534e0`) the first stores the effect in the
per-bus slot whose initializer `0x00154438` builds one line buffer per channel from a single time parameter (a
delay), the second in the slot whose initializer `0x001544e0` splits the workspace into early-reflection, comb and
all-pass buffers from two time parameters (a reverb) [INFERENCE]. The accepted file names in `src/sdk/snd/` are
therefore swapped: `ndsp_aux_set_reverb.c` (`0x001525c8`) and `ndsp_aux_set_reverb_impl.c` (`0x0015343c`) hold the
delay path, `ndsp_aux_set_delay.c` (`0x001525dc`) and `ndsp_aux_set_delay_impl.c` (`0x001534e0`) the reverb path.
They are not renamed here (no moves).

### Functions (`390`)

#### `nw::snd` (`259`)

| address | upstream function | kind | basis |
| --- | --- | --- | --- |
| `0x00116ce8` | `nw::snd::SoundHeap::SaveState()` | function | fingerprint |
| `0x00124a20` | `nw::snd::SoundSystem::Finalize()` | function | structure [INFERENCE] |
| `0x00131284` | `nw::snd::internal::DriverCommandManager::Finalize()` | function | structure [INFERENCE] |
| `0x00131398` | `nw::snd::internal::driver::ChannelManager::Finalize()` | unmatched_function | structure [INFERENCE] |
| `0x001313f4` | `nw::snd::internal::driver::HardwareManager::Finalize()` | function | structure [INFERENCE] |
| `0x0013144c` | `nw::snd::internal::driver::StreamBufferPool::Finalize()` | function | fingerprint |
| `0x00131464` | `nw::snd::internal::driver::VoiceManager::Finalize()` | unmatched_function | structure [INFERENCE] |
| `0x00138cb0` | `nw::snd::internal::driver::Voice::~Voice()` | function | fingerprint |
| `0x00138cdc` | `nw::snd::SoundHeap::Clear()` | function | fingerprint |
| `0x00138d30` | `nw::snd::SoundHeap::LoadState(int)` | function | fingerprint |
| `0x00140700` | `nw::snd::internal::TaskThread::GetInstance()` | unmatched_function | structure [INFERENCE] |
| `0x00143430` | `nw::snd::SoundSystem::Initialize(nw::snd::SoundSystem::SoundSystemParam const&, unsigned int, unsigned int)` | unmatched_function | structure [INFERENCE] |
| `0x00143ac8` | `nw::snd::internal::TaskThread::~TaskThread()` | function | structure [INFERENCE] |
| `0x00143b28` | `nw::snd::RomSoundArchive::LoadHeader(void*, unsigned long)` | function | structure [INFERENCE] |
| `0x00143bd0` | `nw::snd::RomSoundArchive::Open(char const*)` | unmatched_function | structure [INFERENCE] |
| `0x00143d1c` | `nw::snd::internal::DriverCommandManager::DriverCommandManager()` | unmatched_function | structure [INFERENCE] |
| `0x00143d74` | `nw::snd::SoundHeap::Create(void*, unsigned int)` | function | fingerprint |
| `0x00143f04` | `nw::snd::SoundDataManager::GetRequiredMemSize(nw::snd::SoundArchive const*) const` | function | fingerprint |
| `0x00144088` | `nw::snd::SoundArchivePlayer::GetRequiredStreamBufferSize(nw::snd::SoundArchive const*)` | function | fingerprint |
| `0x001469a8` | `nw::snd::SoundArchive::Initialize(nw::snd::internal::SoundArchiveFileReader*)` | function | structure [INFERENCE] |
| `0x001469cc` | `nw::snd::SoundArchive::SetExternalFileRoot(char const*)` | unmatched_function | structure [INFERENCE] |
| `0x00146e78` | `nw::snd::internal::TaskThread::Create(int, nw::snd::internal::ThreadStack&)` | unmatched_function | structure [INFERENCE] |
| `0x00146f44` | `nw::snd::RomSoundArchive::RomSoundArchive()` | unmatched_function | structure [INFERENCE] |
| `0x00146ff8` | `nw::snd::internal::DriverCommandManager::Initialize(void*, unsigned int)` | function | structure [INFERENCE] |
| `0x00147054` | `nw::snd::internal::SoundArchiveFileReader::Initialize(void const*)` | function | structure [INFERENCE] |
| `0x001470bc` | `nw::snd::internal::SoundArchiveFileReader::SetInfoBlock(void const*)` | function | structure [INFERENCE] |
| `0x001470c8` | `nw::snd::internal::driver::SoundThread::Initialize()` | function | structure [INFERENCE] |
| `0x00147124` | `nw::snd::internal::driver::SoundThread::CreateSoundThread(unsigned int, unsigned int, int, unsigned int, unsigned int, int, int, bool)` | unmatched_function | structure [INFERENCE] |
| `0x00147264` | `nw::snd::internal::driver::ChannelManager::Initialize(void*, unsigned long)` | function | structure [INFERENCE] |
| `0x001472a4` | `nw::snd::internal::driver::HardwareManager::Initialize()` | function | structure [INFERENCE] |
| `0x001473d4` | `nw::snd::internal::driver::VoiceManager::Initialize(void*, unsigned int)` | unmatched_function | structure [INFERENCE] |
| `0x0014744c` | `nw::snd::internal::driver::SequenceSoundPlayer::InitSequenceSoundPlayer()` | function | fingerprint [INFERENCE] |
| `0x0014766c` | `nw::snd::internal::SoundArchiveFile::FileHeader::GetInfoBlockSize() const` | function | fingerprint |
| `0x001476ac` | `nw::snd::internal::SoundArchiveFile::FileHeader::GetInfoBlockOffset() const` | function | fingerprint |
| `0x00148b9c` | `nw::snd::SoundArchive::SoundArchive()` | unmatched_function | structure [INFERENCE] |
| `0x00149270` | `nw::snd::internal::TaskThread::ThreadFunc(unsigned int)` | function | fingerprint |
| `0x00149374` | `nw::snd::internal::SoundArchiveFileReader::SoundArchiveFileReader()` | function | structure [INFERENCE] |
| `0x00149444` | `nw::snd::internal::driver::Voice::Voice()` | function | fingerprint |
| `0x0014b58c` | `nw::snd::SoundPlayer::SetPlayableSoundCount(int)` | function | structure [INFERENCE] |
| `0x0014b60c` | `nw::snd::SoundPlayer::SoundPlayer()` | function | structure [INFERENCE] |
| `0x0014b698` | `nw::snd::internal::PlayerHeap::Create(void*, unsigned int)` | function | fingerprint |
| `0x0014b6c4` | `nw::snd::internal::PlayerHeap::PlayerHeap()` | function | structure [INFERENCE] |
| `0x0014b7a0` | `nw::snd::internal::TaskManager::WaitTask()` | function | fingerprint |
| `0x0014b824` | `nw::snd::internal::SequenceSound::SequenceSound(nw::snd::internal::SoundInstanceManager<nw::snd::internal::SequenceSound, nw::snd::internal::driver::SequenceSoundPlayer>&)` | function | structure [INFERENCE] |
| `0x0014b8d8` | `nw::snd::internal::driver::SoundThread::FrameProcess()` | unmatched_function | structure [INFERENCE] |
| `0x0014ba3c` | `nw::snd::internal::driver::SoundThread::CalcProcessCost(nn::os::Tick const&)` | unmatched_function | structure [INFERENCE] |
| `0x0014bd78` | `nw::snd::internal::WaveSound::WaveSound(nw::snd::internal::SoundInstanceManager<nw::snd::internal::WaveSound, nw::snd::internal::driver::WaveSoundPlayer>&)` | function | structure [INFERENCE] |
| `0x0014d288` | `nw::snd::internal::LoadItemInfo::LoadItemInfo()` | function | fingerprint |
| `0x0014d298` | `nw::snd::internal::DriverCommandManager::ProcessCommand()` | function | structure [INFERENCE] |
| `0x0014d308` | `nw::snd::internal::driver::ChannelManager::UpdateAllChannel()` | function | structure [INFERENCE] |
| `0x0014d340` | `nw::snd::internal::driver::HardwareManager::Update()` | unmatched_function | structure [INFERENCE] |
| `0x0014d544` | `nw::snd::internal::driver::WaveSoundPlayer::WaveSoundPlayer()` | unmatched_function | structure [INFERENCE] |
| `0x0014d5d8` | `nw::snd::internal::driver::VoiceManager::UpdateAllVoices()` | unmatched_function | structure [INFERENCE] |
| `0x0014d664` | `nw::snd::internal::driver::StreamSoundPlayer::StreamDataLoadTask::StreamDataLoadTask()` | function | structure [INFERENCE] |
| `0x0014d690` | `nw::snd::internal::driver::SequenceSoundPlayer::SequenceSoundPlayer()` | unmatched_function | structure [INFERENCE] |
| `0x0014d784` | `nw::snd::internal::driver::Channel::~Channel()` | function | fingerprint |
| `0x0014d7a0` | `nw::snd::internal::driver::VoiceManager::GetVoiceCount() const` | function | structure [INFERENCE] |
| `0x0014e6c8` | `nw::snd::internal::DriverCommand::ProcessCommandList(nw::snd::internal::DriverCommand*)` | unmatched_function | structure [INFERENCE] |
| `0x0014ee5c` | `nw::snd::internal::driver::Voice::StopFinished()` | function | structure [INFERENCE] |
| `0x0014eec8` | `nw::snd::internal::driver::Voice::Calc()` | unmatched_function | structure [INFERENCE] |
| `0x0014f114` | `nw::snd::internal::driver::Voice::Update()` | function | structure [INFERENCE] |
| `0x0014f304` | `nw::snd::internal::driver::Channel::Update(bool)` | unmatched_function | structure [INFERENCE] |
| `0x0014fe14` | `nw::snd::internal::Util::CalcLpfFreq(float)` | function | structure [INFERENCE] |
| `0x0014feac` | `nw::snd::internal::Util::CalcPitchRatio(int)` | function | structure [INFERENCE] |
| `0x0014ffd8` | `nw::snd::internal::Util::CalcVolumeRatio(float)` | function | structure [INFERENCE] |
| `0x00150098` | `nw::snd::internal::driver::Voice::SetSurroundPan(float)` | function | fingerprint |
| `0x001501ec` | `nw::snd::internal::driver::Voice::SetPitch(float)` | function | fingerprint |
| `0x00150210` | `nw::snd::internal::driver::Voice::SetFxSend(nw::snd::AuxBus, float)` | function | fingerprint |
| `0x0015024c` | `nw::snd::internal::driver::Voice::SetVolume(float)` | function | fingerprint |
| `0x00150294` | `nw::snd::internal::driver::HardwareManager::ClearEffect(nw::snd::AuxBus, int)` | unmatched_function | structure [INFERENCE] |
| `0x001504a8` | `nw::snd::internal::driver::HardwareManager::AppendEffect(nw::snd::AuxBus, nn::snd::CTR::FxDelay*)` | function | structure [INFERENCE] |
| `0x0015050c` | `nw::snd::internal::driver::HardwareManager::AppendEffect(nw::snd::AuxBus, nn::snd::CTR::FxReverb*)` | function | structure [INFERENCE] |
| `0x00150570` | `nw::snd::internal::driver::HardwareManager::AppendEffect(nw::snd::AuxBus, nw::snd::FxBase*)` | function | structure [INFERENCE] |
| `0x00150714` | `nw::snd::internal::driver::BasicSoundPlayer::SetBiquadFilter(int, float)` | function | fingerprint |
| `0x00150720` | `nw::snd::internal::driver::BasicSoundPlayer::SetFxSend(nw::snd::AuxBus, float)` | function | fingerprint |
| `0x001513a8` | `nw::snd::internal::driver::SequenceSoundPlayer::SetGlobalVariable(int, short)` | function | fingerprint |
| `0x00151614` | `nw::snd::internal::driver::SequenceSoundPlayer::Skip(nw::snd::internal::driver::SequenceSoundPlayer::OffsetType, int)` | function | fingerprint |
| `0x00152c88` | `nw::snd::internal::driver::HardwareManager::AuxCallbackFunc(nn::snd::CTR::AuxBusData*, int, unsigned int)` | unmatched_function | structure [INFERENCE] |
| `0x00154674` | `nw::snd::internal::driver::Voice::SdkVoiceDropCallbackFuncMulti(nn::snd::CTR::Voice*, unsigned int)` | function | structure [INFERENCE] |
| `0x001547ec` | `nw::snd::internal::StreamSoundFile::ChannelInfo::GetDspAdpcmChannelInfo() const` | function | fingerprint |
| `0x00154804` | `nw::snd::internal::StreamSoundFile::ChannelInfoTable::GetChannelInfo(unsigned int) const` | function | fingerprint |
| `0x00155148` | `nw::snd::internal::driver::Voice::SetPriority(int)` | function | fingerprint |
| `0x0015643c` | `nw::snd::internal::driver::Voice::UpdateVoicesPriority()` | function | fingerprint |
| `0x00164efc` | `nw::snd::internal::driver::MmlParser::ReadArg(unsigned char const**, nw::snd::internal::driver::SequenceSoundPlayer*, nw::snd::internal::driver::SequenceTrack*, nw::snd::internal::driver::MmlParser::SeqArgType) const` | function | fingerprint |
| `0x0016a104` | `nw::snd::internal::PlayerHeapDataManager::~PlayerHeapDataManager()` | unmatched_function | vtable slot |
| `0x0016a27c` | `nw::snd::internal::driver::Voice::Pause(bool)` | function | structure [INFERENCE] |
| `0x0016a3e0` | `nw::snd::internal::BasicSound::Finalize()` | unmatched_function | vtable slot [INFERENCE] |
| `0x0016a560` | `nw::snd::internal::BasicSound::Initialize()` | unmatched_function | vtable slot [INFERENCE] |
| `0x0016a830` | `nw::snd::internal::BasicSound::SetAmbientInfo(nw::snd::internal::BasicSound::AmbientInfo const&)` | function | fingerprint |
| `0x0016a92c` | `nw::snd::SoundDataManager::detail_GetFileAddress(unsigned int) const` | function | fingerprint |
| `0x0017da30` | `nw::snd::internal::driver::BasicSoundPlayer::GetFxSend(nw::snd::AuxBus) const` | function | fingerprint |
| `0x0017dae0` | `nw::snd::internal::driver::Channel::FreeChannel(nw::snd::internal::driver::Channel*)` | function | structure [INFERENCE] |
| `0x0017daf8` | `nw::snd::internal::driver::Channel::Release()` | function | structure [INFERENCE] |
| `0x0017db3c` | `nw::snd::internal::driver::SequenceTrack::UpdateChannelParam()` | unmatched_function | structure [INFERENCE] |
| `0x0017ded4` | `nw::snd::internal::StreamSoundFile::InfoBlockBody::GetStreamSoundInfo() const` | function | fingerprint |
| `0x0017deec` | `nw::snd::internal::driver::SequenceTrack::Close()` | function | structure [INFERENCE] |
| `0x0017df84` | `nw::snd::internal::TaskManager::AppendTask(nw::snd::internal::Task*, nw::snd::internal::TaskManager::TaskPriority)` | function | fingerprint |
| `0x0017e184` | `nw::snd::internal::WaveFileReader::GetSampleFormat(unsigned char)` | function | fingerprint |
| `0x0017e2d8` | `nw::snd::internal::driver::SequenceTrack::SetSeqData(void const*, int)` | function | fingerprint |
| `0x0017e2e8` | `nw::snd::internal::SequenceSoundFileReader::SequenceSoundFileReader(void const*)` | function | structure [INFERENCE] |
| `0x0017e358` | `nw::snd::internal::driver::SequenceSoundPlayer::Stop()` | function | vtable slot |
| `0x0017e35c` | `nw::snd::internal::driver::SequenceSoundPlayer::FinishPlayer()` | function | structure [INFERENCE] |
| `0x0017e454` | `nw::snd::internal::StreamSoundFile::InfoBlockBody::GetChannelInfoTable() const` | function | fingerprint |
| `0x0017e500` | `nw::snd::internal::driver::VoiceManager::AllocVoice(int, int, void (*)(nw::snd::internal::driver::Voice*, nw::snd::internal::driver::Voice::VoiceCallbackStatus, void*), void*)` | unmatched_function | structure [INFERENCE] |
| `0x0017e5f4` | `nw::snd::internal::driver::StreamBufferPool::Free(void*)` | function | fingerprint |
| `0x0017e6a4` | `nw::snd::internal::driver::Voice::SetPan(float)` | function | fingerprint |
| `0x0017e764` | `nw::snd::internal::driver::VoiceManager::FreeVoice(nw::snd::internal::driver::Voice*)` | function | structure [INFERENCE] |
| `0x0017e7bc` | `nw::snd::internal::driver::DisposeCallbackManager::UnregisterDisposeCallback(nw::snd::internal::driver::DisposeCallback*)` | function | fingerprint |
| `0x0017f504` | `nw::snd::internal::TaskManager::GetNextTask(nw::snd::internal::TaskManager::TaskPriority, bool)` | function | fingerprint |
| `0x00180418` | `nw::snd::internal::Util::CalcRandom()` | function | fingerprint |
| `0x00180510` | `nw::snd::internal::Task::Task()` | function | structure [INFERENCE] |
| `0x00180860` | `nw::snd::internal::TaskManager::Initialize()` | function | structure [INFERENCE] |
| `0x00181384` | `nw::snd::internal::driver::ChannelManager::GetRequiredMemSize(int)` | function | structure [INFERENCE] |
| `0x00181394` | `nw::snd::internal::driver::VoiceManager::GetRequiredMemSize(int)` | function | structure [INFERENCE] |
| `0x0018290c` | `nw::snd::internal::driver::Channel::VoiceCallbackFunc(nw::snd::internal::driver::Voice*, nw::snd::internal::driver::Voice::VoiceCallbackStatus, void*)` | function | structure [INFERENCE] |
| `0x00182994` | `nw::snd::internal::driver::ChannelManager::Free(nw::snd::internal::driver::Channel*)` | unmatched_function | structure [INFERENCE] |
| `0x00183550` | `nw::snd::internal::driver::Voice::Free()` | function | fingerprint |
| `0x001835b8` | `nw::snd::internal::driver::Voice::Stop()` | function | fingerprint |
| `0x0018362c` | `nw::snd::internal::driver::HardwareManager::FinalizeEffect(nw::snd::AuxBus)` | unmatched_function | structure [INFERENCE] |
| `0x00185bfc` | `nw::snd::internal::DriverCommandManager::GetInstanceForTaskThread()` | function | structure [INFERENCE] |
| `0x00185c58` | `nw::snd::internal::driver::VoiceManager::GetInstance()` | unmatched_function | structure [INFERENCE] |
| `0x00185cc0` | `nw::snd::internal::driver::ChannelManager::GetInstance()` | function | structure [INFERENCE] |
| `0x00185d1c` | `nw::snd::internal::driver::SoundThread::GetInstance()` | function | structure [INFERENCE] |
| `0x00185d74` | `nw::snd::internal::TaskThread::Destroy()` | function | structure [INFERENCE] |
| `0x00185de4` | `nw::snd::internal::TaskManager::GetInstance()` | unmatched_function | structure [INFERENCE] |
| `0x0019124c` | `nw::snd::internal::DriverCommandManager::WaitCommandReply(unsigned int)` | function | structure [INFERENCE] |
| `0x001912b0` | `nw::snd::internal::DriverCommandManager::FlushCommand(bool)` | unmatched_function | structure [INFERENCE] |
| `0x00191458` | `nw::snd::internal::DriverCommandManager::PushCommand(nw::snd::internal::DriverCommand*)` | function | structure [INFERENCE] |
| `0x0019147c` | `nw::snd::internal::DriverCommandManager::AllocMemory(unsigned int)` | unmatched_function | structure [INFERENCE] |
| `0x001916e8` | `nw::snd::internal::DriverCommandManager::GetInstance()` | function | structure [INFERENCE] |
| `0x001cff90` | `nw::snd::SoundHandle::detail_AttachSound(nw::snd::internal::BasicSound*)` | function | fingerprint |
| `0x001d0164` | `nw::snd::SoundArchive::Finalize()` | function | structure [INFERENCE] |
| `0x001d017c` | `nw::snd::SoundArchive::~SoundArchive()` | function | structure [INFERENCE] |
| `0x001d018c` | `nw::snd::SoundStartable::StartSound(nw::snd::SoundHandle*, unsigned int, nw::snd::SoundStartable::StartInfo const*)` | function | structure [INFERENCE] |
| `0x001d01dc` | `nw::snd::SoundDataManager::InvalidateData(void const*, void const*)` | unmatched_function | vtable slot |
| `0x001d0324` | `nw::snd::SoundDataManager::~SoundDataManager()` | function | fingerprint |
| `0x001d0380` | `nw::snd::SoundArchivePlayer::detail_SetupSound(nw::snd::SoundHandle*, unsigned int, bool, nw::snd::SoundStartable::StartInfo const*)` | function | fingerprint |
| `0x001d222c` | `nw::snd::internal::SequenceSound::DetachTempSpecialHandle()` | function | vtable slot [INFERENCE] |
| `0x001d245c` | `nw::snd::FxDelay::~FxDelay()` | unmatched_function | fingerprint |
| `0x001d24cc` | `nw::snd::FxReverb::UpdateBuffer(int, nn::snd::CTR::AuxBusData*, int, nw::snd::SampleFormat, float, nw::snd::OutputMode)` | unmatched_function | vtable slot |
| `0x001d28f4` | `nw::snd::FxReverb::~FxReverb()` | unmatched_function | vtable slot |
| `0x001d2c44` | `nw::snd::SoundPlayer::detail_RemoveSound(nw::snd::internal::BasicSound*)` | unmatched_function | structure [INFERENCE] |
| `0x001d2c78` | `nw::snd::internal::BasicSound::DetachSoundPlayer(nw::snd::SoundPlayer*)` | function | structure |
| `0x001d2cb4` | `nw::snd::internal::BasicSound::GetAmbientPriority(nw::snd::internal::BasicSound::AmbientInfo const&, unsigned int)` | function | fingerprint |
| `0x001d2cdc` | `nw::snd::internal::BasicSound::OnUpdatePlayerPriority()` | function | vtable slot [INFERENCE] |
| `0x001d2ce0` | `nw::snd::internal::BasicSound::IsAttachedGeneralHandle()` | function | fingerprint |
| `0x001d2cf0` | `nw::snd::internal::ExternalSoundPlayer::RemoveSound(nw::snd::internal::BasicSound*)` | function | structure [INFERENCE] |
| `0x001d2d14` | `nw::snd::internal::BasicSound::DetachExternalSoundPlayer(nw::snd::internal::ExternalSoundPlayer*)` | function | structure [INFERENCE] |
| `0x001d2dd8` | `nw::snd::internal::PlayerHeap::Alloc(unsigned int)` | function | fingerprint |
| `0x001d3384` | `nw::snd::RomSoundArchive::RomFileStream::Read(void*, unsigned int)` | function | vtable slot [INFERENCE] |
| `0x001d34c0` | `nw::snd::RomSoundArchive::RomFileStream::Seek(int, unsigned int)` | function | vtable slot [INFERENCE] |
| `0x001d38ac` | `nw::snd::internal::SequenceSound::Initialize()` | unmatched_function | vtable slot [INFERENCE] |
| `0x001d397c` | `nw::snd::internal::SequenceSound::OnUpdatePlayerPriority()` | unmatched_function | vtable slot [INFERENCE] |
| `0x001d3a08` | `nw::snd::internal::SequenceSound::GetBasicSoundPlayerHandle()` | function | vtable slot [INFERENCE] |
| `0x001d3a10` | `nw::snd::internal::SequenceSound::IsAttachedTempSpecialHandle()` | function | vtable slot [INFERENCE] |
| `0x001d3bcc` | `nw::snd::internal::SequenceSound::Finalize()` | unmatched_function | vtable slot [INFERENCE] |
| `0x001d3c2c` | `nw::snd::internal::SequenceSound::~SequenceSound()` | unmatched_function | vtable slot [INFERENCE] |
| `0x001d3d28` | `nw::snd::internal::BiquadFilterHpf::~BiquadFilterHpf()` | function | vtable slot |
| `0x001d3d2c` | `nw::snd::internal::BiquadFilterLpf::~BiquadFilterLpf()` | function | vtable slot |
| `0x001d3d44` | `nw::snd::internal::BufferedFileStream::Read(void*, unsigned int)` | unmatched_function | vtable slot [INFERENCE] |
| `0x001d3e90` | `nw::snd::internal::BufferedFileStream::Seek(int, unsigned int)` | unmatched_function | vtable slot [INFERENCE] |
| `0x001d3f08` | `nw::snd::internal::BufferedFileStream::Close()` | function | vtable slot [INFERENCE] |
| `0x001d3f58` | `nw::snd::MemorySoundArchive::MemoryFileStream::Read(void*, unsigned int)` | unmatched_function | vtable slot |
| `0x001d400c` | `nw::snd::internal::BiquadFilterBpf512::~BiquadFilterBpf512()` | function | vtable slot |
| `0x001d4010` | `nw::snd::RomSoundArchive::OpenStream(void*, int, unsigned int, unsigned int)` | unmatched_function | vtable slot |
| `0x001d40a8` | `nw::snd::RomSoundArchive::~RomSoundArchive()` | function | vtable slot |
| `0x001d4124` | `nw::snd::internal::PlayerHeapDataManager::Initialize(nw::snd::SoundArchive const*)` | function | structure [INFERENCE] |
| `0x001d4324` | `nw::snd::internal::SoundArchiveLoader::~SoundArchiveLoader()` | function | fingerprint |
| `0x001d4338` | `nw::snd::internal::BiquadFilterBpf1024::~BiquadFilterBpf1024()` | function | vtable slot |
| `0x001d433c` | `nw::snd::internal::BiquadFilterBpf2048::~BiquadFilterBpf2048()` | function | vtable slot |
| `0x001d47c8` | `nw::snd::internal::StreamSoundFileReader::Initialize(void const*)` | function | structure [INFERENCE] |
| `0x001d4850` | `nw::snd::internal::SoundArchiveFileReader::Finalize()` | function | structure [INFERENCE] |
| `0x001d4864` | `nw::snd::internal::Util::GetByteBySample(unsigned long, nw::snd::SampleFormat)` | function | fingerprint |
| `0x001d49a8` | `nw::snd::internal::driver::Voice::SetPanMode(nw::snd::PanMode)` | function | fingerprint |
| `0x001d49c8` | `nw::snd::internal::driver::Voice::SetPanCurve(nw::snd::PanCurve)` | function | fingerprint |
| `0x001d4acc` | `nw::snd::internal::driver::SoundThread::PlayerCallback::OnUpdateVoiceSoundThread()` | function | vtable slot |
| `0x001d4ad4` | `nw::snd::internal::driver::SequenceTrack::SetLpfFreq(float)` | function | fingerprint [INFERENCE] |
| `0x001d4adc` | `nw::snd::internal::driver::SequenceTrack::SetSilence(bool, int)` | function | structure [INFERENCE] |
| `0x001d4b70` | `nw::snd::internal::driver::SequenceTrack::SetPanRange(float)` | function | fingerprint |
| `0x001d4cec` | `nw::snd::internal::driver::SequenceTrack::SetSurroundPan(float)` | function | fingerprint |
| `0x001d4cf4` | `nw::snd::internal::driver::SequenceTrack::PauseAllChannel(bool)` | function | structure [INFERENCE] |
| `0x001d4d48` | `nw::snd::internal::driver::SequenceTrack::SetBiquadFilter(int, float)` | function | fingerprint [INFERENCE] |
| `0x001d4d5c` | `nw::snd::internal::driver::SequenceTrack::ReleaseAllChannel(int)` | function | structure [INFERENCE] |
| `0x001d4db0` | `nw::snd::internal::driver::SequenceTrack::ChannelCallbackFunc(nw::snd::internal::driver::Channel*, nw::snd::internal::driver::Channel::ChannelCallbackStatus, unsigned int)` | function | structure [INFERENCE] |
| `0x001d4e2c` | `nw::snd::internal::driver::SequenceTrack::UpdateChannelLength()` | function | structure [INFERENCE] |
| `0x001d51b8` | `nw::snd::internal::driver::SequenceTrack::SetPan(float)` | function | fingerprint |
| `0x001d51c0` | `nw::snd::internal::driver::SequenceTrack::SetMute(nw::snd::SeqMute)` | unmatched_function | fingerprint [INFERENCE] |
| `0x001d5284` | `nw::snd::internal::driver::SequenceTrack::SetPitch(float)` | function | fingerprint |
| `0x001d5404` | `nw::snd::internal::driver::SequenceTrack::SetVolume(float)` | function | fingerprint |
| `0x001d5528` | `nw::snd::internal::driver::ChannelManager::Alloc()` | unmatched_function | structure [INFERENCE] |
| `0x001d5570` | `nw::snd::internal::driver::HardwareManager::HardwareManager()` | unmatched_function | structure [INFERENCE] |
| `0x001d5694` | `nw::snd::internal::WaveSound::DataLoadTask::Execute()` | unmatched_function | vtable slot |
| `0x001d57e4` | `nw::snd::internal::driver::WaveSoundPlayer::Initialize()` | function | vtable slot |
| `0x001d5c8c` | `nw::snd::internal::driver::WaveSoundPlayer::Start()` | function | vtable slot |
| `0x001d5c98` | `non-virtual thunk to nw::snd::internal::driver::WaveSoundPlayer::OnUpdateFrameSoundThread()` | function | vtable slot |
| `0x001d5f1c` | `nw::snd::internal::driver::WaveSoundPlayer::Finalize()` | function | vtable slot |
| `0x001d603c` | `nw::snd::internal::driver::WaveSoundPlayer::~WaveSoundPlayer()` | function | vtable slot |
| `0x001d67c8` | `nw::snd::internal::driver::StreamSoundPlayer::StreamDataLoadTask::Execute()` | unmatched_function | vtable slot |
| `0x001d7780` | `nw::snd::internal::driver::StreamSoundPlayer::Initialize()` | unmatched_function | vtable slot |
| `0x001d7864` | `non-virtual thunk to nw::snd::internal::driver::StreamSoundPlayer::OnUpdateVoiceSoundThread()` | function | vtable slot |
| `0x001d7e6c` | `nw::snd::internal::driver::StreamSoundPlayer::Stop()` | unmatched_function | vtable slot |
| `0x001d7edc` | `nw::snd::internal::driver::StreamSoundPlayer::Pause(bool)` | unmatched_function | vtable slot |
| `0x001d7f5c` | `nw::snd::internal::driver::StreamSoundPlayer::Start()` | function | vtable slot |
| `0x001d80a8` | `non-virtual thunk to nw::snd::internal::driver::StreamSoundPlayer::OnUpdateFrameSoundThread()` | function | vtable slot |
| `0x001d81ec` | `nw::snd::internal::driver::StreamSoundPlayer::Finalize()` | function | vtable slot |
| `0x001d8398` | `nw::snd::internal::SequenceSound::DataLoadTask::Execute()` | unmatched_function | vtable slot |
| `0x001d8638` | `nw::snd::internal::driver::SequenceSoundPlayer::Initialize()` | unmatched_function | vtable slot |
| `0x001d88ec` | `nw::snd::internal::driver::SequenceSoundPlayer::ChannelCallback(nw::snd::internal::driver::Channel*)` | function | vtable slot |
| `0x001d8960` | `nw::snd::internal::driver::SequenceSoundPlayer::Pause(bool)` | function | vtable slot |
| `0x001d89a0` | `nw::snd::internal::driver::SequenceSoundPlayer::Start()` | function | vtable slot |
| `0x001d89ac` | `nw::snd::internal::driver::SequenceSoundPlayer::NoteOn(unsigned char, nw::snd::internal::driver::NoteOnInfo const&)` | function | structure [INFERENCE] |
| `0x001d89dc` | `non-virtual thunk to nw::snd::internal::driver::SequenceSoundPlayer::OnUpdateFrameSoundThread()` | function | vtable slot |
| `0x001d8d7c` | `nw::snd::internal::driver::SequenceSoundPlayer::Finalize()` | unmatched_function | vtable slot |
| `0x001d9050` | `nw::snd::internal::driver::SequenceSoundPlayer::~SequenceSoundPlayer()` | unmatched_function | vtable slot |
| `0x001d9178` | `nw::snd::internal::driver::Channel::UpdateSweep(int)` | function | structure [INFERENCE] |
| `0x001d9198` | `nw::snd::internal::driver::Channel::AllocChannel(int, int, void (*)(nw::snd::internal::driver::Channel*, nw::snd::internal::driver::Channel::ChannelCallbackStatus, unsigned int), unsigned int)` | function | structure [INFERENCE] |
| `0x001d9530` | `nw::snd::internal::driver::Channel::NoteOff()` | function | structure [INFERENCE] |
| `0x001d9580` | `nw::snd::internal::driver::Channel::Disposer::InvalidateData(void const*, void const*)` | function | structure [INFERENCE] |
| `0x001d96e8` | `nw::snd::internal::driver::Channel::InitParam(void (*)(nw::snd::internal::driver::Channel*, nw::snd::internal::driver::Channel::ChannelCallbackStatus, unsigned int), unsigned int)` | unmatched_function | structure [INFERENCE] |
| `0x001d9a0c` | `nw::snd::internal::WaveSound::Initialize()` | unmatched_function | vtable slot [INFERENCE] |
| `0x001d9b04` | `nw::snd::internal::WaveSound::OnUpdatePlayerPriority()` | unmatched_function | vtable slot [INFERENCE] |
| `0x001d9b90` | `nw::snd::internal::WaveSound::DetachTempSpecialHandle()` | function | vtable slot [INFERENCE] |
| `0x001d9b94` | `nw::snd::internal::WaveSound::GetBasicSoundPlayerHandle()` | function | vtable slot [INFERENCE] |
| `0x001d9b9c` | `nw::snd::internal::WaveSound::IsAttachedTempSpecialHandle()` | function | vtable slot [INFERENCE] |
| `0x001d9c14` | `nw::snd::internal::WaveSound::Finalize()` | unmatched_function | vtable slot [INFERENCE] |
| `0x001d9c74` | `nw::snd::internal::WaveSound::~WaveSound()` | function | vtable slot [INFERENCE] |
| `0x001d9ce4` | `nw::snd::SoundHeap::Alloc(unsigned int)` | function | fingerprint |
| `0x001f1864` | `nw::snd::SoundDataManager::GetFileAddressFromTable(unsigned int) const` | function | fingerprint |
| `0x001f18a8` | `nw::snd::RomSoundArchive::RomFileStream::Tell() const` | function | vtable slot [INFERENCE] |
| `0x001f18c8` | `nw::snd::RomSoundArchive::RomFileStream::GetSize() const` | function | vtable slot [INFERENCE] |
| `0x001f18d0` | `nw::snd::internal::SequenceSound::IsPrepared() const` | function | vtable slot [INFERENCE] |
| `0x001f1f64` | `nw::snd::internal::StreamSoundFile::InfoBlockBody::GetTrackInfoTable() const` | function | fingerprint |
| `0x001f1f80` | `nw::snd::internal::StreamSoundFile::TrackInfoTable::GetTrackInfo(unsigned int) const` | function | fingerprint |
| `0x001f1fb4` | `nw::snd::internal::BufferedFileStream::Tell() const` | function | vtable slot [INFERENCE] |
| `0x001f1fe0` | `nw::snd::internal::BufferedFileStream::CanRead() const` | function | vtable slot [INFERENCE] |
| `0x001f1ff0` | `nw::snd::internal::BufferedFileStream::CanSeek() const` | function | vtable slot [INFERENCE] |
| `0x001f2000` | `nw::snd::internal::BufferedFileStream::GetSize() const` | function | vtable slot [INFERENCE] |
| `0x001f2010` | `nw::snd::MemorySoundArchive::MemoryFileStream::Tell() const` | function | vtable slot |
| `0x001f2018` | `nw::snd::MemorySoundArchive::MemoryFileStream::CanRead() const` | function | vtable slot |
| `0x001f2020` | `nw::snd::MemorySoundArchive::MemoryFileStream::CanSeek() const` | function | vtable slot |
| `0x001f2028` | `nw::snd::MemorySoundArchive::MemoryFileStream::GetSize() const` | function | vtable slot |
| `0x001f24f8` | `nw::snd::RomSoundArchive::OpenExtStream(void*, int, char const*, unsigned int, unsigned int) const` | unmatched_function | vtable slot |
| `0x001f2614` | `nw::snd::RomSoundArchive::detail_GetFileAddress(unsigned int) const` | function | vtable slot |
| `0x001f2638` | `nw::snd::internal::BiquadFilterBpf1024::GetCoefficients(int, float, nn::snd::CTR::BiquadFilterCoefficients*) const` | function | vtable slot |
| `0x001f269c` | `nw::snd::internal::BiquadFilterBpf2048::GetCoefficients(int, float, nn::snd::CTR::BiquadFilterCoefficients*) const` | function | vtable slot |
| `0x001f27c0` | `nw::snd::internal::PlayerHeapDataManager::GetFileAddressFromTable(unsigned int) const` | function | fingerprint |
| `0x001f2894` | `nw::snd::internal::StreamSoundFileReader::IsValidFileHeader(void const*) const` | function | structure [INFERENCE] |
| `0x001f2ef8` | `nw::snd::internal::driver::Voice::GetCurrentPlayingSample() const` | function | fingerprint |
| `0x001f2f2c` | `nw::snd::internal::driver::Voice::GetFormat() const` | function | fingerprint |
| `0x001f3e50` | `nw::snd::internal::driver::MmlParser::NoteOnCommandProc(nw::snd::internal::driver::MmlSequenceTrack*, int, int, int, bool) const` | function | fingerprint |
| `0x001f478c` | `nw::snd::internal::PoolImpl::CountImpl() const` | function | fingerprint |
| `0x001f48c0` | `nw::snd::internal::WaveSound::IsPrepared() const` | function | vtable slot [INFERENCE] |
| `0x001f4d5c` | `non-virtual thunk to nw::snd::internal::PlayerHeapDataManager::SetFileAddressToTable(unsigned int, void const*)` | unmatched_function | vtable slot |
| `0x001f4e3c` | `non-virtual thunk to nw::snd::internal::PlayerHeapDataManager::GetFileAddressImpl(unsigned int) const` | unmatched_function | vtable slot |
| `0x001f4e48` | `non-virtual thunk to nw::snd::internal::driver::WaveSoundPlayer::InvalidateData(void const*, void const*)` | function | vtable slot |
| `0x001f4ea8` | `non-virtual thunk to nw::snd::internal::driver::StreamSoundPlayer::OnShutdownSoundThread()` | unmatched_function | vtable slot |
| `0x001f4eb4` | `non-virtual thunk to nw::snd::internal::driver::SequenceSoundPlayer::InvalidateData(void const*, void const*)` | unmatched_function | vtable slot |
| `0x001f4f54` | `non-virtual thunk to nw::snd::internal::driver::WaveSoundPlayer::OnShutdownSoundThread()` | unmatched_function | vtable slot |
| `0x001f4f60` | `non-virtual thunk to nw::snd::internal::driver::SequenceSoundPlayer::OnShutdownSoundThread()` | unmatched_function | vtable slot |

#### `nw::lyt` (`69`)

| address | upstream function | kind | basis |
| --- | --- | --- | --- |
| `0x0010e2c8` | `nw::lyt::Drawer::Drawer()` | function | structure [INFERENCE] |
| `0x00116ca4` | `nw::lyt::Layout::SetAllocator(nw::os::IAllocator*)` | function | structure [INFERENCE] |
| `0x00116cb4` | `nw::lyt::Layout::AllocDeviceMemory(unsigned int, unsigned char)` | function | fingerprint |
| `0x00116cd8` | `nw::lyt::Layout::SetDeviceMemoryAllocator(nw::os::IAllocator*)` | function | structure [INFERENCE] |
| `0x00130f34` | `nw::lyt::Pane::RemoveChild(nw::lyt::Pane*)` | function | fingerprint |
| `0x0014d02c` | `nw::lyt::Picture::SetTexCoord(unsigned int, nn::math::VEC2 const*)` | function | structure [INFERENCE] |
| `0x0014d058` | `nw::lyt::Material::GetTevStageAry()` | unmatched_function | structure |
| `0x0014e4cc` | `nw::lyt::Material::Init()` | unmatched_function | structure [INFERENCE] |
| `0x0014e65c` | `nw::lyt::internal::TexCoordAry::SetCoord(unsigned int, nn::math::VEC2 const*)` | unmatched_function | structure [INFERENCE] |
| `0x0016a994` | `nw::lyt::Bounding::~Bounding()` | function | vtable slot |
| `0x0016a998` | `nw::lyt::Pane::~Pane()` | unmatched_function | vtable slot |
| `0x0016aaa0` | `nw::lyt::Material::Material(const nw::lyt::res::Material*, const nw::lyt::ResBlockSet&)` | unmatched_function | structure [INFERENCE] |
| `0x0016b248` | `nw::lyt::Drawer::Finalize()` | function | vtable slot |
| `0x0016b260` | `nw::lyt::Layout::FreeDeviceMemory(void*)` | function | fingerprint |
| `0x0016b58c` | `nw::lyt::Pane::UnbindAnimationSelf(nw::lyt::AnimTransform*)` | unmatched_function | vtable slot |
| `0x0017fda4` | `nw::lyt::Picture::SetMaterial(nw::lyt::Material*)` | function | structure [INFERENCE] |
| `0x001822fc` | `nw::lyt::Pane::AppendChild(nw::lyt::Pane*)` | function | fingerprint |
| `0x0019198c` | `nw::lyt::TextBox::AllocStringBuffer(unsigned short)` | unmatched_function | vtable slot |
| `0x001cbc10` | `nw::lyt::LoadTexture(const void*, unsigned int, int)` | unmatched_function | match callee |
| `0x001cc24c` | `nw::lyt::ResourceAccessor::LoadTexture(char const*)` | function | fingerprint |
| `0x001cc530` | `nw::lyt::AnimTransformBasic::SetResource(nw::lyt::res::AnimationBlock const*, nw::lyt::ResourceAccessor*, unsigned short)` | unmatched_function | vtable slot |
| `0x001cc680` | `nw::lyt::AnimTransformBasic::Bind(nw::lyt::Pane*, bool, bool)` | unmatched_function | vtable slot |
| `0x001cc800` | `nw::lyt::AnimTransformBasic::Animate(unsigned int, nw::lyt::Pane*)` | unmatched_function | vtable slot |
| `0x001ccad8` | `nw::lyt::AnimTransformBasic::Animate(unsigned int, nw::lyt::Material*)` | unmatched_function | vtable slot |
| `0x001cce84` | `nw::lyt::AnimTransformBasic::~AnimTransformBasic()` | function | fingerprint |
| `0x001ccfcc` | `nw::lyt::ArcResourceAccessor::~ArcResourceAccessor()` | function | vtable slot |
| `0x001cd384` | `nw::lyt::Pane::AnimateSelf(unsigned int)` | unmatched_function | vtable slot |
| `0x001cd43c` | `nw::lyt::Pane::SetVtxColor(unsigned int, nw::ut::Color8)` | function | vtable slot |
| `0x001cd440` | `nw::lyt::Pane::CalculateMtx(nw::lyt::DrawInfo const&)` | unmatched_function | vtable slot |
| `0x001cd904` | `nw::lyt::Pane::AddAnimationLink(nw::lyt::AnimationLink*)` | function | structure [INFERENCE] |
| `0x001cdaa0` | `nw::lyt::Pane::SetVtxColorElement(unsigned int, unsigned char)` | function | vtable slot |
| `0x001cddec` | `nw::lyt::Group::~Group()` | unmatched_function | vtable slot |
| `0x001ce66c` | `nw::lyt::Drawer::~Drawer()` | function | vtable slot |
| `0x001ce67c` | `nw::lyt::Layout::BuildPaneObj(int, void const*, nw::lyt::ResBlockSet const&)` | unmatched_function | vtable slot |
| `0x001ce8b8` | `nw::lyt::Layout::CreateAnimTransform(void const*, nw::lyt::ResourceAccessor*)` | function | fingerprint |
| `0x001ce940` | `nw::lyt::Layout::CreateAnimTransform()` | unmatched_function | fingerprint |
| `0x001ce998` | `nw::lyt::Layout::DeleteAnimTransform(nw::lyt::AnimTransform*)` | function | fingerprint |
| `0x001ce9e8` | `nw::lyt::Layout::Build(void const*, nw::lyt::ResourceAccessor*)` | unmatched_function | vtable slot |
| `0x001ceca8` | `nw::lyt::Layout::~Layout()` | unmatched_function | vtable slot |
| `0x001cecb8` | `nw::lyt::Layout::~Layout()` | unmatched_function | vtable slot |
| `0x001cedb8` | `nw::lyt::Window::FindMaterialByName(char const*, bool)` | unmatched_function | vtable slot |
| `0x001cf104` | `nw::lyt::Window::~Window()` | unmatched_function | vtable slot |
| `0x001cf1dc` | `nw::lyt::Picture::SetVtxColorElement(unsigned int, unsigned char)` | function | vtable slot |
| `0x001cf338` | `nw::lyt::Picture::~Picture()` | unmatched_function | vtable slot |
| `0x001cf3a4` | `nw::lyt::Picture::~Picture()` | unmatched_function | vtable slot |
| `0x001cf418` | `nw::lyt::TextBox::SetString(wchar_t const*, unsigned short)` | function | vtable slot |
| `0x001cf67c` | `nw::lyt::TextBox::FreeStringBuffer()` | function | vtable slot |
| `0x001cfbcc` | `nw::lyt::TextBox::~TextBox()` | function | vtable slot |
| `0x001cfd94` | `nw::lyt::Material::UnbindAnimation(nw::lyt::AnimTransform*)` | function | vtable slot |
| `0x001cfd9c` | `nw::lyt::Material::AddAnimationLink(nw::lyt::AnimationLink*)` | function | structure [INFERENCE] |
| `0x001cfdac` | `nw::lyt::Material::FindAnimationLink(nw::lyt::AnimTransform*)` | function | vtable slot |
| `0x001cfdb4` | `nw::lyt::Material::SetAnimationEnable(nw::lyt::AnimTransform*, bool)` | function | fingerprint |
| `0x001cfdd8` | `nw::lyt::Material::Animate()` | unmatched_function | vtable slot |
| `0x001cfe24` | `nw::lyt::Material::~Material()` | unmatched_function | vtable slot |
| `0x001cfe68` | `nw::lyt::Material::~Material()` | unmatched_function | vtable slot |
| `0x001cff50` | `nw::lyt::Pane::FindAnimationLinkSelf(nw::lyt::AnimTransform*)` | function | vtable slot |
| `0x001dacf8` | `nw::lyt::Drawer::DrawEnd(unsigned int)` | function | vtable slot |
| `0x001dadc0` | `nw::lyt::Drawer::DrawBegin(unsigned int)` | function | vtable slot |
| `0x001f01a0` | `nw::lyt::Pane::GetMaterial(unsigned int) const` | function | vtable slot |
| `0x001f01a8` | `nw::lyt::Pane::GetMaterialNum() const` | function | vtable slot |
| `0x001f01b8` | `nw::lyt::Window::GetMaterial(unsigned int) const` | function | vtable slot |
| `0x001f0320` | `nw::lyt::Window::GetMaterialNum() const` | function | vtable slot |
| `0x001f0330` | `nw::lyt::Window::MakeUniformDataSelf(unsigned char*, LayoutDrawInfo*, LayoutRenderContext*) const` | unmatched_function | vtable slot |
| `0x001f1174` | `nw::lyt::Picture::GetMaterial(unsigned int) const` | function | vtable slot |
| `0x001f1184` | `nw::lyt::Picture::GetMaterialNum() const` | function | vtable slot |
| `0x001f1194` | `nw::lyt::Picture::MakeUniformDataSelf(unsigned char*, LayoutDrawInfo*, LayoutRenderContext*) const` | unmatched_function | vtable slot |
| `0x001f153c` | `nw::lyt::TextBox::MakeUniformDataSelf(unsigned char*, LayoutDrawInfo*, LayoutRenderContext*) const` | unmatched_function | vtable slot |
| `0x001f169c` | `nw::lyt::Material::GetTexCoordGenAry() const` | function | structure [INFERENCE] |
| `0x001f16c4` | `nw::lyt::Material::GetAlphaComparePtr() const` | function | structure |

#### `nw::gfx` (`41`)

| address | upstream function | kind | basis |
| --- | --- | --- | --- |
| `0x0012450c` | `nw::gfx::SceneEnvironment::Reset()` | function | fingerprint |
| `0x00143058` | `nw::gfx::GraphicsDevice::ActivateFragmentLightPosition(int, nn::math::VEC4 const&)` | function | structure [INFERENCE] |
| `0x00191c94` | `nw::gfx::RenderContext::MaterialHash::ResetMaterialHash(int)` | function | structure [INFERENCE] |
| `0x001c5dd8` | `nw::gfx::AnimBinding::~AnimBinding()` | unmatched_function | fingerprint |
| `0x001c5ea0` | `nw::gfx::FragmentLight::UpdateDirection()` | function | vtable slot |
| `0x001c60cc` | `nw::gfx::FragmentLight::~FragmentLight()` | unmatched_function | vtable slot |
| `0x001c65a8` | `nw::gfx::ShaderProgram::~ShaderProgram()` | function | vtable slot |
| `0x001c6730` | `nw::gfx::TransformNode::~TransformNode()` | unmatched_function | vtable slot |
| `0x001c6a34` | `nw::gfx::res::ResImageLut_Cleanup(nw::gfx::res::ResLookupTable)` | function | structure [INFERENCE] |
| `0x001c6af4` | `nw::gfx::LookAtTargetViewUpdater::GetResource()` | function | vtable slot |
| `0x001c6afc` | `nw::gfx::LookAtTargetViewUpdater::~LookAtTargetViewUpdater()` | function | vtable slot |
| `0x001c7378` | `nw::gfx::PerspectiveProjectionUpdater::GetResource()` | function | vtable slot [INFERENCE] |
| `0x001c7380` | `nw::gfx::PerspectiveProjectionUpdater::~PerspectiveProjectionUpdater()` | function | vtable slot [INFERENCE] |
| `0x001c7828` | `nw::gfx::res::ReferResTexture(nw::os::IAllocator*, nw::gfx::res::ResTexture)` | function | structure [INFERENCE] |
| `0x001c78f8` | `nw::gfx::res::ResPrimitiveSet::Cleanup()` | function | structure [INFERENCE] |
| `0x001c7a24` | `nw::gfx::res::ResVertexAttribute::Setup()` | function | structure [INFERENCE] |
| `0x001c7d00` | `nw::gfx::res::ResImageTexture_Setup(nw::gfx::res::ResTexture)` | function | structure [INFERENCE] |
| `0x001c7e1c` | `nw::gfx::res::ResShadowTexture_Setup(nw::gfx::res::ResTexture)` | function | structure [INFERENCE] |
| `0x001c7f10` | `nw::gfx::res::ResReferenceLut_Cleanup(nw::gfx::res::ResLookupTable)` | function | structure |
| `0x001c7f20` | `nw::gfx::res::ResShadowTexture_Cleanup(nw::gfx::res::ResTexture)` | function | structure [INFERENCE] |
| `0x001c80cc` | `nw::gfx::res::ResReferenceTexture_Setup(nw::gfx::res::ResTexture)` | function | structure [INFERENCE] |
| `0x001c8424` | `nw::gfx::res::SetupTextureMapperCommand(nw::gfx::res::ResPixelBasedTextureMapper, nw::gfx::res::ResImageTexture)` | function | structure [INFERENCE] |
| `0x001c8894` | `nw::gfx::res::ResSeparateDataShape_Setup(nw::os::IAllocator*, nw::gfx::res::ResShape)` | function | structure [INFERENCE] |
| `0x001c8994` | `nw::gfx::res::ResSeparateDataShape_Cleanup(nw::gfx::res::ResShape)` | function | structure [INFERENCE] |
| `0x001c8b1c` | `nw::gfx::res::ResProceduralTextureMapper_Cleanup(nw::gfx::res::ResTextureMapper)` | function | structure [INFERENCE] |
| `0x001c8b44` | `nw::gfx::res::ResPixelBasedTextureMapper_CloneDynamic(nw::gfx::res::ResTextureMapper, nw::os::IAllocator*)` | unmatched_function | structure [INFERENCE] |
| `0x001c8c3c` | `nw::gfx::res::ResProceduralTextureMapper_CloneDynamic(nw::gfx::res::ResTextureMapper, nw::os::IAllocator*)` | function | structure [INFERENCE] |
| `0x001c8d14` | `nw::gfx::res::ResPixelBasedTextureMapper_DestroyDynamic(nw::gfx::res::ResTextureMapper, nw::os::IAllocator*)` | function | structure [INFERENCE] |
| `0x001c8db0` | `nw::gfx::res::ResProceduralTextureMapper_DestroyDynamic(nw::gfx::res::ResTextureMapper, nw::os::IAllocator*)` | function | structure [INFERENCE] |
| `0x001c907c` | `nw::gfx::Light::~Light()` | unmatched_function | vtable slot |
| `0x001c9944` | `nw::gfx::Camera::DestroyResCamera(nw::os::IAllocator*, nw::gfx::res::ResCamera)` | function | fingerprint |
| `0x001c99f4` | `nw::gfx::Camera::~Camera()` | unmatched_function | vtable slot |
| `0x001cb9f8` | `nw::gfx::SceneNode::~SceneNode()` | unmatched_function | vtable slot |
| `0x001f014c` | `nw::gfx::FragmentLight::GetRuntimeTypeInfo() const` | function | vtable slot |
| `0x001f0158` | `nw::gfx::TransformNode::GetRuntimeTypeInfo() const` | function | vtable slot |
| `0x001f0164` | `nw::gfx::TransformNode::TrackbackWorldMatrix() const` | function | vtable slot |
| `0x001f016c` | `nw::gfx::OnScreenBuffer::GetDescription() const` | function | vtable slot |
| `0x001f0174` | `nw::gfx::OnScreenBuffer::GetBufferObject() const` | function | vtable slot |
| `0x001f017c` | `nw::gfx::Light::GetRuntimeTypeInfo() const` | function | vtable slot |
| `0x001f0188` | `nw::gfx::Camera::GetRuntimeTypeInfo() const` | function | vtable slot |
| `0x001f0194` | `nw::gfx::SceneNode::GetRuntimeTypeInfo() const` | function | vtable slot |

#### `nw::font` (`17`)

| address | upstream function | kind | basis |
| --- | --- | --- | --- |
| `0x00116eb0` | `nw::font::RectDrawer::RectDrawer()` | unmatched_function | structure [INFERENCE] |
| `0x001dad48` | `nw::font::RectDrawer::DrawEnd(unsigned int)` | unmatched_function | vtable slot |
| `0x001dadc4` | `nw::font::RectDrawer::DrawBegin(unsigned int)` | unmatched_function | vtable slot |
| `0x001dadec` | `nw::font::RectDrawer::~RectDrawer()` | function | fingerprint |
| `0x001db130` | `nw::font::ResFontBase::~ResFontBase()` | function | vtable slot |
| `0x001db404` | `nw::font::ResFont::~ResFont()` | unmatched_function | fingerprint |
| `0x001f4988` | `nw::font::ResFontBase::GetLineFeed() const` | function | vtable slot |
| `0x001f4994` | `nw::font::ResFontBase::GetCharWidth(unsigned short) const` | unmatched_function | vtable slot |
| `0x001f49b0` | `nw::font::ResFontBase::GetCharWidths(unsigned short) const` | function | vtable slot |
| `0x001f4b2c` | `nw::font::ResFontBase::GetBaselinePos() const` | function | vtable slot |
| `0x001f4b3c` | `nw::font::ResFontBase::GetCharacterCode() const` | function | vtable slot |
| `0x001f4b48` | `nw::font::ResFontBase::GetActiveSheetNum() const` | function | vtable slot |
| `0x001f4b58` | `nw::font::ResFontBase::GetGlyph(nw::font::Glyph*, unsigned short) const` | unmatched_function | vtable slot |
| `0x001f4cac` | `nw::font::ResFontBase::GetTextureWrapFilterValue() const` | function | vtable slot |
| `0x001f4cd4` | `nw::font::ResFontBase::GetWidth() const` | function | vtable slot |
| `0x001f4ce0` | `nw::font::ResFontBase::GetAscent() const` | function | vtable slot |
| `0x001f4cec` | `nw::font::ResFontBase::GetHeight() const` | function | vtable slot |

#### `nw::io` (`4`)

| address | upstream function | kind | basis |
| --- | --- | --- | --- |
| `0x0016a380` | `nw::io::FileStream::FilePosition::Seek(int, unsigned int)` | function | fingerprint |
| `0x001d3524` | `nw::io::RomFileStream::Close()` | function | vtable slot [INFERENCE] |
| `0x001f18b8` | `nw::io::RomFileStream::CanRead() const` | function | vtable slot [INFERENCE] |
| `0x001f18c0` | `nw::io::RomFileStream::CanSeek() const` | function | vtable slot [INFERENCE] |


### Data and vtables (`43`)

| address | symbol | kind |
| --- | --- | --- |
| `0x0021d7ce` | `nw::snd::internal::BiquadFilterBpf1024::COEFFICIENTS_TABLE` | rodata |
| `0x0021db70` | `nw::snd::internal::BiquadFilterBpf2048::COEFFICIENTS_TABLE` | rodata |
| `0x0021dfcc` | `nw::snd::internal::Util::CalcLpfFreqTable` | rodata |
| `0x00223e34` | `vtable for nw::gfx::FragmentLight` | vtable |
| `0x00223e90` | `vtable for nw::gfx::TransformNode` | vtable |
| `0x00223ec4` | `vtable for nw::gfx::OnScreenBuffer` | vtable |
| `0x00223f34` | `vtable for nw::gfx::LookAtTargetViewUpdater` | vtable |
| `0x00223f94` | `vtable for nw::gfx::PerspectiveProjectionUpdater` | vtable |
| `0x00224024` | `vtable for nw::gfx::Light` | vtable |
| `0x00224060` | `vtable for nw::gfx::Camera` | vtable |
| `0x002240a4` | `vtable for nw::gfx::SceneNode` | vtable |
| `0x00224168` | `vtable for nw::lyt::Pane` | vtable |
| `0x002241f0` | `vtable for nw::lyt::Drawer` | vtable |
| `0x00224260` | `vtable for nw::lyt::Window` | vtable |
| `0x002242e8` | `vtable for nw::lyt::Picture` | vtable |
| `0x00224368` | `vtable for nw::lyt::TextBox` | vtable |
| `0x002243f0` | `vtable for nw::lyt::Bounding` | vtable |
| `0x00224478` | `vtable for nw::lyt::Material` | vtable |
| `0x002244ec` | `vtable for nw::snd::SoundDataManager` | vtable |
| `0x00224594` | `vtable for nw::snd::internal::BasicSound` | vtable |
| `0x00224620` | `vtable for nw::snd::RomSoundArchive::RomFileStream` | vtable |
| `0x002246b0` | `vtable for nw::snd::internal::SequenceSound` | vtable |
| `0x002246ec` | `vtable for nw::snd::internal::BiquadFilterHpf` | vtable |
| `0x00224700` | `vtable for nw::snd::internal::BiquadFilterLpf` | vtable |
| `0x002247d4` | `vtable for nw::snd::internal::BiquadFilterBpf512` | vtable |
| `0x002247e8` | `vtable for nw::snd::RomSoundArchive` | vtable |
| `0x00224824` | `vtable for nw::snd::internal::BiquadFilterBpf1024` | vtable |
| `0x00224838` | `vtable for nw::snd::internal::BiquadFilterBpf2048` | vtable |
| `0x00224888` | `vtable for nw::snd::internal::Task` | vtable |
| `0x002248c4` | `vtable for nw::snd::internal::WaveSound::DataLoadTask` | vtable |
| `0x002248d8` | `vtable for nw::snd::internal::driver::WaveSoundPlayer` | vtable |
| `0x00224970` | `vtable for nw::snd::internal::driver::StreamSoundPlayer::StreamDataLoadTask` | vtable |
| `0x002249e4` | `vtable for nw::snd::internal::SequenceSound::DataLoadTask` | vtable |
| `0x002249f8` | `vtable for nw::snd::internal::driver::SequenceSoundPlayer` | vtable |
| `0x00224aa4` | `vtable for nw::snd::internal::WaveSound` | vtable |
| `0x00224bf0` | `vtable for nw::font::RectDrawer` | vtable |
| `0x00224d28` | `vtable for nw::font::ResFont` | vtable |
| `0x00242f88` | `nw::lyt::Layout::s_pDeviceMemoryAllocator` | data |
| `0x00242fa4` | `nw::snd::internal::driver::HardwareManager::BIQUAD_FILTER_LPF` | data |
| `0x00242fa8` | `nw::snd::internal::driver::HardwareManager::BIQUAD_FILTER_HPF` | data |
| `0x00242fac` | `nw::snd::internal::driver::HardwareManager::BIQUAD_FILTER_BPF_512` | data |
| `0x00242fb0` | `nw::snd::internal::driver::HardwareManager::BIQUAD_FILTER_BPF_1024` | data |
| `0x00242fb4` | `nw::snd::internal::driver::HardwareManager::BIQUAD_FILTER_BPF_2048` | data |

### Names not added

- **Bound by in-flight packages (`59`):** `57` function names at addresses that `c042-snd-native-family`
  (SndAuthor/PackSnd) binds (the `SoundArchive`/`SoundArchiveFile`/`SoundArchiveFileReader`/`WaveSoundFile`
  readers, `SoundArchiveLoader::LoadSoundGroup`/`LoadWaveSound`/`detail_GetFileAddressByItemId`,
  `Util::BitFlag::GetValue`), and `nw::lyt::AnimTransformBasic::AnimTransformBasic()` `0x001cce4c` with its vtable
  `0x002240f8`, which V21Sweep's LinkList package binds. Where both name the same address the names agree.
- **Static-initializer names (`3`):** `__sti___15_ut_HeapBase_cpp` `0x00214580`,
  `__sti___22_gfx_GraphicsDevice_cpp` `0x0020e390`, `__sti___23_snd_HardwareManager_cpp` `0x00215120`. ARMCC derives
  these from the compiling file's name (the accepted names carry a per-unit suffix, e.g.
  `__sti___17_func_001f563c_cpp_82a74737`), so an upstream-file spelling would not be the name a future unit emits.
- **Withdrawn (`2`):** an earlier draft named `0x001f17a8`/`0x001f2e3c`
  `SoundArchive::detail_ReadStreamSoundInfo`/`SoundArchiveFileReader::ReadStreamSoundInfo`; c042's MATCHed unit
  puts those at `0x001f1750`/`0x001f2bac`, and the two addresses are the 3.7.5-only `…StreamSoundInfo2`
  variants (not in upstream 3.7.4), which c042 names.
- **Existing names that look wrong (`20`):** some accepted entries sit at addresses whose NW4C identity is
  established here (for example `_ZN12MaterialInitC1Ev`/`C2Ev` at `0x0017fe04`, which is
  `nw::lyt::Material::Material()`). Renaming them is outside this checkpoint (no renames); they are kept for a later
  correction.

### Upstream bodies tried and not packaged

- `nw::lyt::Layout::CreateAnimTransform()` `0x001ce940` MATCHes (`game`) but needs the
  `AnimTransformBasic::AnimTransformBasic()` binding that V21Sweep's package adds; it is named here
  (`unmatched_function`) and its unit can follow once that binding is on main.
- `SoundArchiveLoader::LoadWaveSound` `0x00131030`: two register-allocation differences with an inline
  `LoadWaveArchive`; byte-identical with a non-inline one, but that emits an out-of-line `LoadWaveArchive` with
  no image copy, which v20 refuses. Bound by c042, not named here.
- `Material::Material()` `0x0017fe04` and `Material::Init()` `0x0014e4cc`: `ut::Color8::SetU32`'s byte swap
  compiles to unfolded `rev` instructions where retail stores the constants (the repo header equals upstream); the
  constructor also calls `__aeabi_memclr4` where retail calls the runtime entry `0x0019cecc`.
- `ResFont::~ResFont()` `0x001db404`, `FxDelay::~FxDelay()` `0x001d245c`: defining the key-function destructor
  emits the class vtable and the deleting destructor; the original vtables hold a null deleting-destructor slot.
- `LinkListImpl::erase` (`0x00185bb0`/`0x0018d868`) MATCH (`middleware`), but V21Sweep's package already adds
  them (`src/nw4c/ut_LinkList.cpp`, same form).
- `WaveSoundFile::WaveSoundInfo::GetSendValue` `0x001f1934` and `SoundArchiveLoader::LoadSoundGroup`
  `0x001252b0` MATCH only with c042's header/name changes; c042 carries both.

## Caller-Contract Audit (`tools/argcheck.py`)

`flock scratch/.argcheck.lock .venv/bin/python tools/argcheck.py --matches scratch/pk/c043-ledger.json` over the
composed ledger: exit `2`, `3,167` functions, `57` flagged / `98` issues / `632` notes / `163` rewrite sites, the
same flagged/issue/note counts as the seq-33 ledger (`3,160` functions); all are inherited and outside this
scope. None of the seven new functions has an issue or a note. Six have no parsed C declaration (native C++,
`unchecked` as for every native unit); `func_0016a380` is declared by its accepted C caller
`src/wave19/func_001d34c0.c` (`RomSoundArchive::RomFileStream::Seek`) with three register parameters and a void
result, which agrees with `FilePosition::Seek(this, s32, u32)`. Its other caller sites (`func_0012450c` from
`0x001163cc`, `func_0014381c` from `0x0013dfd8`) pass `r0` only and use `r0` as returned, as the native
signatures state.

## Gates (packager, on this checkout)

- `tools/match.py` (v20 + literal model, no names overlay): all `7` units MATCH at their recorded profiles.
- `tools/interfaces.py check --matches scratch/pk/c043-ledger.json --allow-unchecked-cpp`: `3,098` units,
  `0` disagreements, `0` policy findings (the seven C++ units are ODR-checked only).
- `tools/argcheck.py`: as above.
- Candidate build, serialized under `scratch/.heavy.lock`:
  `tools/build.py --name pk-c043-nw4c-names-try1 --matches scratch/pk/c043-ledger.json --fresh` (v20 + literal
  model): **PASS**, `3,167 / 4,545` functions, `422,468 / 1,120,082 B` credited; `credited_functions_exact`,
  `code_bin_identical` and `exefs_code_identical` all true (receipt `build/pk-c043-nw4c-names-try1/receipt.json`).
- After the build, one trailing space (from the upstream text) was removed from the constructor line of
  `src/nw4c/snd_SoundDataManager__SoundDataManager.cpp`; the unit re-MATCHes (`middleware`).
- `git diff --check` clean; no ROM bytes, keys, disassembly or compilers added.
