/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_SequenceSoundPlayer.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-11: the SequenceSoundPlayer constructor against the retail object layout (0x1b0 bytes,
 *   include/nw/snd/snd_SequenceSoundPlayer.h). Statements are the upstream ones unless a comment says
 *   "retail". The unit also emits the out-of-line copies of three inline constructors, the element
 *   constructors of its member arrays: LoadItemInfo (0x0014d288), BankFileReader (0x0014ee30) and
 *   WaveArchiveFileReader (0x0014ee44).
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/snd/snd_SequenceSoundPlayer.h>

#include <nw/snd/snd_SequenceTrack.h>

namespace nw {
namespace snd {
namespace internal {
namespace driver {

SequenceSoundPlayer::SequenceSoundPlayer()
: m_IsInitialized(false),               // retail
  m_IsRegisterPlayerCallback(false),   // retail
  m_pLoaderManager(NULL),               // retail
  m_pLoader(NULL)                       // retail
{
    for (int trackNo = 0; trackNo < TRACK_NUM_PER_PLAYER ; trackNo++)
    {
        m_pTracks[trackNo] = NULL;
    }
}

} // namespace driver
} // namespace internal
} // namespace snd
} // namespace nw
