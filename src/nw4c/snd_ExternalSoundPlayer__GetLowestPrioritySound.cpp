/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_ExternalSoundPlayer.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: selected GetLowestPrioritySound; the upstream `for` loop is written as
 * the equivalent `while` loop, the form whose block order reproduces the retail body.
 * GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_ExternalSoundPlayer.h>

namespace nw {
namespace snd {
namespace internal {

internal::BasicSound* ExternalSoundPlayer::GetLowestPrioritySound()
{
    int lowestPrio = BasicSound::PRIORITY_MAX + 1;
    BasicSound* pLowest = NULL;

    SoundList::Iterator it = m_SoundList.GetBeginIter();
    while (it != m_SoundList.GetEndIter())
    {
        int priority = it->CalcCurrentPlayerPriority();

        if (lowestPrio > priority)
        {
            pLowest = &*it;
            lowestPrio = priority;
        }
        ++it;
    }

    return pLowest;
}

} // namespace internal
} // namespace snd
} // namespace nw
