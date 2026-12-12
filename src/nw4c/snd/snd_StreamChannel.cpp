/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_StreamTrack.cpp
 * and sources/libraries/snd/snd_StreamSoundPlayer.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-12: address-named static stream callback with retail context;
 * no player receiver. Omit debug assertions.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/snd/snd_StreamTrack.h>

namespace nw { namespace snd { namespace internal { namespace driver {

void StreamChannel::AppendWaveBuffer(nn::snd::CTR::WaveBuffer* buffer, bool lastFlag)
{
    if (m_pVoice != NULL)
        m_pVoice->AppendWaveBuffer(0, buffer, lastFlag);
}

// [INFERENCE] Both stream allocation paths (00150778 and 00150cf8) pass
// the channel itself as VoiceManager::AllocVoice's callback context.
extern "C" void func_00152f10(Voice* voice, Voice::VoiceCallbackStatus status, void* arg)
{
    StreamChannel* channel = static_cast<StreamChannel*>(arg);
    switch (status)
    {
    case Voice::CALLBACK_STATUS_FINISH_WAVE:
    case Voice::CALLBACK_STATUS_CANCEL:
        voice->Free();
        channel->m_pVoice = NULL;
        break;
    case Voice::CALLBACK_STATUS_DROP_VOICE:
    case Voice::CALLBACK_STATUS_DROP_DSP:
        channel->m_pVoice = NULL;
        break;
    }
}

} } } }
