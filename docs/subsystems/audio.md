# Audio

Covers the game's sound manager (`KanKenSound.bcsar`), BGM/voice stream playback, DSP service locking, and the integration layer above NintendoWare `nw::snd` and CTR-SDK `nn::ndsp`. Citations: [`docs/SUBSYSTEM_CITATIONS.md`](../SUBSYSTEM_CITATIONS.md#audio).

## RomFS audio assets

- Sound archive: `orig/romfs/audio/KanKenSound.bcsar` and `orig/romfs/audio/KanKenSound.csid`.
- 20 DSP-ADPCM streams under `orig/romfs/audio/stream/`:
  - 7 BGM tracks (`BGM01.dspadpcm.bcstm`–`BGM07.dspadpcm.bcstm`);
  - 13 character-voice clips (`CV002`–`CV105`, `CVI15`).

## Key anchors

| Address | Role | Evidence |
|---|---|---|
| `0x13DEC8` | `[INFERENCE] Audio_InitSoundArchive` | References `0x218F6C` (`"rom:/audio/KanKenSound.bcsar"`) and orchestrates 21 sound-archive/player setup callees (REA Ghidra 12.2) |
| `0x182210` / `0x182204` | `[INFERENCE] AudioService_Lock` / `Unlock` | Accepted `src/wave13/func_00182210.c` & `func_00182204.c`; lock/unlock `data_00242b0c` (`ResourceServiceState.lock_storage`) via `func_00145d3c` / `func_00145da8` |
| `0x125460`–`0x1F48A0` | `nw::snd` middleware | 80 named `nw::snd` functions in `config/names.json` (`SoundArchiveLoader`, `SoundArchiveFile`, `GroupFileReader`, `SequenceSoundFile`, `CurveAdshr`, `FxDelay`, `FxReverb`, `MemorySoundArchive`) |

## Headers & accepted footprint

Over 220 accepted `game`/`middleware` units include audio headers (`include/game/audio_voice.h` [127 units], `sound_format.h` [55], `stream_manager.h` [56], `sound_runtime.h` [33], `audio_dsp.h`, `aux_effect.h`, `biquad_filter.h`, `wave_player.h`, `sequence*.h`, plus 88 headers in `include/nw/snd/`).

## Target source folder

- `src/nw4c/snd/` for NintendoWare `nw::snd` classes;
- `src/sdk/snd/` for CTR-SDK `nn::ndsp` / `nn::snd` wrappers;
- `src/engine/audio/` for Imagineer's `KanKenSound` archive wrapper, BGM/CV playback controller, and service locks.
