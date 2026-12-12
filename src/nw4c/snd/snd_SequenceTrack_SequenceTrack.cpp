/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_SequenceTrack.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-11: the SequenceTrack constructor against the retail SequenceTrack layout (0x134 bytes,
 *   include/nw/snd/snd_SequenceTrack.h); upstream statements. The unit also emits the out-of-line copy of
 *   the inline CurveLfoParam constructor (0x001d3898), the element constructor of the four LFO sets.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/snd/snd_SequenceTrack.h>

namespace nw {
namespace snd {
namespace internal {
namespace driver {

SequenceTrack::SequenceTrack():
    m_OpenFlag(false),
    m_pSequenceSoundPlayer(NULL),
    m_pChannelList(NULL)

{
    InitParam();
}

} // namespace driver
} // namespace internal
} // namespace snd
} // namespace nw
