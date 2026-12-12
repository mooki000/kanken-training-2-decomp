/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_Voice.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-12: retail start and pause sync bits, interpolation
 * selector and single-channel drop handling. Use the existing SDK wrappers.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_VoiceManager.h>

namespace nw { namespace snd { namespace internal { namespace driver {

Voice::Voice() :
    m_Callback(NULL),
    m_IsActive(false),
    m_IsStart(false),
    m_IsStarted(false),
    m_IsPause(false),
    m_SyncFlag(0)
{
    for (int i = 0; i < CHANNEL_MAX; i++)
        m_pHardwareChannel[i] = NULL;
}

void Voice::Start()
{
    m_IsStart = true;
    m_IsPause = false;
    m_SyncFlag |= UPDATE_START;
}

// Tool-driven inline: retail folds the hardware loop into Stop.
inline void Voice::StopAllHardwareChannel()
{
    for (int i = 0; i < m_ChannelCount; i++)
        if (m_pHardwareChannel[i] != NULL)
            func_001526b4(m_pHardwareChannel[i], HardwareChannel::STATE_STOP);
}

void Voice::Stop()
{
    if (m_IsStarted)
    {
        StopAllHardwareChannel();
        m_IsStarted = false;
    }
    m_IsPausing = false;
    m_IsPause = false;
    m_IsStart = false;
}

void Voice::Pause(bool flag)
{
    if (m_IsPause == flag)
        return;

    m_IsPause = flag;
    m_SyncFlag |= UPDATE_PAUSE;
}

void Voice::SetFxSend(AuxBus bus, f32 send)
{
    if (send < 0.0f)
        send = 0.0f;

    if (send == m_FxSend[bus])
        return;

    m_FxSend[bus] = send;
    m_SyncFlag |= UPDATE_MIX;
}

// [INFERENCE] Retail interpolation selector (declaration only in the pin).
void Voice::SetInterpolationType(u8 interpolationType)
{
    for (int i = 0; i < m_ChannelCount; i++)
    {
        if (m_pHardwareChannel[i] != NULL)
        {
            u32 type = 0;
            switch (interpolationType)
            {
            case 0: break;
            case 1: type = 1; break;
            case 2: type = 2; break;
            default: break;
            }
            func_001c59fc(m_pHardwareChannel[i], type);
        }
    }
}

SampleFormat Voice::GetFormat() const
{
    if (IsActive())
        return m_Format;
    return SAMPLE_FORMAT_PCM_S16;
}

void Voice::SdkVoiceDropCallbackFunc(nn::snd::CTR::Voice*, uptr userArg)
{
    // Inverse of the pointer-sized cookie conversion in Voice::Alloc.
    Voice* voice = reinterpret_cast<Voice*>(userArg);
    voice->m_pHardwareChannel[0] = NULL;
    voice->m_IsPause = false;
    voice->m_IsStart = false;
    voice->m_ChannelCount = 0;

    VoiceManager::GetInstance().FreeVoice(voice);
    // Retail clears active in both drop callbacks, not just the multi case.
    voice->m_IsActive = false;
    if (voice->m_Callback != NULL)
        voice->m_Callback(voice, CALLBACK_STATUS_DROP_DSP, voice->m_pCallbackData);
}

} } } }
