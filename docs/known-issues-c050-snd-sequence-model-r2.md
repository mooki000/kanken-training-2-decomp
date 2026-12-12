# c050-snd-sequence-model-r2 — sequence player, track and channel

**Base:** `c051-exam-controller-r2`, acceptance sequence 43 (`e30e6144b`), plus two owner rulings
on the release line (`e3153c863`); gates v1.25. The rejected sound proposal is not an ancestor
or a source of credit. This selection uses `armlink5-inline-branchnop-v20` and
`anonymous-string-records-v1`, both unchanged. The only new matched code is the six functions below.
The package projects **3,272/4,545 functions and 452,684/1,120,082 bytes** if accepted. It does not
adopt a profile or linker change, a different function boundary, any other held function or a new
interpretation of a removed helper.

## Changes since the unsuccessful submission

- The hardware manager and sound thread now have consistent C and C++ layouts. Preserved pinned
  pan enums; documented field offsets, the two different uses of the event flags and the parser
  flag not set by track initialization.
- Replaced the player and unregister providers and the parser/data boundary described below.
  Extended the header and caller audit to all resulting dependents. No independent credit for moves.
- Added the pooled-channel lifetime qualification, refreshed the inline/provenance notes, documented
  the actual base and the competing constructor spelling. Described the observations in prose.

NW4C-derived sources and headers carry the project notices, modification notes and pinned
[15ddb56](https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd)
provenance; see `src/nw4c/LICENSE.txt` and `THIRD_PARTY.md`. Retail layout, split, inlining and
field-role inferences below are not a claim to recover the original source text or TU boundaries.

## New functions (`6`, `1,912 B`)

| Function | Size | Profile | Source | Native identity and notes |
| --- | ---: | --- | --- | --- |
| `func_0014f304` | 940 B | `middleware` | `src/nw4c/snd/snd_Channel_InitParam_Update.cpp` | `Channel::Update(bool)`, pinned `snd_Channel.cpp:112`. Retail: four LFOs (three loops over `MOD_COUNT`) and the volume `m_Velocity * m_Velocity * m_InstrumentVolume * …` in place of `m_InitVolume`. Calls the natively provided `Voice::SetLpfFreq`/`SetMainSend`/`SetBiquadFilter` and `CurveLfo::Update` (moves below) and the inherited `Voice` names (**Alias-binding scan**). Needs the `AuxBus` and `MoveValue` header facts (**Headers**). |
| `func_001d96e8` | 312 B | `middleware` | same unit | `Channel::InitParam(ChannelCallback, u32)`, pinned `:55`. Retail: `m_BiquadType = 0` (3.7.4: `-1`), two further cleared words, four LFO sets, no pan mode/curve stores, `m_InstrumentVolume`/`m_Velocity = 1.0f`. Reads the `HardwareManager` instance through `Util::Singleton` (**Headers**). |
| `func_001d51c0` | 196 B | `middleware` | `src/nw4c/snd/snd_SequenceTrack.cpp` | `SequenceTrack::SetMute(SeqMute)`, pinned `snd_SequenceTrack.cpp:421`, body unchanged; expands `StopAllChannel` (tool-driven `inline`, below). |
| `func_001d540c` | 160 B | `middleware` | `src/nw4c/snd/snd_SequenceTrack_SequenceTrack.cpp` | `SequenceTrack::SequenceTrack()` (C2; abstract class), pinned `:21`, body unchanged. Stores the vptr `0x002248a4` (vtable `0x0022489c`, bound as data; not emitted: the key function `~SequenceTrack` is not credited). |
| `func_0014d690` | 244 B | `middleware` | `src/nw4c/snd/snd_SequenceSoundPlayer_SequenceSoundPlayer.cpp` | `SequenceSoundPlayer::SequenceSoundPlayer()` (C1, C2 alias), pinned `snd_SequenceSoundPlayer.cpp:27`, with the retail initializers of the members after `m_TickCounter` (`m_IsInitialized`, `m_IsRegisterPlayerCallback`, both loader pointers) and the retail `ParserPlayerParam`/`LoadInfo` constructors. Calls the uncredited `BasicSoundPlayer::BasicSoundPlayer()` (`0x0017f458`, new native name; the address keeps its inherited game name `_ZN14SoundVoiceBaseC1Ev`). |
| `func_001d90c8` | 60 B | `middleware` | `src/nw4c/snd/snd_MmlSequenceTrackAllocator_FreeTrack.cpp` | `MmlSequenceTrackAllocator::FreeTrack(SequenceTrack*)`, pinned `snd_MmlSequenceTrackAllocator.cpp:23`, body unchanged. `AllocTrack` (the key function) is not defined, so no vtable is emitted. |
| **Total (6)** | **1,912 B** | | | |

Names: `Update`, `InitParam`, `SetMute` and `SequenceSoundPlayer()` C1 were bound already (c043-r3, kind
`unmatched_function`); their kind becomes `function` and the evidence names the crediting unit. `SequenceTrack()`
C2, `SequenceSoundPlayer()` C2 and `FreeTrack` are new keys.

## Moved functions (39, 3,036 B; no new credit)

| Function | Extent | Previous owner | New owner | Profile |
| --- | --- | --- | --- | --- |
| `func_00183758` | 112 B | `src/nw4c/snd/snd_voice_stop.c` | `src/nw4c/snd/snd_Channel_InitParam_Update.cpp` | `game` → `middleware` |
| `func_001d9178` | 32 B | `src/nw4c/snd/snd_func_001d9178.c` | `src/nw4c/snd/snd_Channel_InitParam_Update.cpp` | `game` → `middleware` |
| `func_0017dae0` | 24 B | `src/nw4c/snd/snd_func_0017dae0.c` | `src/nw4c/snd/snd_Channel_Release_AllocChannel.cpp` | `game` → `middleware` |
| `func_0017daf8` | 68 B | `src/nw4c/snd/snd_func_0017daf8.c` | `src/nw4c/snd/snd_Channel_Release_AllocChannel.cpp` | `game` → `middleware` |
| `func_0018290c` | 136 B | `src/nw4c/snd/snd_func_0018290c.c` | `src/nw4c/snd/snd_Channel_Release_AllocChannel.cpp` | `game` → `middleware` |
| `func_001d9198` | 136 B | `src/wave13/func_001d9198.cpp` | `src/nw4c/snd/snd_Channel_Release_AllocChannel.cpp` | `middleware` → `middleware` |
| `func_001d9220` | 24 B | `src/nw4c/snd/snd_func_001d9220.c` | `src/nw4c/snd/snd_Channel_Release_AllocChannel.cpp` | `game` → `middleware` |
| `func_001d9530` | 80 B | `src/nw4c/snd/snd_func_001d9530.c` | `src/nw4c/snd/snd_Channel_Release_AllocChannel.cpp` | `game` → `middleware` |
| `func_00151928` | 188 B | `src/nw4c/snd/snd_func_00151928.c` | `src/nw4c/snd/snd_CurveLfo.cpp` | `middleware` → `middleware` |
| `func_0017e818` | 48 B | `src/nw4c/snd/snd_func_0017e818.c` | `src/nw4c/snd/snd_CurveLfo.cpp` | `game` → `middleware` |
| `func_0014744c` | 44 B | `src/nw4c/snd/snd_SequenceSoundPlayer_InitGlobalVariables.c` | `src/nw4c/snd/snd_SequenceSoundPlayer.cpp` | `middleware` → `middleware` |
| `func_001512b8` | 20 B | `src/nw4c/snd/snd_func_001512b8.c` | `src/nw4c/snd/snd_SequenceSoundPlayer.cpp` | `game` → `middleware` |
| `func_001513a8` | 20 B | `src/nw4c/snd/snd_SequenceSoundPlayer_SetGlobalVariable.c` | `src/nw4c/snd/snd_SequenceSoundPlayer.cpp` | `game` → `middleware` |
| `func_0016504c` | 44 B | `src/nw4c/snd/snd_SequenceSoundPlayer_GetVariablePtr.c` | `src/nw4c/snd/snd_SequenceSoundPlayer.cpp` | `game` → `middleware` |
| `func_0017e35c` | 124 B | `src/wave12/func_0017e35c.cpp` | `src/nw4c/snd/snd_SequenceSoundPlayer.cpp` | `middleware` → `middleware` |
| `func_001d88f0` | 112 B | `src/nw4c/snd/snd_SequenceSoundPlayer_CallCallback.c` | `src/nw4c/snd/snd_SequenceSoundPlayer.cpp` | `middleware` → `middleware` |
| `func_001d89ac` | 48 B | `src/sdk2/func_001d89ac.cpp` | `src/nw4c/snd/snd_SequenceSoundPlayer.cpp` | `middleware` → `middleware` |
| `func_0014d288` | 16 B | `src/nw4c/snd/snd_func_0014d288.c` | `src/nw4c/snd/snd_SequenceSoundPlayer_SequenceSoundPlayer.cpp` | `game` → `middleware` |
| `func_0014ee30` | 20 B | `src/nw4c/snd/snd_func_0014ee30.c` | `src/nw4c/snd/snd_SequenceSoundPlayer_SequenceSoundPlayer.cpp` | `game` → `middleware` |
| `func_0014ee44` | 24 B | `src/nw4c/snd/snd_func_0014ee44.c` | `src/nw4c/snd/snd_SequenceSoundPlayer_SequenceSoundPlayer.cpp` | `game` → `middleware` |
| `func_0017e358` | 4 B | `src/wave4/func_0017e358.c` | `src/nw4c/snd/snd_SequenceSoundPlayer_Stop.cpp` | `game` → `game` |
| `func_00169f9c` | 20 B | `src/nw4c/snd/snd_func_00169f9c.c` | `src/nw4c/snd/snd_SequenceTrack.cpp` | `game` → `middleware` |
| `func_0017deec` | 100 B | `src/wave12/func_0017deec.c` | `src/nw4c/snd/snd_SequenceTrack.cpp` | `game` → `middleware` |
| `func_0017e2bc` | 28 B | `src/nw4c/snd/snd_func_0017e2bc.c` | `src/nw4c/snd/snd_SequenceTrack.cpp` | `game` → `middleware` |
| `func_0017e2d8` | 16 B | `src/wave12/func_0017e2d8.c` | `src/nw4c/snd/snd_SequenceTrack.cpp` | `sdk` → `middleware` |
| `func_001d4adc` | 148 B | `src/retries/func_001d4adc.cpp` | `src/nw4c/snd/snd_SequenceTrack.cpp` | `middleware` → `middleware` |
| `func_001d4b88` | 304 B | `src/wave5/func_001d4b88.cpp` | `src/nw4c/snd/snd_SequenceTrack.cpp` | `game` → `middleware` |
| `func_001d4cb8` | 52 B | `src/wave12/func_001d4cb8.c` | `src/nw4c/snd/snd_SequenceTrack.cpp` | `game` → `middleware` |
| `func_001d4cf4` | 84 B | `src/wave8/func_001d4cf4.cpp` | `src/nw4c/snd/snd_SequenceTrack.cpp` | `game` → `middleware` |
| `func_001d4d48` | 12 B | `src/wave13/func_001d4d48.cpp` | `src/nw4c/snd/snd_SequenceTrack.cpp` | `game` → `middleware` |
| `func_001d4d5c` | 84 B | `src/wave15/func_001d4d5c.cpp` | `src/nw4c/snd/snd_SequenceTrack.cpp` | `game` → `middleware` |
| `func_001d4db0` | 124 B | `src/wave12/func_001d4db0.cpp` | `src/nw4c/snd/snd_SequenceTrack.cpp` | `middleware` → `middleware` |
| `func_001d4e2c` | 124 B | `src/checkpoint11/func_001d4e2c.cpp` | `src/nw4c/snd/snd_SequenceTrack.cpp` | `sdk` → `middleware` |
| `func_001d528c` | 376 B | `src/nw4c/snd/snd_SequenceTrack_InitParam.cpp` | `src/nw4c/snd/snd_SequenceTrack.cpp` | `middleware` → `middleware` |
| `func_001d3898` | 20 B | `src/nw4c/snd/snd_func_001d3898.c` | `src/nw4c/snd/snd_SequenceTrack_SequenceTrack.cpp` | `game` → `middleware` |
| `func_0017e634` | 12 B | `src/wave8/func_0017e634.c` | `src/nw4c/snd/snd_SoundThread_UnregisterPlayerCallback.cpp` | `game` → `game` |
| `func_00150030` | 36 B | `src/nw4c/snd/snd_func_00150030.c` | `src/nw4c/snd/snd_Voice_SetLpfFreq_SetMainSend_SetBiquadFilter.cpp` | `game` → `middleware` |
| `func_00150054` | 68 B | `src/nw4c/snd/snd_func_00150054.c` | `src/nw4c/snd/snd_Voice_SetLpfFreq_SetMainSend_SetBiquadFilter.cpp` | `game` → `middleware` |
| `func_001500bc` | 104 B | `src/checkpoint10/func_001500bc.cpp` | `src/nw4c/snd/snd_Voice_SetLpfFreq_SetMainSend_SetBiquadFilter.cpp` | `sdk` → `middleware` |

## Revisions in place (three, 500 B; no new credit)

| Function | Extent | Source | Profile |
| --- | --- | --- | --- |
| `func_00149474` | 32 B | `src/nw4c/snd/snd_func_00149474.c` | `game` |
| `func_00164efc` | 336 B | `src/nw4c/snd/snd_MmlParser_ReadArg.cpp` | `middleware` |
| `func_001d1c10` | 132 B | `src/nw4c/snd/snd_SoundArchivePlayer_SequenceNoteOnCallback_NoteOn.cpp` | `middleware` |

## Native dispatch, parser and data contracts

The previous submission matched the six bodies but left mismatched source clients. This replaces that
submission, not its reviews. The following is the boundary actually used by the revised owners.

- `SequenceSoundPlayer` (extent `0x1b0`) is now both caller and provider at the former dispatch
  boundaries. `FinishPlayer` (`0017e35c`, 124 B) tests the callback registration byte at `+0x166`
  independently of the started byte at `+0x0d`, passes its `PlayerCallback` subobject at `+0x50`,
  then closes each occupied track, **reloads its slot** for `FreeTrack` and clears the slot.
  `CloseTrack` is expanded here. `Stop` (`0017e358`, 4 B) is a separate game-profile unit; putting
  it alongside `FinishPlayer` expands it to 124 B. Its `branchnop` uses the native definition.
  This split reproduces a link boundary, not a claim about the original source tree.
- `NoteOn` (`001d89ac`) is a returning `Channel*` virtual call on `NoteOnCallback`, after its two
  destructor entries, with the sequence player, one byte bank index and `const NoteOnInfo&`.
  `001d1c10` retains two typed receiver prefixes, each reaching its pointer at `+4`. [INFERENCE]
  The prefixes model only the callback → owner → archive path; their leading words are not claimed
  as the complete historical types. After the availability check this same player supplies the four
  wave-archive readers (`+0xf4`, stride `0x10`) and four bank readers (`+0x134`, stride `0x0c`).
  The uncredited bank call (`001f2f60`) takes a Bank receiver and both reader references, returning
  a `Channel*`. [INFERENCE] These are retail parameter types; no separate Bank credit or new vtable.
  The return-only calls at `+0x3c` and `+0x70` use the existing folded identity `00125b54`;
  their interpretation as Bank construction and destruction is not recoverable from the bytes.
- `SoundThread::UnregisterPlayerCallback` (`0017e634`, 12 B) uses the native callback link at
  `+4`, removing it from the player list at `+0x1dc`. Separate game profile retained: middleware
  already differs at the first word. Remaining C callers use the same offsets via `ObjectManager`
  and `RegistryEntry`, not an alternate C implementation. The C and C++ views of the singleton
  returned at `00185d1c` now both extend to `0x208` (constructor `001807c0`). Samples (`+0x1b8`,
  append `0014b85c`) are distinct from performance data (`+0x1f8`, producer `0014ba3c`); the
  request counter at `+0x1fc` precedes the last two words. `00149474` retains its outer service
  ABI but its inner callback and context use unsigned `uptr`, not a signed integer substitute.
- `0014744c`, `001513a8` and `0016504c` use the same 16-element volatile signed-halfword array
  at `004b8984`, not separate plain and volatile definitions. `MmlParser::ReadArg` (`00164efc`,
  336 B, middleware) selects the player's local/global halves or the track's variables and reads a
  volatile element only when the selection succeeds. It returns zero on an invalid byte selector.
  Three private definitions (`GetVariablePtr`, `Read16`, `ReadVar`) are in the class header so
  all users see the same definition. This is an inline-placement qualification: out-of-line probes
  of 52, 48 and 40 bytes respectively yielded no exact retail copy. Negative evidence is not a
  proof that no different out-of-line version existed.

## Sound manager and shared layouts

`Util::Singleton<HardwareManager>::m_Instance` at `0x004b32c0` is the object also addressed by the C
clients as `bss_004b32c0`. `Channel::InitParam` uses the source mode at `+2`; that access alone
cannot validate the rest of the singleton. ARMCC layout assertions in both `middleware` and `game`
check the C and C++ views against these independent users. [INFERENCE] The occupied extent is
`0x2b0`; the exact historical declarations and any padding beyond the witnessed fields are unknown.

| Member | Offset | Evidence |
|---|---:|---|
| Ready, output and source modes | `0`, `1`, `2` | Constructor `0x001d5570`, initializer `0x001472a4`, `Channel::InitParam` |
| Master ramp | `4` | Four value/counter words before the first pair of aux ramps |
| Aux fade / user volume | `0x14` / `0x34` | Two arrays of two 16-byte ramps initialized by `0x0014c2cc`; `0x00150570` tests the first. [INFERENCE] Purpose of the second. No intervening reset ramp. |
| Effect lists | `0x54` | Two 12-byte objects, also used in `0x00150570` |
| Callbacks / filter table / callback contexts | `0x6c` / `0x74` / `0x274` | `0x001472a4` saves callbacks, clears 128 filter pointers and installs presets in entries 1–5. `0x001313f4` restores the callbacks. |
| Effect ticks | `0x280` | Two 8-byte elements initialized by `0x00156dac` |
| Effect slots | `0x290` | Four 8-byte entries, not two wait counters; `0x001d5560` clears one word and a byte at `+4`, `0x0018362c` uses the slots and state. |

`nn/snd_aux.h` shares `AuxEffectSlot` and the callback type with the C view (`game/aux_effect.h`).
[INFERENCE] The slot field names and callback roles.
The C filter entries remain opaque pointers: no filter methods are dispatched through them.

`BasicSoundPlayer` uses the pinned `PanMode` and `PanCurve` members, **not** a retail integer retype.
The frozen compiler already gives both one byte at `PlayerParamSet+0x20/+0x21`, extent `0x2c`.
The base constructor at `0x0017f458` initializes the event at `+4` and all five flags starting at
`+0xc`; the separate player initialization writes the first three only. The second base of the player
is at `+0x44`. The uncredited base constructor retains both `_ZN14SoundVoiceBaseC1Ev` (the C++
`SoundVoiceBase` view in `game/sound_voice.h`) and the native `BasicSoundPlayer` C2 name. Apart
from `BaseState`, this is another view of the same base, not a distinct object or another credit.

`InterCoreCriticalSection` is 12 bytes. The sound thread passes the member at `+0x1c4` to the
mutex initializer `0x00195ec4` which initializes the lock and clears the next two words; the two
lists follow at `+0x1d0` and `+0x1dc` (`0x0017e634`, `0x0017e640`). The 8-byte `LightEvent`
size is independently checked by the base layout and its two initialized words.

`SequenceTrack::InitParam` does not initialize every byte of `ParserTrackParam`. In particular,
the constructor clears the group at `+0x78` and the parser sets `frontBypassFlag` at `+0x79`;
reinitialization writes `+0x78`, `+0x7a` and `+0x7b`, **not** `+0x79`. The track filter is
signed, the channel filter at `+0x13e` unsigned. The C channel view agrees with that width and sign.

## Headers and residual C clients

| Header under `include/` | Evidence and qualifications |
| --- | --- |
| `nw/snd/snd_Channel.h` | Retail layout, `0x1b8` bytes: `m_StartOffsetSamples` (+0x78) and `m_OriginalLoopStartFrame` (+0x80) `[INFERENCE]` names, four `CurveLfo`s and targets (`MOD_COUNT` `[INFERENCE]` name), no `m_InitVolume`/`m_PanMode`/`m_PanCurve`, `m_InstrumentVolume`/`m_Velocity` (+0x198/+0x19c, `[INFERENCE]` names). API: `SetInitVolume` removed with its member; `SetLfoParam`/`SetLfoTarget` take the LFO index (`[INFERENCE]`); `SetPanMode`/`SetPanCurve` forward to the voice. Evidence: `InitParam` and `Update` MATCH and together touch every member; the eight moved `Channel` members MATCH with it. |
| `nw/snd/snd_CurveLfo.h` | `CurveLfoParam::curve`/`phase` in two of the padding bytes (`Initialize` `0x0017e818` clears them; `Update` reads `phase`; `GetValue` `0x0017e6c8` reads `curve`, checked here); `CurveLfo` `0x20` bytes with `m_RandomValue` (+0x18), `m_IsStart` (+0x1c), `m_IsNext` (+0x1d) set by the constructor. `[INFERENCE]` the five names. |
| `nw/snd/snd_MoveValue.h` | `GetValue` without the 3.7.4 conversions of the counter and frame count to `ValueType`. Evidence: with the 3.7.4 body `Channel::Update` MISMATCHes (0x3b0 vs 0x3ac bytes, 216 differing rows) and `SequenceTrack::SetSilence` too (0x9c vs 0x94, 19 rows); with this body both MATCH. Was staged by fable-lane2 for `MmlParser::CommandProc`; the evidence here is from credited functions. |
| `nw/snd/snd_Global.h` | `AuxBus` loses `AUX_BUS_NULL` (integrator ruling 2026-12-10). Evidence: with the enumerator the enum is a signed byte and `Channel::Update`'s `Voice::SetFxSend` arguments are sign-extended: MISMATCH from `+0x40`, 201 rows; without it MATCH. No unit used `AUX_BUS_NULL`. |
| `nw/snd/snd_Util.h` | `Util::Singleton` keeps its instance in a static data member `m_Instance` (`[INFERENCE]` name; integrator ruling 2026-12-10). Evidence: `HardwareManager` (the one user) is built at `0x004b32c0` by its unit's static initializer `0x00215120` with no guard, and `Channel::InitParam` reads the object's byte at `+2` with no guard test. With the pinned function-local static the unit emits a guard and an `__aeabi_atexit` registration of `HardwareManager`'s destructor (probe: unresolved `_ZN2nw2ut8LinkListINS_3snd6FxBaseELl4EED1Ev`). |
| `nw/snd/snd_BankFileReader.h`, `nw/snd/snd_WaveArchiveFileReader.h` | Retail inline default constructors (above). The lane's `Finalize` declarations (`[INFERENCE]` names, no credited user) are not taken. |
| `nn/os.h` | `LightEvent` (8 bytes) and `InterCoreCriticalSection` (12 bytes) become sized classes of unnamed words with the member functions NW4C uses (integrator ruling 2026-12-10; policy comment updated). Evidence below. |
| `nw/snd/snd_SequenceSoundPlayer.h` | Retail `ParserPlayerParam` (`volume` a `MoveValue<u8,s16>`, constructor `InitValue(127)`) and the retail members after `m_TickCounter` up to `0x1b0` (reader arrays, state bytes, `StartInfo`, loader pointers to two forward-declared classes, `LoadInfo`); `GetBankFile` removed with `m_pBankFiles`. `[INFERENCE]` every new name. Evidence: `SequenceSoundPlayer()` MATCHes. |
| `game/audio_voice.h`, `game/aux_effect.h`, `game/command_group.h`, `game/input_device.h`, `game/scene_lifecycle.h` | Retired C views: the prototypes of eleven moved or new functions that no unit calls any more (`func_001d96e8`, `func_001d9178`, `func_001d9198`, `func_001d9530`, `func_001d4adc`, `func_001d88f0`, `func_001500bc`, `func_0018290c`, `func_001d4d48`, `func_0014ee30`, `func_0014ee44`) and the four view types only the retired sources used (`AudioFadeController`, `AudioTransitionState`, `AudioRecord12`, `DisplayBufferState`). Prototypes still called by accepted C units stay (below). |
| `nw/snd/snd_SequenceTrack.h` | Retail parser layout, initialization caveat and signed filter below. |
| `nn/snd.h`, `nn/snd_aux.h` | `WaveBuffer` is `0x18` bytes; the shared aux types live in the latter. `NN_SND_VOICE_NUM` is 24. |
| `game/object_manager.h`, `nw/snd/snd_SoundThread.h`, `nw/snd/snd_MmlParser.h`, `nw/snd/snd_HardwareManager.h` | See layout, callback and reader evidence. |
| `game/sequence.h` | Only the wave callback context, audio and copy declarations still needed by the seven includers. No longer defines the player, track or a second allocator. |

`game/sequence.h` remains in the two wave clients (`001d5bf4`, `001d5f1c`), priority setter
`00155148`, three copy helpers (`00141594`, `00144960`, `0014f7d8`) and record loader `001ed464`.
Other historical views still used by clients outside the converted providers:

- `AudioVoice` at the channel boundary and `AudioVoiceGroup` at the voice boundary. For example,
  `0014d308` reaches `0014f304` by its address name. `TimingState` models the curve parameters.
- `SoundTrack` and `SoundStreamPlayer` at the two derived constructor calls `001d607c` and
  `0014b824`. These call the newly matched base constructors `001d540c` and `0014d690`.
- The `BasicSoundPlayer` views and `ObjectManager` described separately. Legacy C users persist;
  partial views are not evidence for the value or role of the bytes outside them.

## Retail and source-shaping qualifications

`Voice::SetBiquadFilter` is reconstructed from observed behavior: the pin declares it in
`snd_Voice.h:109` without supplying its body. The other retail differences are qualified below.

- **Retail differences in the bodies** (each commented at the statement): `Channel::InitParam`/`Update` above;
  `SequenceTrack::InitParam` initializes four LFO sets and `volume2` as a move value (after `volume`; 3.7.4 stores
  `volume2 = 127` after `surroundPan`); `ParseNextTick` also steps `volume2` and stops after 10000 commands in one
  tick (the literal is the image's; no name is known); `SequenceSoundPlayer()` initializes the retail tail;
  `CurveLfoParam::Initialize` also clears `curve`/`phase`; `CurveLfo::Update` runs only for a positive speed,
  starts the counter at `phase / 127` on its first run and records in `m_IsNext` whether the counter passed 1.0
  (`* 0.001` folded as `/ 1000.0f`, upstream spelling); `Voice::SetLpfFreq` sets `UPDATE_LPF` (3.7.4:
  `UPDATE_MIX`); `Voice::SetMainSend` clamps only the lower bound (3.7.4: `ut::Clamp(send, 0, 1)`).
- **Tool-driven `inline` (qualification, link-shaping)** on members upstream defines out of line in the same
  file whose callers in the unit expand them and of which the image has no copy: `Channel::GetSweepValue`
  (expanded into `Update`), `SequenceTrack::UpdateChannelRelease` (into `UpdateChannelLength`) and
  `SequenceTrack::StopAllChannel` (into `SetMute`). Without the keyword the unit also emits the out-of-line copy,
  which v20 refuses as an unbound function (`unresolved symbol '_ZNK2nw3snd8internal6driver7Channel13GetSweepValueEv'`,
  `…SequenceTrack14StopAllChannelEv`; packager probes). The same qualification as c049's `FrameHeap` members.
- **Output-shaping spellings** (commented in the source): `CurveLfo::Update` writes `m_IsNext` with an if/else of two
  stores (`m_IsNext = (m_Counter >= 1.0f);` keeps the constant 1 out of a register: MISMATCH from `+0x41`);
  `Voice::SetBiquadFilter` clamps with `nn::math::Clamp` (the plain template of `include/nn/math.h`, as in the
  accepted `RenderContext::ActivateFog`); with `nw::ut::Clamp` (inline) the float is compared with 1.0 as an
  integer (MISMATCH from `+0x0`).
- **Inline reader constructors.** `BankFileReader()`/`WaveArchiveFileReader()` are defined in their classes
  (`[INFERENCE]` form): the image's copies (`0x0014ee30`, `0x0014ee44`) are the element constructors of
  `SequenceSoundPlayer`'s reader arrays and sit with the other emitted inline constructors (`LoadItemInfo()`
  `0x0014d288`, `CurveLfo()` `0x001d9920`); the native constructor emits and owns them, as it does `LoadItemInfo()`.
  An out-of-line declaration would have needed native names on their accepted C views.
- **Unit split.** Upstream has one `snd_Channel.cpp`/`snd_SequenceSoundPlayer.cpp`; the retail copies are spread
  over the image. `Channel::Stop`/`UpdateSweep` are defined only in the `Update` unit (which expands them);
  the lane's second definition in the small-member unit is removed so that each bound function has one owner.
- Additional output-shaping qualifications: `CurveLfo` establishes the default range of one only
  after speed and delay; this source order affects code generation. `snd_Global.h` and
  `snd_MoveValue.h` mark the local inlining changes; the private parser readers and player TU
  split are described separately. No helper or uncredited constructor earns extra bytes.
- The sound player carries the four reader pairs by value, in addition to its callback subobject,
  variable arrays, 16 track pointers and allocator. The track has four independent LFO parameter
  blocks, targets, a second volume ramp and separate parser/mute state; see the three layouts in
  `snd_SequenceSoundPlayer.h`, `snd_SequenceTrack.h` and `snd_Channel.h`. The C mirrors expose
  only evidenced clients and do not provide these native methods.
- `BiquadFilterType`: the landed units store `0` (`Channel::InitParam`, retail; 3.7.4 stores `-1`) and `0`
  (`SequenceTrack::InitParam`, upstream literal); both are literals at the upstream sites, and `0` equals the
  pinned `BIQUAD_FILTER_TYPE_INHERIT`. No landed unit uses `-1` or an enumerator; the retail `-1`-means-inherit
  evidence is in the excluded `SequenceTrack::UpdateChannelParam`. The enum is unchanged.

## Preserved behavior (`ORIGINAL BUG:`)

The c048 rule applies even when no valid game data is known to trigger a malformed input.

- `SequenceTrack::GetVariablePtr` (`func_00169f9c`) and `SequenceSoundPlayer::GetVariablePtr` (`func_0016504c`): a
  negative `varNo` passes the signed bound check and the address that many entries before the array is returned.
  `[INFERENCE]` not supplied by the program: `MmlParser::GetVariablePtr` passes a byte operand read from the
  sequence data (the track path subtracts 32 only for `[32, 48)`), `CallSequenceUserprocCallback` passes 0 and 16.
- `SequenceSoundPlayer::GetPlayerTrack` (`func_001512b8`): a negative `trackNo` passes the bound check and the word
  before `m_pTracks` is returned as a track. `[INFERENCE]` callers pass the open-track byte operand or the
  application's track number.
- `SequenceTrack::ChannelCallbackFunc` (`func_001d4db0`): with an empty channel list the unlink loop reads through
  a NULL channel. `[INFERENCE]` not reached: the members that empty the list (`FreeAllChannel`, `StopAllChannel`)
  first clear each channel's callback.
- `SequenceTrack::SetMute` (`func_001d51c0`), inlined `StopAllChannel`: `FreeChannel` clears
  the callback, not the allocation flag. On a pooled channel `Stop` can call the manager's free
  path (`0x00182994`), which runs the destructor before returning the object to the pool. The
  next link at `+0x1ac` is then read from an object whose lifetime has ended. Leaving its bits
  in the pool is not a lifetime guarantee. The order is retained, not repaired.
- `SetGlobalVariable` (`001513a8`): the release writer checks neither bound. A negative
  index or one above 15 writes outside the global halfword array.
- The note callback (`001d1c10`) checks the archive, not the byte index. Four or greater is out of
  range for both reader arrays. [INFERENCE] Valid streams and normal callers supply valid indices;
  `SequenceSoundHandle::SetTrackBankIndex` checks its argument but that is not a local check here.
- `MmlParser::ReadArg` (`00164efc`) has no end pointer. A truncated operand or an unterminated
  variable-length integer can run off the end. `ReadVar` also keeps accumulating after losing
  high bits. In random mode the product can wrap into the signed negative half before scaling;
  e.g. -32768 to 32767 and a random value of 32768 do not stay in range. These are preserved
  behaviors, not new checks or claims that ordinary game files trigger them.

## Names, dispatch and display of alias bindings

`config/names.json` adds 27 keys (22 functions, three data, two uncredited functions), updates four
unmatched kinds to functions and corrects the existing `FinishPlayer` evidence. No binding changes
address. The names describe library functions or data, not new project names. [INFERENCE] The
static member spelling for `Util::Singleton<HardwareManager>` follows the retail singleton ruling,
not the function-local static of the pin. The second name for `BasicSoundPlayer` construction at
`0017f458` and the existing `CurveLfo::GetValue` body at `0017e6c8` do not earn credit here.

The `SequenceTrack` type uses its existing table at `0022489c` (address point `002248a4`),
installed by its constructor and uncredited destructor `001d54b0`. This is a data binding,
not a new table emitted or credited here. No added explicit synthetic dispatch table.

| Symbol | Address | Kind | Change |
| --- | --- | --- | --- |
| `_ZN2nw3snd8internal13CurveLfoParam10InitializeEv` | `0x0017e818` | function | added |
| `_ZN2nw3snd8internal13CurveLfoParamC1Ev` | `0x001d3898` | function | added |
| `_ZN2nw3snd8internal14BankFileReaderC1Ev` | `0x0014ee30` | function | added |
| `_ZN2nw3snd8internal21WaveArchiveFileReaderC1Ev` | `0x0014ee44` | function | added |
| `_ZN2nw3snd8internal4Util9SingletonINS1_6driver15HardwareManagerEE10m_InstanceE` | `0x004b32c0` | data | added |
| `_ZN2nw3snd8internal6driver11SoundThread24UnregisterPlayerCallbackEPNS3_14PlayerCallbackE` | `0x0017e634` | function | added |
| `_ZN2nw3snd8internal6driver13SequenceTrack13ParseNextTickEb` | `0x001d4b88` | function | added |
| `_ZN2nw3snd8internal6driver13SequenceTrack14FreeAllChannelEv` | `0x001d4cb8` | function | added |
| `_ZN2nw3snd8internal6driver13SequenceTrack14GetVariablePtrEi` | `0x00169f9c` | function | added |
| `_ZN2nw3snd8internal6driver13SequenceTrack4OpenEv` | `0x0017e2bc` | function | added |
| `_ZN2nw3snd8internal6driver13SequenceTrack7SetMuteENS0_7SeqMuteE` | `0x001d51c0` | function | updated |
| `_ZN2nw3snd8internal6driver13SequenceTrack9InitParamEv` | `0x001d528c` | function | added |
| `_ZN2nw3snd8internal6driver13SequenceTrackC2Ev` | `0x001d540c` | function | added |
| `_ZN2nw3snd8internal6driver16BasicSoundPlayerC2Ev` | `0x0017f458` | unmatched_function | added |
| `_ZN2nw3snd8internal6driver19SequenceSoundPlayer12FinishPlayerEv` | `0x0017e35c` | function | updated |
| `_ZN2nw3snd8internal6driver19SequenceSoundPlayer14GetPlayerTrackEi` | `0x001512b8` | function | added |
| `_ZN2nw3snd8internal6driver19SequenceSoundPlayer14GetVariablePtrEi` | `0x0016504c` | function | added |
| `_ZN2nw3snd8internal6driver19SequenceSoundPlayer16m_GlobalVariableE` | `0x004b8984` | data | added |
| `_ZN2nw3snd8internal6driver19SequenceSoundPlayer28CallSequenceUserprocCallbackEtPNS2_13SequenceTrackE` | `0x001d88f0` | function | added |
| `_ZN2nw3snd8internal6driver19SequenceSoundPlayerC1Ev` | `0x0014d690` | function | updated |
| `_ZN2nw3snd8internal6driver19SequenceSoundPlayerC2Ev` | `0x0014d690` | function | added |
| `_ZN2nw3snd8internal6driver25MmlSequenceTrackAllocator9FreeTrackEPNS2_13SequenceTrackE` | `0x001d90c8` | function | added |
| `_ZN2nw3snd8internal6driver5Voice10SetLpfFreqEf` | `0x00150030` | function | added |
| `_ZN2nw3snd8internal6driver5Voice11SetMainSendEf` | `0x00150054` | function | added |
| `_ZN2nw3snd8internal6driver5Voice15SetBiquadFilterEif` | `0x001500bc` | function | added |
| `_ZN2nw3snd8internal6driver7Channel13SetSweepParamEfib` | `0x001d9220` | function | added |
| `_ZN2nw3snd8internal6driver7Channel4StopEv` | `0x00183758` | function | added |
| `_ZN2nw3snd8internal6driver7Channel6UpdateEb` | `0x0014f304` | function | updated |
| `_ZN2nw3snd8internal6driver7Channel9InitParamEPFvPS3_NS3_21ChannelCallbackStatusEjEj` | `0x001d96e8` | function | updated |
| `_ZN2nw3snd8internal8CurveLfo6UpdateEi` | `0x00151928` | function | added |
| `_ZNK2nw3snd8internal8CurveLfo8GetValueEv` | `0x0017e6c8` | unmatched_function | added |
| `_ZTVN2nw3snd8internal6driver13SequenceTrackE` | `0x0022489c` | data | added |

### Resolver-only cross-unit references

Object hashes checked against the fresh proof and seq 43. An edge is an undefined spelling in a
caller whose address resolves to a credited provider that does not define that spelling. Aggregate
**229 → 260**, 31 additions, none removed. The 36 rows touching the review include five existing
ones (four from `scene_12_exit_impl.cpp` and one from `001d995c`). The new ones are 13 address
spellings into C++ units and 18 already-bound library spellings (13 into `.c`, five into `.cpp`).
**No new name** supplies these edges. Do not treat the address-based build as validation of an
ordinary source link, or of ODR/ABI equivalence where a C view survives. In particular the list,
curve, scale, singleton and voice providers that keep those old spellings remain qualifications.

| Caller | Undefined symbol | Providing unit | Binding |
| --- | --- | --- | --- |
| `src/checkpoint10/func_0014d308.cpp` | `func_0014f304` | `src/nw4c/snd/snd_Channel_InitParam_Update.cpp` | address |
| `src/checkpoint10/func_001d5f1c.cpp` | `func_0017dae0` | `src/nw4c/snd/snd_Channel_Release_AllocChannel.cpp` | address |
| `src/checkpoint10/func_001d5f1c.cpp` | `func_0017daf8` | `src/nw4c/snd/snd_Channel_Release_AllocChannel.cpp` | address |
| `src/checkpoint10/func_001d5f1c.cpp` | `func_0017e634` | `src/nw4c/snd/snd_SoundThread_UnregisterPlayerCallback.cpp` | address |
| `src/game/scenes/scene_12_exit_impl.cpp` | `func_00176dc8` | `src/engine/scene/scene_select.c` | address |
| `src/game/scenes/scene_12_exit_impl.cpp` | `func_00176df4` | `src/engine/scene/scene_reset_display_layers.c` | address |
| `src/game/scenes/scene_12_exit_impl.cpp` | `func_00177084` | `src/engine/scene/scene_clear_display_layers.c` | address |
| `src/game/scenes/scene_12_exit_impl.cpp` | `func_00181b58` | `src/engine/scene/scene_set_screen_selection.c` | address |
| `src/nw4c/snd/snd_Channel_InitParam_Update.cpp` | `_ZN2nw3snd8internal4Util14CalcPitchRatioEi` | `src/checkpoint11/sound_scale_lookup-r3.cpp` | inherited |
| `src/nw4c/snd/snd_Channel_InitParam_Update.cpp` | `_ZN2nw3snd8internal4Util15CalcVolumeRatioEf` | `src/checkpoint11/sound_scale_lookup-r3.cpp` | inherited |
| `src/nw4c/snd/snd_Channel_InitParam_Update.cpp` | `_ZN2nw3snd8internal6driver14ChannelManager11GetInstanceEv` | `src/nw4c/snd/snd_ChannelManager_GetInstance.c` | inherited |
| `src/nw4c/snd/snd_Channel_InitParam_Update.cpp` | `_ZN2nw3snd8internal6driver5Voice14SetSurroundPanEf` | `src/nw4c/snd/snd_func_00150098.c` | inherited |
| `src/nw4c/snd/snd_Channel_InitParam_Update.cpp` | `_ZN2nw3snd8internal6driver5Voice4FreeEv` | `src/retries/func_00183550.cpp` | inherited |
| `src/nw4c/snd/snd_Channel_InitParam_Update.cpp` | `_ZN2nw3snd8internal6driver5Voice4StopEv` | `src/checkpoint11/intake-r7/nf191/func_001835b8.cpp` | inherited |
| `src/nw4c/snd/snd_Channel_InitParam_Update.cpp` | `_ZN2nw3snd8internal6driver5Voice6SetPanEf` | `src/nw4c/snd/snd_func_0017e6a4.c` | inherited |
| `src/nw4c/snd/snd_Channel_InitParam_Update.cpp` | `_ZN2nw3snd8internal6driver5Voice8SetPitchEf` | `src/nw4c/snd/snd_func_001501ec.c` | inherited |
| `src/nw4c/snd/snd_Channel_InitParam_Update.cpp` | `_ZN2nw3snd8internal6driver5Voice9SetFxSendENS0_6AuxBusEf` | `src/nw4c/snd/snd_func_00150210.c` | inherited |
| `src/nw4c/snd/snd_Channel_InitParam_Update.cpp` | `_ZN2nw3snd8internal6driver5Voice9SetVolumeEf` | `src/nw4c/snd/snd_func_0015024c.c` | inherited |
| `src/nw4c/snd/snd_Channel_Release_AllocChannel.cpp` | `_ZN2nw3snd8internal6driver14ChannelManager11GetInstanceEv` | `src/nw4c/snd/snd_ChannelManager_GetInstance.c` | inherited |
| `src/nw4c/snd/snd_Channel_Release_AllocChannel.cpp` | `_ZN2nw3snd8internal6driver5Voice11SetPriorityEi` | `src/nw4c/snd/snd_voice_func_00155148.c` | inherited |
| `src/nw4c/snd/snd_Channel_Release_AllocChannel.cpp` | `_ZN2nw3snd8internal6driver5Voice4FreeEv` | `src/retries/func_00183550.cpp` | inherited |
| `src/nw4c/snd/snd_MmlSequenceTrackAllocator_FreeTrack.cpp` | `_ZN2nw3snd8internal8PoolImpl8FreeImplEPv` | `src/wave8/func_0017f4f4.c` | inherited |
| `src/nw4c/snd/snd_SequenceSoundPlayer.cpp` | `_ZN2nw3snd8internal6driver11SoundThread11GetInstanceEv` | `src/wave4/func_00185d1c.c` | inherited |
| `src/nw4c/snd/snd_SequenceSoundPlayer_InvalidateData.c` | `func_0017e634` | `src/nw4c/snd/snd_SoundThread_UnregisterPlayerCallback.cpp` | address |
| `src/nw4c/snd/snd_SequenceTrack.cpp` | `_ZN2nw3snd8internal10CurveAdshr10SetReleaseEi` | `src/wave7/func_0016a204.c` | inherited |
| `src/nw4c/snd/snd_SequenceTrack.cpp` | `_ZN2nw3snd8internal6driver5Voice5PauseEb` | `src/nw4c/snd/snd_func_0016a27c.c` | inherited |
| `src/nw4c/snd/snd_SoundThread_UnregisterPlayerCallback.cpp` | `_ZN2nw2ut8internal12LinkListImpl5eraseEPNS0_12LinkListNodeE` | `src/wave7/func_0018d868.c` | inherited |
| `src/nw4c/snd/snd_func_00150658.c` | `func_0017e634` | `src/nw4c/snd/snd_SoundThread_UnregisterPlayerCallback.cpp` | address |
| `src/nw4c/snd/snd_func_001d5bf4.c` | `func_0017dae0` | `src/nw4c/snd/snd_Channel_Release_AllocChannel.cpp` | address |
| `src/nw4c/snd/snd_func_001d9920.c` | `func_0017e818` | `src/nw4c/snd/snd_CurveLfo.cpp` | address |
| `src/nw4c/snd/snd_voice_state_init.c` | `func_0017e818` | `src/nw4c/snd/snd_CurveLfo.cpp` | address |
| `src/retries/func_001d5c10.c` | `func_0017e634` | `src/nw4c/snd/snd_SoundThread_UnregisterPlayerCallback.cpp` | address |
| `src/retries/func_001d8960.cpp` | `func_001d4cf4` | `src/nw4c/snd/snd_SequenceTrack.cpp` | address |
| `src/retries/func_001d995c.cpp` | `func_001383e8` | `src/nw4c/ut/ut_FrameHeap_Alloc_RecordState.cpp` | address |
| `src/wave13/func_0014b824.cpp` | `func_0014d690` | `src/nw4c/snd/snd_SequenceSoundPlayer_SequenceSoundPlayer.cpp` | address |
| `src/wave13/func_001d607c.cpp` | `func_001d540c` | `src/nw4c/snd/snd_SequenceTrack_SequenceTrack.cpp` | address |

## Review scope and fresh gates

Composed from the accepted ledger with these moves: **3,146 units**. All three full-build checks
passed (exact claimed functions, reconstructed code image, ExeFS code). The receipt used to generate
the following counts before preparation has SHA-256 `ae6a7fef150331b832a31d0469254f0c16e26d0579717ca03c8a026b1de5b692`.
Acceptance requires separate protected builds and two independent reviews.

- **115 review rows:** 45 functions in 11 candidate units (six new and 39 moved), three revised in
  place (500 B) and 67 unchanged removed-helper callers across 64 units (29,380 B). This is the
  same selected model pair; no transition-only rows. Reopening follows from header changes.
- Rechecked the freshly compiled objects with their recorded helper companions: **1,014 units**,
  1,087 functions across the candidate, revision, removed-helper and other consumer groups.
  The 959 units that include a changed header overlap the review: 23 in review (nine R1),
  935 other owners (972 functions) and one uncredited helper
  `src/models/object_registration/resource_service_lock.c`. Not additional credit. ARMCC layout
  assertions for manager and dispatch contracts pass separately under both game and middleware.
- `interfaces.py check --allow-unchecked-cpp`: 2,016 checked, 1,130 C++ unchecked;
  0 disagreements, 0 policy findings. The waiver needs the native and cross-view checks in this
  record; zero tool findings alone do not establish a C++ interface. Names check passed.
- `argcheck.py`: 3,272 functions, 103 issues in 60 functions (all outside the review rows),
  586 notes, 937 unchecked. No in-scope issue. All 21 notes on 14 in-scope functions concern
  declared inputs not observed within the local call window. Number of notes by function:
  `00112628` × 2, `00112b5c` × 2, `0017e634` × 1, `001a00f8` × 2, `001a3ee0` × 1, `001a8048` × 2, `001ab680` × 1, `001b8424` × 2, `001b8908` × 1, `001bbfc4` × 1, `001d4cf4` × 1, `001d540c` × 1, `001dfcb0` × 2, `001e6df8` × 2.
  - `0017e634` needs the manager even though its first input is not detected. Callers such as
    `00150658` and `001d5c10` supply the singleton returned by `00185d1c` directly; `FinishPlayer`
    uses the same receiver. The native list access needs both the manager and callback.
  - `001d4cf4` is `PauseAllChannel(bool)`. `001d8960` passes the child track and forwards its
    enable flag (`001d898c`). Both inputs are required. `001d540c` is reached from `001d607c` at
    `001d6080` with the incoming receiver unchanged. These are forwarding cases, not unused formals.
  - Remaining notes are on unchanged R1 callers. Keep the accepted declarations and their existing
    qualifications; no local absence of input setup is treated as proof of a narrower signature.

### Header closure

These rows count includers, not disjoint sets. All 22 changes, including new `nn/snd_aux.h`,
are counted using the actual compiler dependencies.

| Header | Including units | In review | Other credited | Helper |
| --- | --- | --- | --- | --- |
| `include/game/audio_voice.h` | 614 | 10 | 603 | 1 |
| `include/game/aux_effect.h` | 378 | 1 | 376 | 1 |
| `include/game/command_group.h` | 22 | 0 | 22 | 0 |
| `include/game/input_device.h` | 18 | 0 | 18 | 0 |
| `include/game/object_manager.h` | 49 | 2 | 47 | 0 |
| `include/game/scene_lifecycle.h` | 88 | 8 | 80 | 0 |
| `include/game/sequence.h` | 7 | 0 | 7 | 0 |
| `include/nn/os.h` | 285 | 11 | 274 | 0 |
| `include/nn/snd.h` | 196 | 12 | 184 | 0 |
| `include/nn/snd_aux.h` | 574 | 13 | 560 | 1 |
| `include/nw/snd/snd_BankFileReader.h` | 15 | 6 | 9 | 0 |
| `include/nw/snd/snd_Channel.h` | 10 | 10 | 0 | 0 |
| `include/nw/snd/snd_CurveLfo.h` | 11 | 11 | 0 | 0 |
| `include/nw/snd/snd_Global.h` | 194 | 12 | 182 | 0 |
| `include/nw/snd/snd_HardwareManager.h` | 10 | 10 | 0 | 0 |
| `include/nw/snd/snd_MmlParser.h` | 1 | 1 | 0 | 0 |
| `include/nw/snd/snd_MoveValue.h` | 12 | 10 | 2 | 0 |
| `include/nw/snd/snd_SequenceSoundPlayer.h` | 6 | 6 | 0 | 0 |
| `include/nw/snd/snd_SequenceTrack.h` | 6 | 6 | 0 | 0 |
| `include/nw/snd/snd_SoundThread.h` | 7 | 7 | 0 | 0 |
| `include/nw/snd/snd_Util.h` | 185 | 11 | 174 | 0 |
| `include/nw/snd/snd_WaveArchiveFileReader.h` | 21 | 6 | 15 | 0 |

## Linker and literal qualifications

The caller, site, rule, target and removed helper identities of the 343 functions with rewrites are
unchanged against the accepted build. The non-R1 rows here are `0017e358` → `0017e35c` at entry,
`0018290c` → `00182994` at `+0x84` (both `branchnop`), and the two folded Bank calls above.
There is no L1 anonymous literal, U1 removal or linker-section rewrite in the review units.

### Removed-helper (R1) callers

**QUALIFIED [INFERENCE]**. The 67 callers and 123 sites (70 `inline_insn`, 53 `inline_nop`)
reopen on header changes. Matching establishes the surviving effect, not that the selected helper
had that historical spelling or was outlined. No credit for the removed helpers.

The unchanged `func_0015f890` explicitly installs the `ItemPage` dispatch table at `00223508` (`func_00172f50`
consumes the destructor slot): qualified project-side table reconstruction, not proof of the historical C++ type or
a new native vtable alias. Inherited output-shaping qualifications of these rows (seq 37 list: `func_001a40bc`,
`func_001a0250`, `func_001b8c14`, `func_001de2c0`, `func_001616f8`, `func_001bc5ac`, `func_00179ad8`,
`func_001ddfb4`) are unchanged.

| Caller | Size | Source | Removed helper and call offsets |
| --- | --- | --- | --- |
| `func_0010be58` | 60 B | `src/models/func_0010be58/func_0010be58.c` | `result_failure_bits` (inline_insn: +0x24) |
| `func_00112628` | 36 B | `src/models/linear_buffer/func_00112628.c` | `InitializeLinearBufferAllocator` (inline_insn: +0xc) |
| `func_00112b5c` | 36 B | `src/models/linear_buffer/func_00112b5c.c` | `InitializeLinearBufferAllocator` (inline_insn: +0xc) |
| `func_001131d4` | 36 B | `src/models/linear_buffer/func_001131d4.c` | `InitializeLinearBufferAllocator` (inline_insn: +0xc) |
| `func_00134190` | 124 B | `src/wave20/func_00134190.cpp` | `destroy_text_writer_copy` (inline_nop: +0x60) |
| `func_001383e8` | 184 B | `src/nw4c/ut/ut_FrameHeap_Alloc_RecordState.cpp` | `frame_heap_release_lock` (inline_nop: +0x20); `frame_heap_release_unlock` (inline_nop: +0xac) |
| `func_0013f06c` | 164 B | `src/models/func_0013f06c/func_0013f06c_unbound.cpp` | `frame_heap_release_lock` (inline_nop: +0xc); `frame_heap_release_unlock` (inline_nop: +0x90) |
| `func_0013f110` | 140 B | `src/nw4c/ut/ut_FrameHeap_Alloc_RecordState.cpp` | `frame_heap_release_lock` (inline_nop: +0xc); `frame_heap_release_unlock` (inline_nop: +0x78) |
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

### Existing extensions and preserved defects in those callers

- **Extensions.** No new, moved or revised source unit uses an ARMCC extension (no `__forceinline`,
  `__inline`, `__declspec(noinline)`, `__softfp`, `__weak`, `__svc`, CP15 register, intrinsic or asm).
  `Channel::Update` keeps upstream's standard `register` keyword. Includers of `game/audio_voice.h` and the other
  modified game headers keep their accepted extensions unchanged (inventoried with their checkpoints); the
  reopened R1 callers with a direct `__forceinline` (`func_001b8908`, `func_001bdc7c`, `func_001c09e8`,
  `func_001e52a8`, `func_001b8424`) and `func_00214d18` (`__schedule_barrier()`) are QUALIFIED as before.
- The unchanged outside-review consumers also retain their extension qualifications. Direct-use
  inventory by source: `__forceinline` 36, `__inline` 11, `__schedule_barrier` six, `__declspec` one.
- The R1 sources and their companions retain **29** `ORIGINAL BUG:` annotations; triggers remain
  at the source sites. Counts below group annotations by source, not distinct failure paths.

| Unchanged caller(s) or companion | Labels |
| --- | --- |
| `func_001b8424` | 3 |
| `func_001e52a8` | 1 |
| `func_00179ad8` | 1 |
| `func_001690a8` | 1 |
| `func_001ddfb4` | 1 |
| `func_001ba338` | 1 |
| `func_001a8224` | 1 |
| `func_001ab680` | 1 |
| `func_001686dc` | 3 |
| `func_001616f8` | 1 |
| `func_0015f8f0` | 3 |
| `func_001e30a0` | 1 |
| `func_001dfcb0` | 2 |
| `func_001c09e8` | 1 |
| `func_001a2814`, `func_001a3ee0` | 1 |
| `func_001ddde4` | 2 |
| `func_001e0afc` | 1 |
| `func_00169018` | 1 |
| `func_001383e8`, `func_0013f110` | 3 |
