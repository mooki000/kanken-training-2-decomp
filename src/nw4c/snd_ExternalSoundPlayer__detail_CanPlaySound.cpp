/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_ExternalSoundPlayer.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: selected detail_CanPlaySound (upstream body).
 * GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_ExternalSoundPlayer.h>

namespace nw {
namespace snd {
namespace internal {

bool ExternalSoundPlayer::detail_CanPlaySound(int startPriority)
{
    if (GetPlayableSoundCount() == 0)
    {
        return false;
    }
    if (GetPlayingSoundCount() >= GetPlayableSoundCount())
    {
        internal::BasicSound* dropSound = GetLowestPrioritySound();
        if (dropSound == NULL)
        {
            return false;
        }
        if (startPriority < dropSound->CalcCurrentPlayerPriority())
        {
            return false;
        }
    }

    return true;
}

} // namespace internal
} // namespace snd
} // namespace nw
