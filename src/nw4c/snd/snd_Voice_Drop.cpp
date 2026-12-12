/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_Voice.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-12: retail finish test and hardware state and release wrappers.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_VoiceManager.h>

namespace nw { namespace snd { namespace internal { namespace driver {

// [INFERENCE] The pin declares but does not define this test. Inline and
// nested guard preserve the retail StopFinished layout, unlike early exits.
inline bool Voice::IsPlayFinished() const
{
    if (m_pHardwareChannel[0] != NULL && m_pLastWaveBuffer != NULL)
    {
        nn::snd::CTR::WaveBuffer::Status status = m_pLastWaveBuffer->status;
        if (status != nn::snd::CTR::WaveBuffer::STATUS_TODO &&
            status != nn::snd::CTR::WaveBuffer::STATUS_PLAY)
            return true;
    }
    return false;
}

void Voice::StopFinished()
{
    if (m_IsActive && m_IsStarted && IsPlayFinished())
    {
        if (m_Callback != NULL)
            m_Callback(this, CALLBACK_STATUS_FINISH_WAVE, m_pCallbackData);
        m_IsStarted = false;
        m_IsStart = false;
    }
}

void Voice::Free()
{
    if (!m_IsActive)
        return;

    for (int i = 0; i < m_ChannelCount; i++)
    {
        HardwareChannel* channel = m_pHardwareChannel[i];
        if (channel != NULL)
        {
            func_001829d0(channel);
            m_pHardwareChannel[i] = NULL;
        }
    }
    m_ChannelCount = 0;
    VoiceManager::GetInstance().FreeVoice(this);
    m_IsActive = false;
}

// Output spelling retained from the accepted drop handler: pass the allocation
// state into the inlined handler and scan the live count by reference with a
// guarded do/while. The pin's direct for loop changes five allocation-loop rows.
static inline void drop_hardware_channel(bool allocating, Voice* voice, HardwareChannel* dropped)
{
    if (allocating)
    {
        voice->m_AllocateErrorFlag = true;
        const int& count = voice->m_ChannelCount;
        int i = 0;
        if (count > 0)
        {
            do
            {
                if (voice->m_pHardwareChannel[i] == dropped)
                {
                    voice->m_pHardwareChannel[i] = NULL;
                    return;
                }
            } while (++i < count);
        }
    }
    else
    {
        for (int i = 0; i < voice->m_ChannelCount; i++)
        {
            HardwareChannel* channel = voice->m_pHardwareChannel[i];
            if (channel == NULL)
                continue;
            if (channel != dropped)
            {
                func_001526b4(channel, HardwareChannel::STATE_STOP);
                func_001829d0(channel);
            }
            voice->m_pHardwareChannel[i] = NULL;
        }
    }

    voice->m_IsPause = false;
    voice->m_IsStart = false;
    voice->m_ChannelCount = 0;
    VoiceManager::GetInstance().FreeVoice(voice);
    voice->m_IsActive = false;
    if (voice->m_Callback != NULL)
        voice->m_Callback(voice, Voice::CALLBACK_STATUS_DROP_DSP, voice->m_pCallbackData);
}

void Voice::SdkVoiceDropCallbackFuncMulti(nn::snd::CTR::Voice* dropped, uptr userArg)
{
    // Inverse of the pointer-sized cookie conversion in Voice::Alloc.
    Voice* voice = reinterpret_cast<Voice*>(userArg);
    drop_hardware_channel(voice->m_IsAllocating, voice, dropped);
}

} } } }
