/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream include/nw/snd/snd_VoiceManager.h
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-12: [INFERENCE] body for the declaration missing from
 * snd_VoiceManager.cpp; unlike DSP drops this snapshots the callback before release.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_VoiceManager.h>

namespace nw { namespace snd { namespace internal { namespace driver {

int VoiceManager::DropLowestPriorityVoice(int priority)
{
    if (m_PrioVoiceList.IsEmpty())
        return 0;

    Voice* voice = &m_PrioVoiceList.GetFront();
    if (voice->GetPriority() > priority)
        return 0;

    int count = voice->GetPhysicalVoiceCount();
    Voice::VoiceCallback callback = voice->m_Callback;
    void* callbackData = voice->m_pCallbackData;
    voice->Stop();
    voice->Free();
    if (callback != NULL)
        callback(voice, Voice::CALLBACK_STATUS_DROP_VOICE, callbackData);
    return count;
}

} } } }
