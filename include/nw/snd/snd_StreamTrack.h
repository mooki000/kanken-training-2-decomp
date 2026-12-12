/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream include/nw/snd/snd_StreamTrack.h
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-10-17: standalone UTF-8 and relative include normalization.
 * Modified 2026-12-12: retail stream channel stride and per-buffer ADPCM contexts.
 * GNU GPL version 3; see LICENSE.txt.
 */
#ifndef NW_SND_STREAM_TRACK_H_
#define NW_SND_STREAM_TRACK_H_

#include "../../nn/snd.h"
#include "snd_StreamSoundFileReader.h"

#include "snd_Voice.h"
#include "snd_Global.h"

namespace nw {
namespace snd {
namespace internal {
namespace driver {

struct StreamChannel
{
    // [INFERENCE] 0014bd20 constructs eight channels of stride 0x3c8;
    // 0014d2e4 constructs 32 buffers at +8. DSP parameters are per player.
    static const int WAVE_BUFFER_MAX = 32;

    StreamChannel();
    void AppendWaveBuffer(nn::snd::CTR::WaveBuffer* pBuffer, bool lastFlag);

    void* m_pBufferAddress;
    Voice* m_pVoice;
    nn::snd::CTR::WaveBuffer m_WaveBuffer[WAVE_BUFFER_MAX];
    nn::snd::CTR::AdpcmContext m_AdpcmContext[WAVE_BUFFER_MAX];
};


struct StreamTrack
{
public:
    bool m_ActiveFlag;

    StreamChannel* m_pChannels[Voice::CHANNEL_MAX];

    StreamSoundFileReader::TrackInfo m_TrackInfo;
    f32 m_Volume;
    f32 m_Pan;
    f32 m_SurroundPan;
};

} // namespace driver
} // namespace internal
} // namespace snd
} // namespace nw


#endif // NW_SND_STREAM_TRACK_H_

