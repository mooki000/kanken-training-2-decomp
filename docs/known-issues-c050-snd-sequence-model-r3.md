# c050-snd-sequence-model-r3 — sequence player, track and channel

**Base:** `c051-exam-controller-r2`, acceptance sequence 43, gates v1.25. Neither rejected
sound attempt is a source of credit. The only proposed additions are six functions for 1,912 B;
all other owners in this selection were already counted. The projection is **3,272/4,545 functions,
452,684/1,120,082 bytes**. No change to the compiler profiles, function boundaries or denominator.

## What changed since the second review

Both reviews at `c050-snd-sequence-model-r2` independently reproduced all 115 rows and rejected
the **source** contracts. In addition to the related provider and dispatch changes below:

- A-F01/B-F04: match the installed archive callback, including the real nested receiver and
  constructor back-reference, and the producer of the sequence setup record.
- B-F01/B-F06: carry one typed channel completion and one sample descriptor model through
  setup, stop, cancellation, wave completion and hardware notification.
- B-F02/B-F05: distinguish software completion from the SDK hardware callback; use the real
  pause flag, bus selector, stream context and queue buffer throughout those edges.
- B-F03/B-F12: replace the member selection and allocator entry contracts through the
  actual providers, including the pointer used after allocation.
- A-F02/B-F08: the constructor writes the ramp, not the bypass flag. Registration copies the
  initialized player flag before the first observed note. A-F04: preserve the 16-bit fade-duration rollover. A-F05: the parser and
  track must agree on the ten-entry stack.
- A-F03/B-F11: the const LFO getter can refresh its cache. A-F06/B-F09: separate the prefix and
  linkage witnesses from the four modulation loops. A-F07/B-F10: distinguish thread construction
  from initialization. B-F07: align both effect-tick elements and the C constructor view with
  the signed `nn::os::Tick` representation. Neither array initialization nor a zero proves the sign.
- B-F13: compare the advisory caller results against the accepted build using the same one-receipt procedure.
- B-F14: make the inherited assumptions in the reopened question-count helper explicit. This
  does not establish that a failing page or count occurs with retail data.

NW4C-derived sources and headers carry the project notices, modification notes and pinned
[15ddb56](https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd)
provenance; see `src/nw4c/LICENSE.txt` and `THIRD_PARTY.md`. Retail layout, split, inlining and
field-role inferences below are not a claim to recover the original source text or TU boundaries.

## New functions (`6`, `1,912 B`)

| Function | Size | Profile | Source | Native identity and notes |
| --- | ---: | --- | --- | --- |
| `func_0014f304` | 940 B | `middleware` | `src/nw4c/snd/snd_Channel_InitParam_Update.cpp` | `Channel::Update(bool)`, pinned `snd_Channel.cpp:112`. Retail: four LFOs (four loops over `MOD_COUNT`: pitch, pan, advancement and volume) and the volume `m_Velocity * m_Velocity * m_InstrumentVolume * …` in place of `m_InitVolume`. Calls the natively provided `Voice::SetLpfFreq`/`SetMainSend`/`SetBiquadFilter` and `CurveLfo::Update` (moves below) and the inherited `Voice` names (**Resolver-only cross-unit references**). Needs the `AuxBus` and `MoveValue` header facts (**Headers**). |
| `func_001d96e8` | 312 B | `middleware` | same unit | `Channel::InitParam(ChannelCallback, u32)`, pinned `:55`. Retail: `m_BiquadType = 0` (3.7.4: `-1`), two further cleared words, four LFO sets, no pan mode/curve stores, `m_InstrumentVolume`/`m_Velocity = 1.0f`. Reads the `HardwareManager` instance through `Util::Singleton` (**Headers**). |
| `func_001d51c0` | 196 B | `middleware` | `src/nw4c/snd/snd_SequenceTrack.cpp` | `SequenceTrack::SetMute(SeqMute)`, pinned `snd_SequenceTrack.cpp:421`, body unchanged; expands `StopAllChannel` (tool-driven `inline`, below). |
| `func_001d540c` | 160 B | `middleware` | `src/nw4c/snd/snd_SequenceTrack_SequenceTrack.cpp` | `SequenceTrack::SequenceTrack()` (C2; abstract class), pinned `:21`, body unchanged. Stores the vptr `0x002248a4` (vtable `0x0022489c`, bound as data; not emitted: the key function `~SequenceTrack` is not credited). |
| `func_0014d690` | 244 B | `middleware` | `src/nw4c/snd/snd_SequenceSoundPlayer_SequenceSoundPlayer.cpp` | `SequenceSoundPlayer::SequenceSoundPlayer()` (C1, C2 alias), pinned `snd_SequenceSoundPlayer.cpp:27`, with the retail initializers of the members after `m_TickCounter` (`m_IsInitialized`, `m_IsRegisterPlayerCallback`, both loader pointers) and the retail `ParserPlayerParam`/`LoadInfo` constructors. Calls the uncredited `BasicSoundPlayer::BasicSoundPlayer()` (`0x0017f458`, new native name; the address keeps its inherited game name `_ZN14SoundVoiceBaseC1Ev`). |
| `func_001d90c8` | 60 B | `middleware` | `src/nw4c/snd/snd_MmlSequenceTrackAllocator_FreeTrack.cpp` | `MmlSequenceTrackAllocator::FreeTrack(SequenceTrack*)`, pinned `snd_MmlSequenceTrackAllocator.cpp:23`, with the allocator pool operation. Allocation uses its exact typed external entry, not an invented key or an emitted table. |
| **Total (6)** | **1,912 B** | | | |

Names: `Update`, `InitParam`, `SetMute` and `SequenceSoundPlayer()` C1 were bound already (c043-r3, kind
`unmatched_function`); their kind becomes `function` and the evidence names the crediting unit. `SequenceTrack()`
C2, `SequenceSoundPlayer()` C2 and `FreeTrack` are new keys.

## Moved functions (86, 6,500 B; no new credit)

| Function | Extent | Previous owner | New owner | Profile |
| --- | --- | --- | --- | --- |
| `func_0014d308` | 56 B | `src/checkpoint10/func_0014d308.cpp` | `src/nw4c/snd/snd_ChannelManager_UpdateAllChannel.cpp` | `middleware` → `middleware` |
| `func_00183758` | 112 B | `src/nw4c/snd/snd_voice_stop.c` | `src/nw4c/snd/snd_Channel_InitParam_Update.cpp` | `game` → `middleware` |
| `func_001d9178` | 32 B | `src/nw4c/snd/snd_func_001d9178.c` | `src/nw4c/snd/snd_Channel_InitParam_Update.cpp` | `game` → `middleware` |
| `func_001d9580` | 360 B | `src/wave13/func_001d9580.cpp` | `src/nw4c/snd/snd_Channel_InitParam_Update.cpp` | `middleware` → `middleware` |
| `func_0017dae0` | 24 B | `src/nw4c/snd/snd_func_0017dae0.c` | `src/nw4c/snd/snd_Channel_Release_AllocChannel.cpp` | `game` → `middleware` |
| `func_0017daf8` | 68 B | `src/nw4c/snd/snd_func_0017daf8.c` | `src/nw4c/snd/snd_Channel_Release_AllocChannel.cpp` | `game` → `middleware` |
| `func_0018290c` | 136 B | `src/nw4c/snd/snd_func_0018290c.c` | `src/nw4c/snd/snd_Channel_Release_AllocChannel.cpp` | `game` → `middleware` |
| `func_001d9198` | 136 B | `src/wave13/func_001d9198.cpp` | `src/nw4c/snd/snd_Channel_Release_AllocChannel.cpp` | `middleware` → `middleware` |
| `func_001d9220` | 24 B | `src/nw4c/snd/snd_func_001d9220.c` | `src/nw4c/snd/snd_Channel_Release_AllocChannel.cpp` | `game` → `middleware` |
| `func_001d9530` | 80 B | `src/nw4c/snd/snd_func_001d9530.c` | `src/nw4c/snd/snd_Channel_Release_AllocChannel.cpp` | `game` → `middleware` |
| `func_001d94a0` | 144 B | `src/wave18/func_001d94a0.c` | `src/nw4c/snd/snd_Channel_Start.cpp` | `middleware` → `middleware` |
| `func_001551fc` | 12 B | `src/nw4c/snd/snd_func_001551fc.c` | `src/nw4c/snd/snd_Channel_WaveBuffer.cpp` | `game` → `game` |
| `func_001d911c` | 92 B | `src/nw4c/snd/snd_func_001d911c.c` | `src/nw4c/snd/snd_Channel_WaveBuffer.cpp` | `game` → `game` |
| `func_00151928` | 188 B | `src/nw4c/snd/snd_func_00151928.c` | `src/nw4c/snd/snd_CurveLfo.cpp` | `middleware` → `middleware` |
| `func_0017e818` | 48 B | `src/nw4c/snd/snd_func_0017e818.c` | `src/nw4c/snd/snd_CurveLfo.cpp` | `game` → `middleware` |
| `func_001d98f4` | 44 B | `src/nw4c/snd/snd_func_001d98f4.c` | `src/nw4c/snd/snd_CurveLfo.cpp` | `middleware` → `middleware` |
| `func_001d607c` | 24 B | `src/wave13/func_001d607c.cpp` | `src/nw4c/snd/snd_MmlSequenceTrack.cpp` | `game` → `game` |
| `func_001d9090` | 56 B | `src/wave13/func_001d9090.cpp` | `src/nw4c/snd/snd_MmlSequenceTrackAllocator.cpp` | `game` → `middleware` |
| `func_001f4784` | 8 B | `src/nw4c/snd/snd_counted_list_count.c` | `src/nw4c/snd/snd_MmlSequenceTrackAllocator.cpp` | `game` → `middleware` |
| `func_0014744c` | 44 B | `src/nw4c/snd/snd_SequenceSoundPlayer_InitGlobalVariables.c` | `src/nw4c/snd/snd_SequenceSoundPlayer.cpp` | `middleware` → `middleware` |
| `func_001512b8` | 20 B | `src/nw4c/snd/snd_func_001512b8.c` | `src/nw4c/snd/snd_SequenceSoundPlayer.cpp` | `game` → `middleware` |
| `func_001512fc` | 136 B | `src/nw4c/snd/snd_seq_player_set_track_param.cpp` | `src/nw4c/snd/snd_SequenceSoundPlayer.cpp` | `middleware` → `middleware` |
| `func_001513a8` | 20 B | `src/nw4c/snd/snd_SequenceSoundPlayer_SetGlobalVariable.c` | `src/nw4c/snd/snd_SequenceSoundPlayer.cpp` | `game` → `middleware` |
| `func_001514f4` | 144 B | `src/nw4c/snd/snd_seq_player_set_track_param.cpp` | `src/nw4c/snd/snd_SequenceSoundPlayer.cpp` | `middleware` → `middleware` |
| `func_0016504c` | 44 B | `src/nw4c/snd/snd_SequenceSoundPlayer_GetVariablePtr.c` | `src/nw4c/snd/snd_SequenceSoundPlayer.cpp` | `game` → `middleware` |
| `func_0017e35c` | 124 B | `src/wave12/func_0017e35c.cpp` | `src/nw4c/snd/snd_SequenceSoundPlayer.cpp` | `middleware` → `middleware` |
| `func_0017e3d8` | 124 B | `src/nw4c/snd/snd_seq_player_set_track_param.cpp` | `src/nw4c/snd/snd_SequenceSoundPlayer.cpp` | `middleware` → `middleware` |
| `func_001d88f0` | 112 B | `src/nw4c/snd/snd_SequenceSoundPlayer_CallCallback.c` | `src/nw4c/snd/snd_SequenceSoundPlayer.cpp` | `middleware` → `middleware` |
| `func_001d89ac` | 48 B | `src/sdk2/func_001d89ac.cpp` | `src/nw4c/snd/snd_SequenceSoundPlayer.cpp` | `middleware` → `middleware` |
| `func_0014d288` | 16 B | `src/nw4c/snd/snd_func_0014d288.c` | `src/nw4c/snd/snd_SequenceSoundPlayer_SequenceSoundPlayer.cpp` | `game` → `middleware` |
| `func_0014ee30` | 20 B | `src/nw4c/snd/snd_func_0014ee30.c` | `src/nw4c/snd/snd_SequenceSoundPlayer_SequenceSoundPlayer.cpp` | `game` → `middleware` |
| `func_0014ee44` | 24 B | `src/nw4c/snd/snd_func_0014ee44.c` | `src/nw4c/snd/snd_SequenceSoundPlayer_SequenceSoundPlayer.cpp` | `game` → `middleware` |
| `func_00151608` | 12 B | `src/nw4c/snd/snd_func_00151608.c` | `src/nw4c/snd/snd_SequenceSoundPlayer_SetSequenceUserprocCallback.cpp` | `game` → `game` |
| `func_0017e358` | 4 B | `src/wave4/func_0017e358.c` | `src/nw4c/snd/snd_SequenceSoundPlayer_Stop.cpp` | `game` → `game` |
| `func_001d3a20` | 120 B | `src/nw4c/snd/snd_wave_prepare_command.c` | `src/nw4c/snd/snd_SequenceSound_Setup.cpp` | `middleware` → `middleware` |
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
| `func_001d4ad4` | 8 B | `src/nw4c/snd/snd_func_001d4ad4.c` | `src/nw4c/snd/snd_SequenceTrackSetters.cpp` | `game` → `game` |
| `func_001d4b70` | 8 B | `src/nw4c/snd/snd_func_001d4b70.c` | `src/nw4c/snd/snd_SequenceTrackSetters.cpp` | `game` → `game` |
| `func_001d4b78` | 8 B | `src/wave8/func_001d4b78.cpp` | `src/nw4c/snd/snd_SequenceTrackSetters.cpp` | `game` → `game` |
| `func_001d4b80` | 8 B | `src/wave8/func_001d4b80.cpp` | `src/nw4c/snd/snd_SequenceTrackSetters.cpp` | `game` → `game` |
| `func_001d4cec` | 8 B | `src/nw4c/snd/snd_func_001d4cec.c` | `src/nw4c/snd/snd_SequenceTrackSetters.cpp` | `game` → `game` |
| `func_001d4d54` | 8 B | `src/wave8/func_001d4d54.cpp` | `src/nw4c/snd/snd_SequenceTrackSetters.cpp` | `game` → `game` |
| `func_001d51b8` | 8 B | `src/nw4c/snd/snd_func_001d51b8.c` | `src/nw4c/snd/snd_SequenceTrackSetters.cpp` | `game` → `game` |
| `func_001d5284` | 8 B | `src/nw4c/snd/snd_func_001d5284.c` | `src/nw4c/snd/snd_SequenceTrackSetters.cpp` | `game` → `game` |
| `func_001d5404` | 8 B | `src/nw4c/snd/snd_func_001d5404.c` | `src/nw4c/snd/snd_SequenceTrackSetters.cpp` | `game` → `game` |
| `func_001d3898` | 20 B | `src/nw4c/snd/snd_func_001d3898.c` | `src/nw4c/snd/snd_SequenceTrack_SequenceTrack.cpp` | `game` → `middleware` |
| `func_0017e634` | 12 B | `src/wave8/func_0017e634.c` | `src/nw4c/snd/snd_SoundThread_UnregisterPlayerCallback.cpp` | `game` → `game` |
| `func_00152f10` | 56 B | `src/nw4c/snd/snd_func_00152f10.c` | `src/nw4c/snd/snd_StreamChannel.cpp` | `game` → `game` |
| `func_0015475c` | 32 B | `src/nw4c/snd/snd_func_0015475c.c` | `src/nw4c/snd/snd_StreamChannel.cpp` | `game` → `game` |
| `func_001d7f5c` | 332 B | `src/nw4c/snd/snd_stream_sound_player_start.c` | `src/nw4c/snd/snd_StreamSoundPlayer_Voice.cpp` | `middleware` → `middleware` |
| `func_001d81ec` | 196 B | `src/nw4c/snd/snd_strm_player_finish.c` | `src/nw4c/snd/snd_StreamSoundPlayer_Voice.cpp` | `middleware` → `middleware` |
| `func_001d4864` | 112 B | `src/nw4c/snd/snd_func_001d4864.c` | `src/nw4c/snd/snd_Util_GetByteBySample.cpp` | `game` → `game` |
| `func_00149444` | 48 B | `src/nw4c/snd/snd_func_00149444.c` | `src/nw4c/snd/snd_Voice.cpp` | `game` → `game` |
| `func_00150210` | 60 B | `src/nw4c/snd/snd_func_00150210.c` | `src/nw4c/snd/snd_Voice.cpp` | `game` → `game` |
| `func_00154624` | 80 B | `src/nw4c/snd/snd_func_00154624.c` | `src/nw4c/snd/snd_Voice.cpp` | `game` → `game` |
| `func_0016a27c` | 32 B | `src/nw4c/snd/snd_func_0016a27c.c` | `src/nw4c/snd/snd_Voice.cpp` | `game` → `game` |
| `func_001835b8` | 92 B | `src/checkpoint11/intake-r7/nf191/func_001835b8.cpp` | `src/nw4c/snd/snd_Voice.cpp` | `game` → `game` |
| `func_001d4a48` | 100 B | `src/nw4c/snd/snd_func_001d4a48.c` | `src/nw4c/snd/snd_Voice.cpp` | `game` → `game` |
| `func_001d4aac` | 32 B | `src/nw4c/snd/snd_func_001d4aac.c` | `src/nw4c/snd/snd_Voice.cpp` | `game` → `game` |
| `func_001f2f2c` | 20 B | `src/nw4c/snd/snd_func_001f2f2c.c` | `src/nw4c/snd/snd_Voice.cpp` | `game` → `game` |
| `func_0015477c` | 112 B | `src/nw4c/snd/snd_voice_func_0015477c.c` | `src/nw4c/snd/snd_VoiceManager_DropLowestPriorityVoice.cpp` | `middleware` → `middleware` |
| `func_0017da08` | 40 B | `src/nw4c/snd/snd_voice_func_0017da08.c` | `src/nw4c/snd/snd_Voice_AppendWaveBuffer.cpp` | `sdk` → `sdk` |
| `func_0014ee5c` | 108 B | `src/nw4c/snd/snd_func_0014ee5c.c` | `src/nw4c/snd/snd_Voice_Drop.cpp` | `game` → `middleware` |
| `func_00154674` | 232 B | `src/checkpoint14/channel_drop.cpp` | `src/nw4c/snd/snd_Voice_Drop.cpp` | `middleware` → `middleware` |
| `func_00183550` | 104 B | `src/retries/func_00183550.cpp` | `src/nw4c/snd/snd_Voice_Drop.cpp` | `middleware` → `middleware` |
| `func_00150030` | 36 B | `src/nw4c/snd/snd_func_00150030.c` | `src/nw4c/snd/snd_Voice_SetLpfFreq_SetMainSend_SetBiquadFilter.cpp` | `game` → `middleware` |
| `func_00150054` | 68 B | `src/nw4c/snd/snd_func_00150054.c` | `src/nw4c/snd/snd_Voice_SetLpfFreq_SetMainSend_SetBiquadFilter.cpp` | `game` → `middleware` |
| `func_001500bc` | 104 B | `src/checkpoint10/func_001500bc.cpp` | `src/nw4c/snd/snd_Voice_SetLpfFreq_SetMainSend_SetBiquadFilter.cpp` | `sdk` → `middleware` |
| `func_001d49e8` | 12 B | `src/nw4c/snd/snd_voice_func_001d49e8.c` | `src/nw4c/snd/snd_Voice_WaveBuffer.cpp` | `game` → `game` |
| `func_001d5bf4` | 28 B | `src/nw4c/snd/snd_func_001d5bf4.c` | `src/nw4c/snd/snd_WaveSoundPlayer_Channel.cpp` | `game` → `game` |
| `func_001d5c50` | 60 B | `src/wave18/func_001d5c50.cpp` | `src/nw4c/snd/snd_WaveSoundPlayer_Channel.cpp` | `game` → `game` |
| `func_001d57e4` | 128 B | `src/nw4c/snd/snd_voice_state_init.c` | `src/nw4c/snd/snd_WaveSoundPlayer_Initialize.cpp` | `middleware` → `middleware` |
| `func_00156398` | 8 B | `src/sdk/snd/ndsp_voice_forward_00156398.c` | `src/sdk/snd/ndsp_voice_forward_00156398.cpp` | `game` → `game` |
| `func_0017da3c` | 36 B | `src/nw4c/snd/snd_func_0017da3c.c` | `src/sdk/snd/ndsp_wave_buffer_initialize.cpp` | `game` → `game` |

## Revisions in place (15, 1,816 B; no new credit)

| Function | Extent | Source | Profile |
| --- | --- | --- | --- |
| `func_00149474` | 32 B | `src/nw4c/snd/snd_func_00149474.c` | `game` |
| `func_0014bd78` | 56 B | `src/wave13/func_0014bd78.cpp` | `middleware` |
| `func_0014d2e4` | 36 B | `src/wave18/func_0014d2e4.cpp` | `game` |
| `func_0014de8c` | 4 B | `src/wave2/func_0014de8c.cpp` | `game` |
| `func_00153fec` | 24 B | `src/sdk/snd/ndsp_channel_alloc_handle.c` | `game` |
| `func_00164efc` | 336 B | `src/nw4c/snd/snd_MmlParser_ReadArg.cpp` | `middleware` |
| `func_0016a068` | 104 B | `src/wave4/func_0016a068.c` | `game` |
| `func_001c5918` | 24 B | `src/sdk2/func_001c5918.cpp` | `sdk` |
| `func_001c5994` | 8 B | `src/wave8/func_001c5994.cpp` | `game` |
| `func_001c599c` | 96 B | `src/checkpoint10/func_001c599c.cpp` | `game` |
| `func_001d1c10` | 132 B | `src/nw4c/snd/snd_SoundArchivePlayer_SequenceNoteOnCallback_NoteOn.cpp` | `middleware` |
| `func_001d5f1c` | 288 B | `src/checkpoint10/func_001d5f1c.cpp` | `middleware` |
| `func_001d603c` | 64 B | `src/checkpoint15/func_001d603c.cpp` | `game` |
| `func_001d9c74` | 44 B | `src/wave15/func_001d9c74.cpp` | `game` |
| `func_001de2c0` | 568 B | `src/game/question/question_prompt_header_init.c` | `game` |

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
  The archive owner is `0x118` bytes (`0013e020`). `00143964` stores its own address point at
  `+0`, the callback address point `00224530` at `+8` and the owner at `+0xc`. The two destructor
  cells of this nested table are null. The third cell `00224538` selects `001d1c10`. This is
  the nested callback itself, not a leading word and an unrelated two-pointer context. The
  owner supplies the archive at `+4`; initialization and teardown assign and clear that pointer.
  The callback checks availability before indexing the four 16-byte wave archive readers at
  player `+0xf4` and four 12-byte bank readers at `+0x134`. The external const Bank operation
  `001f2f60` takes those actual reader references and returns the channel, possibly null.
- [INFERENCE] Ordinary native placement emitted two live destructor entries for a table with
  neither cell present. The public nested receiver and header-defined inline override delegate to
  a single address-named implementation with the same typed inputs and result. It does not call
  the virtual back, install another table, change destructor declarations or force retention.
  This is a source-placement qualification. `001d2204` remains the separate primary deleting
  lifetime under its historical address binding: the native owner probe would introduce ten
  additional list clears (236 B instead of 40 B). No replacement destructor or list ABI is inferred.
- `001d1c94` passes owner `+8` to `001d3a20`. Command 13 carries the player at `+0x10`, then
  the three-word setup record (allocator, track mask, callback) by reference at `+0x14`, followed
  by the priority, release flag, user callback and context. `0014e928` consumes that record.
  `00151608` installs the user callback and context in the player. The embedded player starts at
  sound `+0x128` within the `0x2d8` stride; the observed `0x122..0x127` gap has no inferred role.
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

### Sequence method and allocator contracts

The twelve member-pointer entries beginning at `0021df3c` select the same `SequenceTrack`
subobject. `001512fc` uses the `+8` entry (`SetSilence(bool,int)`); `001514f4` uses `+0x38`
(`SetBiquadFilter(int,float)`). Neither abuses a bank setter or a different class type to model
the call. The float specialization and nine additional setters keep their existing addresses.
The two inferred transpose/velocity member names derive from the player declarations and the
signed and unsigned byte fields they store. The three parser command bounds previously grouped
together are not all stack guards. The depth checks at `001f3808` and `001f388c` guard the
track's ten entries. `001f3a3c` bounds another dispatch.

Setup uses the allocator at the archive's selected field, address point `00224a64`. Its count,
allocation and free entries at `+0x10`, `+8` and `+0x0c` share the same native receiver. The
first two destructor cells are null. The typed allocation entry returns a real pointer from the
pool: the old `void` result was wrong. `001d9090` constructs a `0x138` MML track (base `0x134`
plus a parser) and passes that pointer to the registration path above. `FreeTrack` reverses
this particular construction; the downcast is not a claim about arbitrary tracks. The proven
derived constructor uses `game`; the allocator uses `middleware` like `FreeTrack` (`game`
left four allocation differences). A typed external entry has narrow friend access; the count
entry calls the class-qualified inline function. No destructor or virtual slot is suppressed.

The explicit 96-byte **typed member-pointer** constant has twelve actual relocations. The two
isolated native selector bodies lacked the enclosing constant group and did not establish the
required offsets. Qualify all twelve methods and all three selectors (`001512fc`, `001514f4`,
`0017e3d8`) for the explicit group. Offsets below are hexadecimal; note the filter and range are
**not** in command order. Unmatched selector addresses are observations, not claims of credit.

| ID | driver call | player selector | PMF offset | method / destination |
|---|---|---|---|---|
|22|0014ea5c|0015121c|+00|001d51c0 SetMute(SeqMute)|
|23|0014ea78|001512fc|+08|001d4adc SetSilence(bool,int); +0x7b and attached channel ramps|
|24|0014ea90|001512cc|+10|001d5404 SetVolume(float); +8|
|25|0014eaa8|001512a0|+18|001d5284 SetPitch(float); +0xc|
|26|0014eac0|00151204|+20|001d51b8 SetPan(float); +0x10|
|27|0014ead8|001514dc|+28|001d4cec SetSurroundPan(float); +0x14|
|28|0014eaf0|001512e4|+30|001d4ad4 SetLpfFreq(float); +0x104|
|29|0014eb08|00151390|+40|001d4b70 SetPanRange(float); +0x18|
|30|0014eb28|001514f4|+38|001d4d48 SetBiquadFilter(int,float); signed type +0xfe, value +0x108|
|31|0014eb40|001513bc|+48|001d4b78 SetBankIndex(int); +0x83|
|32|0014eb58|00151458|+50|001d4b80 SetTranspose(s8); +0xf4|
|33|0014eb70|00151584|+58|001d4d54 SetVelocityRange(u8); +0xf0|

### Voice and hardware completion

`001d9198` supplies the native Channel handler and Channel as context. Both stream paths
(`00150778`, `00150cf8`) supply `00152f10` and an element of the array at player `+0x228`.
Manager `0017e500` forwards the pair to `00153960`, which installs it at Voice `+0xc/+0x10`.
The **software** callback uses `Voice*`, `Voice::VoiceCallbackStatus` and the context pointer.
Finish at `0014ee5c` supplies `FINISH_WAVE`, single and multiple hardware drops at `00154624`
and `00154674` supply `DROP_DSP`, and priority eviction at `0015477c` snapshots the pair before
stop/free and reports `DROP_VOICE`. Early drop during construction marks the allocation failure
instead. Stream completion or cancellation frees and clears the link; either drop only clears it.
The address-named static stream entry does not require a second player or virtual interface.

The **hardware** pair uses the hardware object and a pointer-sized unsigned cookie. On the two
allocation paths `00153960` passes the software Voice address via `00153fec` to `00154838`.
Hardware `+0x2c/+0x30` stores the pair. Eviction recovers it before release and invokes it with
the same cookie. This scalar round trip is not a conversion between function pointer types.
The `0x3c8` stream element contains 32 native `0x18` WaveBuffers starting at `+8`. The start,
append, SDK forwarding and finish paths use the same buffer, not an independent completion
counter. The queue reader keeps the last block only. [INFERENCE] The final `0xc0` bytes hold
the per-block ADPCM contexts.

`00150210` takes `AuxBus` and `f32`; both active callers supply the byte selector. `0016a27c`
takes `bool`, as do the corresponding inline Channel operation and its callers. `+0x17` is
the pause bit, not a signed cached stream status. `001d94a0` and `001d7f5c` use the retail
WaveInfo with the original loop start at `+0x14` and first channel at `+0x18`. `001d9238` and
`001d48d4` remain external. `0017e764` is still a void-returning pointer-only boundary between
an inherited pool view and the voice manager, without scalar or callback arguments. The global
linked-list implementation is unchanged. `001d8960` similarly retains its pointer view; the
boolean pause contract agrees on both sides.

### Channel completion and wave descriptors

B-F01/B-F06. `Channel::InitParam` installs the callable and context at `+0x1a0/+0x1a4`.
Stop, update, the Voice completion handler and data cancellation now use one contract:
`Channel*`, `Channel::ChannelCallbackStatus`, `u32`. Cancellation is status 3, **not** a drop.
The data invalidator clears the callback before stopping. Registration through `001d9198`,
sequence callback `001d4db0` and wave callback `001d5bf4` agree, without a cast between
function types. The 32-bit wave context recovers the original player passed by the installer.
`FINISH` releases the channel; every status clears player `+0x9c`. The shared `W15iWavePlayer`
occupies `0xc4` bytes at `+0x124` in the `0x1e8` owner. W15 lifetime `001d603c` retains its
existing non-callable address group, not a new table. Recovering the enclosing sound uses
ARMCC's address width and the observed offset, not pointer arithmetic outside a subobject.
The separate uncredited `001d5864` comparison needed a later reader layout and an alternative
`ut::Min` placement; it is evidence of the installer's argument order, not a new provider.

The channel constructor at `001d9820` installs address point `00224a80`, with both destructor
cells null and `001d9580` live. The ordinary virtual definition failed: there is no live D1 for U1.
T3 under v23 cannot establish removal of both destructors. Keep the real nested `Disposer`
and its inline destructor and use a typed address-named entry receiving `Channel::Disposer*`
and two `const void*` bounds, with explicit accessors and an inlined cancel operation. No changed
key, synthetic table, untyped receiver or second model. This is a qualified source placement.

Each of two channels has two `0x18` WaveBuffers. `+4` is an unsigned sample length; conversion at
`001d4864` uses the unsigned ADPCM quotient and remainder. At `+0x10` the signed mode is not a
boolean. `001d911c` updates the first buffer of each live channel if the mode differs. Cancellation
and pending-list traversal share the status byte at `+0x11` and link at `+0x14`. Notification
`001d911c` → `001d49e8` → `001c5994` → `001c599c` concerns an **already queued** buffer,
not the append path. Range comparisons use target addresses with the pinned offset utility.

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
| Effect ticks | `0x280` | Two 8-byte `nn::os::Tick` elements, C mirror `AudioCounter`, initialized by `0x00156dac` |
| Effect slots | `0x290` | Four 8-byte entries, not two wait counters; `0x001d5560` clears one word and a byte at `+4`, `0x0018362c` uses the slots and state. |

`nn/snd_aux.h` shares `AuxEffectSlot` and the callback type with the C view (`game/aux_effect.h`).
[INFERENCE] The slot field names and callback roles.
The C filter entries remain opaque pointers: no filter methods are dispatched through them.

`BasicSoundPlayer` uses the pinned `PanMode` and `PanCurve` members, **not** a retail integer retype.
The frozen compiler already gives both one byte at `PlayerParamSet+0x20/+0x21`, extent `0x2c`.
The base constructor at `0x0017f458` initializes the event at `+4` and all five flags starting at
`+0xc`; `001d8638` explicitly resets the first three and also calls `0016a068` to initialize the base state. The second base of the player
is at `+0x44`. The uncredited base constructor retains both `_ZN14SoundVoiceBaseC1Ev` (the C++
`SoundVoiceBase` view in `game/sound_voice.h`) and the native `BasicSoundPlayer` C2 name. Apart
from `BaseState`, this is another view of the same base, not a distinct object or another credit.

`InterCoreCriticalSection` is 12 bytes. The singleton getter `00185d1c` uses constructor `001807c0`.
`SoundThread::Initialize` (`001470c8`) passes the member at `+0x1c4` to the
mutex initializer `0x00195ec4` which initializes the lock and clears the next two words; the two
lists follow at `+0x1d0` and `+0x1dc` (`0x0017e634`, `0x0017e640`). The 8-byte `LightEvent`
size is independently checked by the base layout and its two initialized words.

`SequenceTrack::InitParam` does not initialize every byte of `ParserTrackParam`. In particular,
the store at `001d5444` is to `+0x94` in a ramp. Initialization writes `+0x78`, `+0x7a`
and `+0x7b`, **not** `+0x79`. `frontBypassFlag` has no constructor default. Its observed life is:

- `0017f4b8` initializes player `+0x2e` to false; player initialization `0016a0a0` clears it again.
  The archive command can update it at `0014e894` without a parser command.
- Setup (`00151658`) installs the track pointer at `001516f8`, sets its index, reads the current
  player flag at `00151704` and stores it at track `+0x79` at `00151708`. No callback or parser
  intervenes. A reallocated object takes this same path. This is a successful-registration
  argument, not a guarantee about null allocations, invalid indices or concurrent changes.
- Immediate and deferred preparation use registered track zero. Opening a track in the parser
  reuses an already registered object; it does not make a fresh object without the flag. A parser
  command at `001f3534` can override the value, and that override can persist across a reopen.
  The note read at `001d5194` therefore does **not** require such a command. No reachable
  uninitialized read was established on these paths.

The track filter is
signed, the channel filter at `+0x13e` unsigned. The C channel view agrees with that width and sign.

## Headers and residual C clients

| Header under `include/` | Evidence and qualifications |
| --- | --- |
| `nw/snd/snd_Channel.h` | Retail layout, `0x1b8` bytes: `m_StartOffsetSamples` (+0x78) and `m_OriginalLoopStartFrame` (+0x80) `[INFERENCE]` names, four `CurveLfo`s and targets (`MOD_COUNT` `[INFERENCE]` name), no `m_InitVolume`/`m_PanMode`/`m_PanCurve`, `m_InstrumentVolume`/`m_Velocity` (+0x198/+0x19c, `[INFERENCE]` names). API: `SetInitVolume` removed with its member; `SetLfoParam`/`SetLfoTarget` take the LFO index (`[INFERENCE]`); `SetPanMode`/`SetPanCurve` forward to the voice. Evidence: `InitParam` and `Update` constrain only the fields they touch. See also constructor `001d9820`, disposal `001d9580` and list use `0014d308`; no complete field-by-field identity is claimed. |
| `nw/snd/snd_CurveLfo.h` | `CurveLfoParam::curve`/`phase` in two of the padding bytes (`Initialize` `0x0017e818` clears them; `Update` reads `phase`; `GetValue` `0x0017e6c8` reads `curve`, checked here); `CurveLfo` `0x20` bytes with `mutable m_RandomValue` (+0x18; refreshed at `0017e738` by the const getter), `m_IsStart` (+0x1c), `m_IsNext` (+0x1d) set by the constructor. `[INFERENCE]` the five names. |
| `nw/snd/snd_MoveValue.h` | `GetValue` without the 3.7.4 conversions of the counter and frame count to `ValueType`. Evidence: with the 3.7.4 body `Channel::Update` MISMATCHes (0x3b0 vs 0x3ac bytes, 216 differing rows) and `SequenceTrack::SetSilence` too (0x9c vs 0x94, 19 rows); with this body both MATCH. This is evidence in credited functions, independent of the uncredited `MmlParser::CommandProc`. |
| `nw/snd/snd_Global.h` | `AuxBus` loses `AUX_BUS_NULL` (integrator ruling 2026-12-10). Evidence: with the enumerator the enum is a signed byte and `Channel::Update`'s `Voice::SetFxSend` arguments are sign-extended: MISMATCH from `+0x40`, 201 rows; without it MATCH. No unit used `AUX_BUS_NULL`. |
| `nw/snd/snd_Util.h` | `Util::Singleton` keeps its instance in a static data member `m_Instance` (`[INFERENCE]` name; integrator ruling 2026-12-10). Evidence: `HardwareManager` is built at `0x004b32c0` by its unit's static initializer `0x00215120` with no guard, and `Channel::InitParam` reads the object's byte at `+2` with no guard test. With the pinned function-local static the unit emits a guard and an `__aeabi_atexit` registration of `HardwareManager`'s destructor (probe: unresolved `_ZN2nw2ut8LinkListINS_3snd6FxBaseELl4EED1Ev`). |
| `nw/snd/snd_BankFileReader.h`, `nw/snd/snd_WaveArchiveFileReader.h` | Retail inline default constructors (above). The proposed `Finalize` declarations (`[INFERENCE]` names, no credited user) are not taken. |
| `nn/os.h` | `LightEvent` (8 bytes) and `InterCoreCriticalSection` (12 bytes) become sized classes of unnamed words with the member functions NW4C uses (integrator ruling 2026-12-10; policy comment updated). Evidence below. |
| `nw/snd/snd_SequenceSoundPlayer.h` | Retail `ParserPlayerParam` (`volume` a `MoveValue<u8,s16>`, constructor `InitValue(127)`) and the retail members after `m_TickCounter` up to `0x1b0` (reader arrays, state bytes, `StartInfo`, loader pointers to two forward-declared classes, `LoadInfo`); `GetBankFile` removed with `m_pBankFiles`. `[INFERENCE]` every new name. Evidence: `SequenceSoundPlayer()` MATCHes. |
| `game/audio_voice.h`, `game/aux_effect.h`, `game/command_group.h`, `game/input_device.h`, `game/scene_lifecycle.h` | Remove obsolete entry declarations and the superseded C views of the sequence track, LFO, stream, channel and callback. Keep only the C-facing state used by the surviving consumers. |
| `nw/snd/snd_SequenceTrack.h` | Retail parser layout, initialization caveat and signed filter discussed above. |
| `nn/snd.h`, `nn/snd_aux.h` | `WaveBuffer` is `0x18` bytes; the shared aux types live in the latter. `NN_SND_VOICE_NUM` is 24. |
| `game/object_manager.h`, `nw/snd/snd_SoundThread.h`, `nw/snd/snd_MmlParser.h`, `nw/snd/snd_HardwareManager.h` | See layout, callback and reader evidence. |
| `game/audio_channel.h`, `game/prefetch_stream.h`, `nw/snd/snd_StreamTrack.h` | Shared hardware channel and stream contracts. The hardware declaration is a prefix ending at the state pointer, not an allocation-size claim. |
| `nw/snd/snd_SoundArchivePlayer.h`, `nw/snd/snd_SoundInstanceManager.h`, `nw/snd/snd_SoundLoaderManager.h` | Instance managers at `+0x20/+0x6c/+0xb8`; loader managers at `+0x40/+0x8c`, size `0x2c`. Constructor `00143964` initializes ten list heads. `00148f70`, `00148bd0`, `00146a68` retain the allocation ranges, and `0014919c` walks the lists. The primary deleting entry limitation is described above. |

The C pool, operation and sound-thread views are still partial. The unregister calls at
`00150658` and `001d5c10` use the existing addresses, as does the earlier player invalidation
unit. The BasicSoundPlayer and ObjectManager views remain as described above. Neither the
archive owner's inherited address-only deletion view nor the non-owning prefix users are a
claim of a complete ordinary C++ link.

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
  the duplicate definition in the small-member unit is removed so that each bound function has one owner.
- Additional output-shaping qualifications: `CurveLfo` establishes the default range of one only
  after speed and delay; this source order affects code generation. `snd_Global.h` and
  `snd_MoveValue.h` mark the local inlining changes; the private parser readers and player TU
  split are described separately. No helper or uncredited constructor earns extra bytes.
- The sound player carries the four reader pairs by value, in addition to its callback subobject,
  variable arrays, 16 track pointers and allocator. The track has four independent LFO parameter
  blocks, targets, a second volume ramp and separate parser/mute state; see the three layouts in
  `snd_SequenceSoundPlayer.h`, `snd_SequenceTrack.h` and `snd_Channel.h`. The remaining C views do not provide these native methods.
- `BiquadFilterType`: the landed units store `0` (`Channel::InitParam`, retail; 3.7.4 stores `-1`) and `0`
  (`SequenceTrack::InitParam`, upstream literal); both are literals at the upstream sites, and `0` equals the
  pinned `BIQUAD_FILTER_TYPE_INHERIT`. No landed unit uses `-1` or an enumerator; the retail `-1`-means-inherit
  evidence is in the excluded `SequenceTrack::UpdateChannelParam`. The enum is unchanged.
- `00154674` retains the c014 split, a by-reference live channel count and a guarded loop.
  `0014ee5c` uses the nested finish test under `middleware`, not the previous `game` profile.
  `001835b8` expands the stop loop. `001d81ec` indexes buffers across the release; keeping a
  channel reference changed two rows. Start uses only the three demonstrated WaveInfo fields.
  These spellings are code-generation qualifications, not claims of exact historical source.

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
  `SequenceSoundHandle::SetTrackBankIndex` checks its argument but the parser at `001f31ac`
  stores a byte without the same bound. Neither is a check inside the callback.
- `MmlParser::ReadArg` (`00164efc`) has no end pointer. A truncated operand or an unterminated
  variable-length integer can run off the end. `ReadVar` also keeps accumulating after losing
  high bits. In random mode the product can wrap into the signed negative half before scaling;
  e.g. -32768 to 32767 and a random value of 32768 do not stay in range. These are preserved
  behaviors, not new checks or claims that ordinary game files trigger them.
- `SequenceTrack::SetSilence` (`001d4adc`) converts milliseconds to five-millisecond frames
  using unsigned addition before division. The attached channel stores only 16 bits. At 327675 ms
  this gives 65535 frames; 327676–327680 ms give 65536, stored as zero; 327681 ms gives one.
  With a zero counter and duration the move is already finished, rather than fading. The
  matching conversion is unchanged. This is independent of signed overflow.
- `func_001de2c0` (reopened R1): the subtitle builder assumes that the page lookup succeeds
  and that the count is at most 99. A null page is passed to an accessor which reads the page;
  a count of 100 produces a tens quotient of 10, outside the ten-pointer table. No claim of a
  game-data trigger. The matching operations are unchanged.
- `001d7f5c`: the prefetch setup (`00153cc4`) uses encoded channel counts and indices without
  constraining them to the two-link array. Stream start follows that count. A malformed track
  can overrun the links. The checked null voice is a separate condition.

## Names, dispatch and resolver-only cross-unit references

Relative to seq 43, `config/names.json` adds 56 keys (47 function, five unmatched function,
four data), updates six (including previous names that were uncredited) and **removes six**.
No retained address changes. At `0014d2e4` and `0014de8c`, the StreamChannel and WaveBuffer
constructor chains supersede the old unrelated runtime member and sound-element guesses.
`001c5994` is notification, not append. The removed names, with their former addresses:

- `_ZN13RuntimeMemberC1Ev` at `0014de8c`
- `_ZN13RuntimeMemberC2Ev` at `0014de8c`
- `_ZN17SoundVoiceElementC1Ev` at `0014d2e4`
- `_ZN18RuntimeMemberOwnerC1Ev` at `0014d2e4`
- `_ZN18RuntimeMemberOwnerC2Ev` at `0014d2e4`
- `nn_snd_Voice_AppendWaveBuffer` at `001c5994`

[INFERENCE] The spelling of `Util::Singleton<HardwareManager>` follows the retail singleton
ruling. The second name for `BasicSoundPlayer` construction at `0017f458` and the existing
`CurveLfo::GetValue` body at `0017e6c8` are not new credit. `SequenceTrack` uses its existing
table `0022489c` (address point `002248a4`), also installed by the uncredited destructor
`001d54b0`. No additional emitted vtable or synthetic tail. An unmatched import is not an
implementation. Added and updated bindings:

| Symbol | Address | Kind | Change |
| --- | --- | --- | --- |
| `_ZN2nn3snd3CTR10WaveBufferC1Ev` | `0x0014de8c` | function | added |
| `_ZN2nn3snd3CTR10WaveBufferC2Ev` | `0x0014de8c` | function | added |
| `_ZN2nn3snd3CTR20InitializeWaveBufferEPNS1_10WaveBufferE` | `0x0017da3c` | function | added |
| `_ZN2nw3snd8internal13CurveLfoParam10InitializeEv` | `0x0017e818` | function | added |
| `_ZN2nw3snd8internal13CurveLfoParamC1Ev` | `0x001d3898` | function | added |
| `_ZN2nw3snd8internal13SequenceSound5SetupEPNS1_6driver22SequenceTrackAllocatorEjPNS3_14NoteOnCallbackEhbPFvtPNS0_29SequenceUserprocCallbackParamEPvESA_` | `0x001d3a20` | function | added |
| `_ZN2nw3snd8internal14BankFileReaderC1Ev` | `0x0014ee30` | function | added |
| `_ZN2nw3snd8internal21WaveArchiveFileReaderC1Ev` | `0x0014ee44` | function | added |
| `_ZN2nw3snd8internal4Util9SingletonINS1_6driver15HardwareManagerEE10m_InstanceE` | `0x004b32c0` | data | added |
| `_ZN2nw3snd8internal6driver11SoundThread24UnregisterPlayerCallbackEPNS3_14PlayerCallbackE` | `0x0017e634` | function | added |
| `_ZN2nw3snd8internal6driver12VoiceManager23DropLowestPriorityVoiceEi` | `0x0015477c` | function | added |
| `_ZN2nw3snd8internal6driver13SequenceTrack12SetBankIndexEi` | `0x001d4b78` | function | added |
| `_ZN2nw3snd8internal6driver13SequenceTrack12SetTransposeEa` | `0x001d4b80` | function | added |
| `_ZN2nw3snd8internal6driver13SequenceTrack13ParseNextTickEb` | `0x001d4b88` | function | added |
| `_ZN2nw3snd8internal6driver13SequenceTrack14FreeAllChannelEv` | `0x001d4cb8` | function | added |
| `_ZN2nw3snd8internal6driver13SequenceTrack14GetVariablePtrEi` | `0x00169f9c` | function | added |
| `_ZN2nw3snd8internal6driver13SequenceTrack16SetVelocityRangeEh` | `0x001d4d54` | function | added |
| `_ZN2nw3snd8internal6driver13SequenceTrack4OpenEv` | `0x0017e2bc` | function | added |
| `_ZN2nw3snd8internal6driver13SequenceTrack7SetMuteENS0_7SeqMuteE` | `0x001d51c0` | function | updated |
| `_ZN2nw3snd8internal6driver13SequenceTrack9InitParamEv` | `0x001d528c` | function | added |
| `_ZN2nw3snd8internal6driver13SequenceTrackC2Ev` | `0x001d540c` | function | added |
| `_ZN2nw3snd8internal6driver13StreamChannel16AppendWaveBufferEPN2nn3snd3CTR10WaveBufferEb` | `0x0015475c` | function | added |
| `_ZN2nw3snd8internal6driver13StreamChannelC1Ev` | `0x0014d2e4` | function | added |
| `_ZN2nw3snd8internal6driver13StreamChannelC2Ev` | `0x0014d2e4` | function | added |
| `_ZN2nw3snd8internal6driver16BasicSoundPlayerC2Ev` | `0x0017f458` | unmatched_function | added |
| `_ZN2nw3snd8internal6driver16MmlSequenceTrackC1Ev` | `0x001d607c` | function | added |
| `_ZN2nw3snd8internal6driver16MmlSequenceTrackC2Ev` | `0x001d607c` | function | added |
| `_ZN2nw3snd8internal6driver19SequenceSoundPlayer12FinishPlayerEv` | `0x0017e35c` | function | updated |
| `_ZN2nw3snd8internal6driver19SequenceSoundPlayer13SetTrackParamIfEEvjMNS2_13SequenceTrackEFvT_ES6_` | `0x0017e3d8` | function | added |
| `_ZN2nw3snd8internal6driver19SequenceSoundPlayer14GetPlayerTrackEi` | `0x001512b8` | function | added |
| `_ZN2nw3snd8internal6driver19SequenceSoundPlayer14GetVariablePtrEi` | `0x0016504c` | function | added |
| `_ZN2nw3snd8internal6driver19SequenceSoundPlayer15SetTrackSilenceEmbi` | `0x001512fc` | function | added |
| `_ZN2nw3snd8internal6driver19SequenceSoundPlayer16m_GlobalVariableE` | `0x004b8984` | data | added |
| `_ZN2nw3snd8internal6driver19SequenceSoundPlayer20SetTrackBiquadFilterEjif` | `0x001514f4` | function | added |
| `_ZN2nw3snd8internal6driver19SequenceSoundPlayer27SetSequenceUserprocCallbackEPFvtPNS0_29SequenceUserprocCallbackParamEPvES6_` | `0x00151608` | function | added |
| `_ZN2nw3snd8internal6driver19SequenceSoundPlayer28CallSequenceUserprocCallbackEtPNS2_13SequenceTrackE` | `0x001d88f0` | function | added |
| `_ZN2nw3snd8internal6driver19SequenceSoundPlayerC1Ev` | `0x0014d690` | function | updated |
| `_ZN2nw3snd8internal6driver19SequenceSoundPlayerC2Ev` | `0x0014d690` | function | added |
| `_ZN2nw3snd8internal6driver25MmlSequenceTrackAllocator9FreeTrackEPNS2_13SequenceTrackE` | `0x001d90c8` | function | added |
| `_ZN2nw3snd8internal6driver5Voice10InitializeERKNS1_8WaveInfoEj` | `0x001d48d4` | unmatched_function | added |
| `_ZN2nw3snd8internal6driver5Voice10SetLpfFreqEf` | `0x00150030` | function | added |
| `_ZN2nw3snd8internal6driver5Voice11SetMainSendEf` | `0x00150054` | function | added |
| `_ZN2nw3snd8internal6driver5Voice15SetBiquadFilterEif` | `0x001500bc` | function | added |
| `_ZN2nw3snd8internal6driver5Voice16AppendWaveBufferEiPN2nn3snd3CTR10WaveBufferEb` | `0x0017da08` | function | added |
| `_ZN2nw3snd8internal6driver5Voice20SetInterpolationTypeEh` | `0x001d4a48` | function | added |
| `_ZN2nw3snd8internal6driver5Voice24SdkVoiceDropCallbackFuncEPN2nn3snd3CTR5VoiceEj` | `0x00154624` | function | added |
| `_ZN2nw3snd8internal6driver5Voice5StartEv` | `0x001d4aac` | function | added |
| `_ZN2nw3snd8internal6driver5VoiceC2Ev` | `0x00149444` | function | added |
| `_ZN2nw3snd8internal6driver7Channel13SetSweepParamEfib` | `0x001d9220` | function | added |
| `_ZN2nw3snd8internal6driver7Channel15SetBiquadFilterEif` | `0x001551fc` | function | added |
| `_ZN2nw3snd8internal6driver7Channel16AppendWaveBufferERKNS1_8WaveInfoEj` | `0x001d9238` | unmatched_function | added |
| `_ZN2nw3snd8internal6driver7Channel4StopEv` | `0x00183758` | function | added |
| `_ZN2nw3snd8internal6driver7Channel5StartERKNS1_8WaveInfoEij` | `0x001d94a0` | function | added |
| `_ZN2nw3snd8internal6driver7Channel6UpdateEb` | `0x0014f304` | function | updated |
| `_ZN2nw3snd8internal6driver7Channel8Disposer14InvalidateDataEPKvS6_` | `0x001d9580` | function | updated |
| `_ZN2nw3snd8internal6driver7Channel9InitParamEPFvPS3_NS3_21ChannelCallbackStatusEjEj` | `0x001d96e8` | function | updated |
| `_ZN2nw3snd8internal8CurveLfo5ResetEv` | `0x001d98f4` | function | added |
| `_ZN2nw3snd8internal8CurveLfo6UpdateEi` | `0x00151928` | function | added |
| `_ZNK2nw3snd8internal6driver4Bank6NoteOnERKNS1_14BankFileReaderERKNS1_21WaveArchiveFileReaderERKNS2_10NoteOnInfoE` | `0x001f2f60` | unmatched_function | added |
| `_ZNK2nw3snd8internal8CurveLfo8GetValueEv` | `0x0017e6c8` | unmatched_function | added |
| `_ZTVN2nw3snd8internal6driver13SequenceTrackE` | `0x0022489c` | data | added |
| `_ZTVN2nw3snd8internal6driver16MmlSequenceTrackE` | `0x0022495c` | data | added |

### Object-level alias accounting

An edge here is an undefined spelling that resolves by address to a credited object which does
not define that spelling. Fresh caller and provider objects compared with seq 43: **229 → 250**,
24 additions, three removals. Of the 29 edges touching review rows, five are retained. Seven
additions are address spellings into C++ units. The other 17 are **already-bound** library
spellings (13 into C and four into C++): none depends on an added name. Address resolution does
not establish an ordinary source link or ODR identity. The remaining manager, voice, curve,
list and pool view boundaries are qualified above and listed explicitly below. Removed edges:

- `src/retries/func_0014bd20.cpp` → `_ZN17SoundVoiceElementC1Ev` (`src/wave18/func_0014d2e4.cpp`)
- `src/wave13/func_001d9090.cpp` → `func_0017dfdc` (`src/nw4c/snd_InstancePool.cpp`)
- `src/wave18/func_001d94a0.c` → `func_001d2d68` (`src/nw4c/snd_CurveAdshr.cpp`)

| Caller | Undefined symbol | Providing unit | Binding |
| --- | --- | --- | --- |
| `src/checkpoint10/func_001d5f1c.cpp` | `func_0017e634` | `src/nw4c/snd/snd_SoundThread_UnregisterPlayerCallback.cpp` | address |
| `src/game/scenes/scene_12_exit_impl.cpp` | `func_00176dc8` | `src/engine/scene/scene_select.c` | address |
| `src/game/scenes/scene_12_exit_impl.cpp` | `func_00176df4` | `src/engine/scene/scene_reset_display_layers.c` | address |
| `src/game/scenes/scene_12_exit_impl.cpp` | `func_00177084` | `src/engine/scene/scene_clear_display_layers.c` | address |
| `src/game/scenes/scene_12_exit_impl.cpp` | `func_00181b58` | `src/engine/scene/scene_set_screen_selection.c` | address |
| `src/nw4c/snd/snd_Channel_InitParam_Update.cpp` | `_ZN2nw3snd8internal4Util14CalcPitchRatioEi` | `src/checkpoint11/sound_scale_lookup-r3.cpp` | inherited |
| `src/nw4c/snd/snd_Channel_InitParam_Update.cpp` | `_ZN2nw3snd8internal4Util15CalcVolumeRatioEf` | `src/checkpoint11/sound_scale_lookup-r3.cpp` | inherited |
| `src/nw4c/snd/snd_Channel_InitParam_Update.cpp` | `_ZN2nw3snd8internal6driver14ChannelManager11GetInstanceEv` | `src/nw4c/snd/snd_ChannelManager_GetInstance.c` | inherited |
| `src/nw4c/snd/snd_Channel_InitParam_Update.cpp` | `_ZN2nw3snd8internal6driver5Voice14SetSurroundPanEf` | `src/nw4c/snd/snd_func_00150098.c` | inherited |
| `src/nw4c/snd/snd_Channel_InitParam_Update.cpp` | `_ZN2nw3snd8internal6driver5Voice6SetPanEf` | `src/nw4c/snd/snd_func_0017e6a4.c` | inherited |
| `src/nw4c/snd/snd_Channel_InitParam_Update.cpp` | `_ZN2nw3snd8internal6driver5Voice8SetPitchEf` | `src/nw4c/snd/snd_func_001501ec.c` | inherited |
| `src/nw4c/snd/snd_Channel_InitParam_Update.cpp` | `_ZN2nw3snd8internal6driver5Voice9SetVolumeEf` | `src/nw4c/snd/snd_func_0015024c.c` | inherited |
| `src/nw4c/snd/snd_Channel_Release_AllocChannel.cpp` | `_ZN2nw3snd8internal6driver14ChannelManager11GetInstanceEv` | `src/nw4c/snd/snd_ChannelManager_GetInstance.c` | inherited |
| `src/nw4c/snd/snd_Channel_Release_AllocChannel.cpp` | `_ZN2nw3snd8internal6driver5Voice11SetPriorityEi` | `src/nw4c/snd/snd_voice_func_00155148.c` | inherited |
| `src/nw4c/snd/snd_MmlSequenceTrackAllocator.cpp` | `_ZNK2nw3snd8internal8PoolImpl9CountImplEv` | `src/nw4c/snd/snd_func_001f478c.c` | inherited |
| `src/nw4c/snd/snd_MmlSequenceTrackAllocator_FreeTrack.cpp` | `_ZN2nw3snd8internal8PoolImpl8FreeImplEPv` | `src/wave8/func_0017f4f4.c` | inherited |
| `src/nw4c/snd/snd_SequenceSoundPlayer.cpp` | `_ZN2nw3snd8internal6driver11SoundThread11GetInstanceEv` | `src/wave4/func_00185d1c.c` | inherited |
| `src/nw4c/snd/snd_SequenceSoundPlayer_InvalidateData.c` | `func_0017e634` | `src/nw4c/snd/snd_SoundThread_UnregisterPlayerCallback.cpp` | address |
| `src/nw4c/snd/snd_SequenceTrack.cpp` | `_ZN2nw3snd8internal10CurveAdshr10SetReleaseEi` | `src/wave7/func_0016a204.c` | inherited |
| `src/nw4c/snd/snd_SoundArchivePlayer_SequenceNoteOnCallback_NoteOn.cpp` | `_ZN2nw3snd8internal6driver11SoundThread11GetInstanceEv` | `src/wave4/func_00185d1c.c` | inherited |
| `src/nw4c/snd/snd_SoundThread_UnregisterPlayerCallback.cpp` | `_ZN2nw2ut8internal12LinkListImpl5eraseEPNS0_12LinkListNodeE` | `src/wave7/func_0018d868.c` | inherited |
| `src/nw4c/snd/snd_Voice.cpp` | `_ZN2nw3snd8internal6driver12VoiceManager9FreeVoiceEPNS2_5VoiceE` | `src/checkpoint12/intake-r29/final_existing_pool_release/pool_release.cpp` | inherited |
| `src/nw4c/snd/snd_Voice_Drop.cpp` | `_ZN2nw3snd8internal6driver12VoiceManager9FreeVoiceEPNS2_5VoiceE` | `src/checkpoint12/intake-r29/final_existing_pool_release/pool_release.cpp` | inherited |
| `src/nw4c/snd/snd_func_00150658.c` | `func_0017e634` | `src/nw4c/snd/snd_SoundThread_UnregisterPlayerCallback.cpp` | address |
| `src/nw4c/snd/snd_func_001d9920.c` | `func_0017e818` | `src/nw4c/snd/snd_CurveLfo.cpp` | address |
| `src/retries/func_001d5c10.c` | `func_0017e634` | `src/nw4c/snd/snd_SoundThread_UnregisterPlayerCallback.cpp` | address |
| `src/retries/func_001d8960.cpp` | `func_001d4cf4` | `src/nw4c/snd/snd_SequenceTrack.cpp` | address |
| `src/retries/func_001d995c.cpp` | `func_001383e8` | `src/nw4c/ut/ut_FrameHeap_Alloc_RecordState.cpp` | address |
| `src/wave13/func_0014b824.cpp` | `func_0014d690` | `src/nw4c/snd/snd_SequenceSoundPlayer_SequenceSoundPlayer.cpp` | address |

## Review scope and fresh gates

Composed from **seq 43**, the pre-prepare ledger has **3,122 units**. The full reconstruction
passed all three checks: exact credited functions, whole code image, compressed ExeFS code.
Local receipt SHA-256 `baee18acd9308893136a48f2f5fa2ef76d34acd5f5f98dadccdfafaf2b7da005`.
The protected builds and independent reviews are separate requirements.

- **173 review rows, 109 credited units:** 92 functions in 32 candidate units (six additions,
  86 moves, one candidate unit helper-only), 15 functions revised in place (1,816 B) and 66
  other removed-helper callers in 63 units (28,812 B). `001d1c10` and `001de2c0` are revised
  owners that also belong to the R1 set. The models are unchanged: `armlink5-inline-branchnop-v20` and
  `anonymous-string-records-v1`.
- Comparing fresh objects with their actual companions covers **2,433 units, 2,559 functions**.
  Of 2,426 distinct changed-header consumers, 102 are reviewed owners, 2,289 are other
  credited units (2,386 functions) and 35 are uncredited helpers, including the Bank unit.
  The other seven reviewed owners reopen under R1, not textual inclusion. No extra credit.
  Separate ARMCC probes passed in C and C++ under both `game` and `middleware` for the
  corresponding effects and hardware views; C++ also checks player, archive, stream,
  descriptor, callback, link, filter and variable-reader layouts.
- `interfaces.py check --allow-unchecked-cpp`: 1,983 checked, 1,139 C++ unchecked; no
  disagreement or policy finding. This is not an automatic C++ interface verdict.
- `argcheck.py`, one receipt on each side: **101 issues in 59 functions** (exit 2) on both
  seq 43 and this ledger. Identical by callee, issue, registers and observed site list. **No
  issue on any of the 173 reviewed functions.** Here 986 functions were unchecked, 1,044
  indirect sites unresolved; of 578 notes, the 22 notes on 14 reviewed functions were all
  declared inputs not observed in the local window. These are advisory, not proof of a
  narrower interface. Note counts: `00112628` × 2, `00112b5c` × 2, `0016a068` × 2, `0017e634` × 1, `001a00f8` × 2, `001a3ee0` × 1, `001a8048` × 2, `001ab680` × 1, `001b8424` × 2, `001b8908` × 1, `001bbfc4` × 1, `001d4cf4` × 1, `001dfcb0` × 2, `001e6df8` × 2.
  - At `001d8640`, `001d8638` passes the incoming player to `0016a068` to reset the base.
    The declaration and the definition both require the pointer. At `0017e634` the first input
    is the singleton result from `00185d1c`, forwarded directly by `00150658`, `001d5c10`
    and used in `FinishPlayer`. Unregister uses **both** the list and the link.
  - `001d4cf4` is `PauseAllChannel(bool)`; `001d8960` passes the track and forwards
    the enable flag. Remaining advisory notes are on the unchanged R1 units below.
    Existing issue sites on folded registration, guard release and display tails in the R1
    callers are not new inputs. See r2 B-F13; those accepted interfaces are retained.

### Header closure

Counts overlap. All 46 changes are included. `game/counted_list.h` no longer has any active
consumer in this ledger. Compiler dependencies, not textual search, determine this table.

| Header | Including units | In review | Other credited | Helper |
| --- | --- | --- | --- | --- |
| `include/game/audio_channel.h` | 804 | 51 | 751 | 2 |
| `include/game/audio_voice.h` | 579 | 16 | 562 | 1 |
| `include/game/aux_effect.h` | 379 | 2 | 376 | 1 |
| `include/game/command_group.h` | 22 | 1 | 21 | 0 |
| `include/game/counted_list.h` | 0 | 0 | 0 | 0 |
| `include/game/display_animation.h` | 30 | 0 | 30 | 0 |
| `include/game/functions.h` | 2335 | 101 | 2199 | 35 |
| `include/game/input_device.h` | 18 | 0 | 18 | 0 |
| `include/game/layout.h` | 14 | 1 | 13 | 0 |
| `include/game/object_manager.h` | 47 | 3 | 44 | 0 |
| `include/game/prefetch_stream.h` | 13 | 1 | 12 | 0 |
| `include/game/reset_reference.h` | 12 | 1 | 11 | 0 |
| `include/game/scene_lifecycle.h` | 80 | 8 | 72 | 0 |
| `include/game/sequence.h` | 5 | 0 | 5 | 0 |
| `include/game/service_runtime.h` | 370 | 2 | 367 | 1 |
| `include/game/sound_base_state.h` | 8 | 7 | 1 | 0 |
| `include/game/sound_runtime.h` | 143 | 14 | 129 | 0 |
| `include/game/sound_task.h` | 9 | 1 | 8 | 0 |
| `include/game/sound_track.h` | 98 | 8 | 90 | 0 |
| `include/game/sound_voice.h` | 4 | 0 | 4 | 0 |
| `include/game/wave_player.h` | 7 | 6 | 1 | 0 |
| `include/nn/os.h` | 316 | 30 | 285 | 1 |
| `include/nn/snd.h` | 235 | 39 | 195 | 1 |
| `include/nn/snd_aux.h` | 614 | 41 | 571 | 2 |
| `include/nw/snd/snd_Bank.h` | 2 | 1 | 0 | 1 |
| `include/nw/snd/snd_BankFileReader.h` | 18 | 8 | 9 | 1 |
| `include/nw/snd/snd_Channel.h` | 27 | 25 | 1 | 1 |
| `include/nw/snd/snd_CurveLfo.h` | 28 | 26 | 1 | 1 |
| `include/nw/snd/snd_DriverCommand.h` | 1 | 1 | 0 | 0 |
| `include/nw/snd/snd_Global.h` | 229 | 35 | 193 | 1 |
| `include/nw/snd/snd_HardwareManager.h` | 27 | 25 | 1 | 1 |
| `include/nw/snd/snd_MmlParser.h` | 2 | 2 | 0 | 0 |
| `include/nw/snd/snd_MmlSequenceTrackAllocator.h` | 3 | 3 | 0 | 0 |
| `include/nw/snd/snd_MoveValue.h` | 29 | 25 | 3 | 1 |
| `include/nw/snd/snd_SequenceSound.h` | 1 | 1 | 0 | 0 |
| `include/nw/snd/snd_SequenceSoundPlayer.h` | 8 | 8 | 0 | 0 |
| `include/nw/snd/snd_SequenceTrack.h` | 10 | 10 | 0 | 0 |
| `include/nw/snd/snd_SequenceTrackSetters.h` | 2 | 2 | 0 | 0 |
| `include/nw/snd/snd_SoundArchivePlayer.h` | 1 | 1 | 0 | 0 |
| `include/nw/snd/snd_SoundInstanceManager.h` | 2 | 2 | 0 | 0 |
| `include/nw/snd/snd_SoundLoaderManager.h` | 1 | 1 | 0 | 0 |
| `include/nw/snd/snd_SoundThread.h` | 9 | 9 | 0 | 0 |
| `include/nw/snd/snd_StreamTrack.h` | 13 | 3 | 10 | 0 |
| `include/nw/snd/snd_Util.h` | 216 | 30 | 185 | 1 |
| `include/nw/snd/snd_Voice.h` | 45 | 33 | 11 | 1 |
| `include/nw/snd/snd_WaveArchiveFileReader.h` | 24 | 8 | 15 | 1 |

## Linker and literal qualifications

343 function rows with rewrites; exactly **one** differs by site, rule, target or helper from
seq 43. At `001d1c10`, the prior two folds through `00125b54` are now R1 no-effect sites
`+0x3c` and `+0x70`, around the Bank call. [INFERENCE] The pinned Bank has an empty constructor
and destructor. Ordinary placement emits them in `snd_Bank.cpp` (four bytes per body; the
complete/base forms share each location), a helper-only unit. The inline alternative did not
supply independent removable bodies. The matching residue does not establish historical
placement. This unit claims **zero** functions and bytes. Other non-R1 sites in scope:

| Caller | Offset | Rule | Destination |
| --- | --- | --- | --- |
| `func_00156398` | `+0x4` | `branchnop` | `001563a0` |
| `func_00167284` | `+0x3c` | `inline_nop` | `00215ec4` |
| `func_0016e270` | `+0x70` | `inline_nop` | `00215ec4` |
| `func_0017e358` | `+0x0` | `branchnop` | `0017e35c` |
| `func_001819f4` | `+0x3c` | `inline_nop` | `00215ec4` |
| `func_0018290c` | `+0x84` | `branchnop` | `00182994` |
| `func_00185bfc` | `+0x3c` | `inline_nop` | `00215ec4` |
| `func_00185d1c` | `+0x3c` | `inline_nop` | `00215ec4` |
| `func_001916e8` | `+0x3c` | `inline_nop` | `00215ec4` |
| `func_001ae908` | `+0xb0` | `inline_insn` | `001670e4` |
| `func_001b48c8` | `+0x3c` | `inline_nop` | `00215ec4` |
| `func_001b6310` | `+0xb0` | `inline_insn` | `001670e4` |
| `func_001c21c8` | `+0x98` | `inline_nop` | `00215ec4` |
| `func_001c5918` | `+0x14` | `branchnop` | `001c5930` |
| `func_001c5994` | `+0x4` | `branchnop` | `001c599c` |
| `func_001eade0` | `+0xcc` | `inline_nop` | `00215ec4` |
| `func_001f4784` | `+0x4` | `branchnop` | `001f478c` |
| `func_00214d18` | `+0x24` | `inline_nop` | `00164ebc` |

### Removed-helper (R1) callers

**QUALIFIED [INFERENCE]**. 68 callers across 65 units, 125 sites (70 `inline_insn`,
55 `inline_nop`). Header changes reopen the dependency set, not just direct includers.
Matching proves the surviving effect, not that any particular helper was outlined or had
that historical spelling. No removed helper earns credit.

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
| `func_001d1c10` | 132 B | `src/nw4c/snd/snd_SoundArchivePlayer_SequenceNoteOnCallback_NoteOn.cpp` | `_ZN2nw3snd8internal6driver4BankC1Ev, _ZN2nw3snd8internal6driver4BankC2Ev` (inline_nop: +0x3c); `_ZN2nw3snd8internal6driver4BankD1Ev, _ZN2nw3snd8internal6driver4BankD2Ev` (inline_nop: +0x70) |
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
  inventory by source: `__forceinline` 103, `__inline` 45, `__schedule_barrier` 13, `__declspec` four.
  Three also use `__nop` (`archive_queue_wait_idle.c`, `archive_queue_thread_main.c`,
  `apt_close_session_and_unlock.c`), and `hwr_collect_candidates.c` uses `__attribute__((used))`.
  These are counts by form, not disjoint sets.
- The unchanged R1 sources and their companions retain **29** `ORIGINAL BUG:` annotations; triggers remain
  at the source sites. Counts below group annotations by source, not distinct failure paths. The two revised R1 units are covered in the main defect inventory above.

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

## Post-review corrections (seq 44)

Both isolated reviewers used GPT-6.3 Astra Max (OpenAI): independent reviews, not distinct model
families. Both returned `PASS_WITH_QUALIFICATIONS` after 173 independent comparisons apiece.
Reviewer A reported no findings. Reviewer B’s F01 (minor) is corrected above: all four omitted
extension users are unchanged consumers of `game/functions.h`, outside the mandatory review set.
No source, declaration, placement, selection or credit changed for this correction. The C++ and
removed-helper limitations still apply. The six new functions, not the moves, contribute 1,912 B.
