/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_Channel.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-11: Release, NoteOff, VoiceCallbackFunc, AllocChannel, SetSweepParam and FreeChannel
 *   against the retail Channel layout (include/nw/snd/snd_Channel.h); upstream statements unchanged,
 *   debug assertions omitted.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/snd/snd_Channel.h>
#include <nw/snd/snd_Util.h>
#include <nw/snd/snd_VoiceManager.h>
#include <nw/snd/snd_ChannelManager.h>
#include <nw/snd/snd_Global.h>

namespace nw {
namespace snd {
namespace internal {
namespace driver {

void Channel::Release()
{
    if (m_CurveAdshr.GetStatus() != CurveAdshr::STATUS_RELEASE)
    {
        if (m_pVoice != NULL)
        {
            if (!m_ReleasePriorityFixFlag)
            {
                m_pVoice->SetPriority(Channel::PRIORITY_RELEASE);
            }
        }
        m_CurveAdshr.SetStatus(CurveAdshr::STATUS_RELEASE);
    }
    m_PauseFlag = false;
}

void Channel::NoteOff()
{
    if (m_IsIgnoreNoteOff)
        return;

    Release();
}

void Channel::VoiceCallbackFunc(Voice* voice,
    Voice::VoiceCallbackStatus status, void* arg)
{
    ChannelCallbackStatus chStatus = CALLBACK_STATUS_FINISH;
    switch (status)
    {
    case Voice::CALLBACK_STATUS_FINISH_WAVE:
        chStatus = CALLBACK_STATUS_FINISH;
        voice->Free();
        break;
    case Voice::CALLBACK_STATUS_CANCEL:
        chStatus = CALLBACK_STATUS_CANCEL;
        voice->Free();
        break;
    case Voice::CALLBACK_STATUS_DROP_VOICE:
        chStatus = CALLBACK_STATUS_DROP;
        break;
    case Voice::CALLBACK_STATUS_DROP_DSP:
        chStatus = CALLBACK_STATUS_DROP;
        break;
    }

    Channel*channel = static_cast<Channel*>(arg);

    if (channel->m_Callback != NULL)
    {
        channel->m_Callback(channel, chStatus, channel->m_CallbackData);
    }

    channel->m_pVoice = NULL;
    channel->m_PauseFlag = false;
    channel->m_ActiveFlag = false;

    channel->m_AllocFlag = false;
    ChannelManager::GetInstance().Free( channel );
}

Channel* Channel::AllocChannel(int voiceChannelCount, int priority,
    Channel::ChannelCallback callback, u32 callbackData)
{
    Channel* channel = ChannelManager::GetInstance().Alloc();
    if (channel == NULL)
    {
        return NULL;
    }
    channel->m_AllocFlag = true;

    Voice* voice = VoiceManager::GetInstance().AllocVoice(voiceChannelCount, priority,
        VoiceCallbackFunc, channel);

    if (voice == NULL)
    {
        ChannelManager::GetInstance().Free(channel);
        return NULL;
    }

    channel->m_pVoice = voice;
    channel->InitParam(callback, callbackData);

    return channel;
}

void Channel::SetSweepParam(f32 sweepPitch, int sweepTime, bool autoUpdate)
{
    m_SweepPitch = sweepPitch;
    m_SweepLength = sweepTime;
    m_AutoSweep = autoUpdate;
    m_SweepCounter = 0;
}

void Channel::FreeChannel(Channel* channel)
{
    if (channel == NULL)
        return;

    channel->m_Callback = NULL;
    channel->m_CallbackData = 0;
}

} // namespace driver
} // namespace internal
} // namespace snd
} // namespace nw
