/* SPDX-License-Identifier: GPL-3.0-or-later
 * Independently authored from uses in public NintendoWare4Ctr include/nw/snd/
 * and sources/libraries/snd/, commit 15ddb5632db5a6f0d2f46e3827fc78df468684bd.
 * No Nintendo SDK header consulted or copied. Channel/bus ordinal values are
 * inferred from NW4C's zero-based bus and four-channel array indexing; complete
 * candidate matching is required before any declaration is credited as ABI proof.
 */
#pragma once
#include "types.h"
#include "snd_aux.h"
#include "game/audio_channel.h"
/* Frame length attested by libctru's ndspSync capture count (zlib license),
 * commit 9b55eda44cf80b971503991e0c78f9bc8fe50425, source/ndsp/ndsp.c.
 * Project-owned SDK spelling; no libctru implementation or SDK code copied.
 * See src/nw4c/FACTS-HEADER-GAPS.json and LICENSE-LIBCTRU.txt.
 */
#define NN_SND_SAMPLES_PER_FRAME 160
/* Added 2026-12-11: voice count, spelled for nw::snd::internal::driver::HardwareManager's
 * SOUND_VOICE_COUNT (pinned snd_HardwareManager.h). The DSP mixes 24 voices (libctru ndsp, same
 * commit as above: 24 channels). Project-owned spelling; needed so that snd_HardwareManager.h compiles. */
#define NN_SND_VOICE_NUM 24
namespace nn { namespace snd { namespace CTR {
enum AuxBusId { AUX_BUS_A = 0, AUX_BUS_B = 1, AUX_BUS_NUM = 2, AUX_BUS_NULL = -1 };
enum ChannelIndex { CHANNEL_INDEX_FRONT_LEFT, CHANNEL_INDEX_FRONT_RIGHT,
    CHANNEL_INDEX_REAR_LEFT, CHANNEL_INDEX_REAR_RIGHT, CHANNEL_INDEX_NUM };
struct MixParam { f32 mainBus[CHANNEL_INDEX_NUM]; f32 auxBusA[CHANNEL_INDEX_NUM]; f32 auxBusB[CHANNEL_INDEX_NUM]; };
struct BiquadFilterCoefficients { s16 b0, b1, b2, a1, a2; };
struct AuxBusData { s32* frontLeft; s32* frontRight; s32* rearLeft; s32* rearRight; };
struct AdpcmParam { s16 coef[16]; };
struct AdpcmContext { u16 pred_scale; s16 yn1; s16 yn2; };
/* Retail: 0x18 bytes (2026-12-11), from image evidence only (no SDK header consulted).
 * nw::snd Channel keeps 2 x 2 of them at +0x00..+0x5f (its AdpcmContext arrays follow at +0x60;
 * Channel::InitParam 0x001d96e8 and Channel::Update 0x0014f304 MATCH natively with that layout), and
 * the CTR-SDK initializer at 0x0017da3c clears words at +0x00..+0x14 and the byte at +0x11.
 * Field names from the NW4C uses (pinned snd_Channel.cpp, snd_StreamSoundPlayer.cpp: bufferAddress,
 * sampleLength, pAdpcmContext, status with STATUS_FREE/STATUS_DONE); the offsets of those four are
 * from Channel::AppendWaveBuffer (0x001d9238: +0x00, +0x04, +0x08) and Channel::Disposer::InvalidateData
 * (0x001d9580: skips a buffer whose status byte at +0x11 is 0 or 3, the upstream STATUS_FREE /
 * STATUS_DONE test). [INFERENCE] The other names (userParam, loopFlag, bufferId, next) and the values
 * of STATUS_TODO / STATUS_PLAY. Modified 2026-12-12: [INFERENCE] unsigned sample count as used
 * by GetByteBySample, signed loop mode from 001d911c (not a bool); 001c599c follows +0x14 as
 * a pending-list link and checks the same status byte. Constructor at 0014de8c. */
struct WaveBuffer {
    enum Status { STATUS_FREE, STATUS_TODO, STATUS_PLAY, STATUS_DONE };
    // Constructed in the stream and channel arrays (0014d2e4, 001d9820).
    WaveBuffer();
    const void* bufferAddress;
    u32 sampleLength;
    const AdpcmContext* pAdpcmContext;
    uptr userParam;
    s8 loopFlag;
    Status status;
    u16 bufferId;
    WaveBuffer* next;
};
void InitializeWaveBuffer(WaveBuffer* buffer);
class FxDelay;
class FxReverb;
enum { VOICE_PRIORITY_NODROP = 255 };
void FlushDataCache(uptr address, size_t size);
void InvalidateDataCache(uptr address, size_t size);
} } }

extern "C" void func_00156398(AudioChannel* channel, nn::snd::CTR::WaveBuffer* buffer);
