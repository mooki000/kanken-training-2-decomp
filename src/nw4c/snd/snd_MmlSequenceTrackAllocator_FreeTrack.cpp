/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_MmlSequenceTrackAllocator.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-11: FreeTrack only, against the retail SequenceTrack layout (0x134 bytes); upstream
 *   statements, debug assertion omitted. AllocTrack, the class's key function, is not defined here, so
 *   this unit emits no vtable.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/snd/snd_MmlSequenceTrackAllocator.h>

namespace nw {
namespace snd {
namespace internal {
namespace driver {

void MmlSequenceTrackAllocator::FreeTrack(SequenceTrack* track)
{
    track->SetSequenceSoundPlayer(NULL);

    m_TrackPool.Free(reinterpret_cast<MmlSequenceTrack*>(track));
}

} // namespace driver
} // namespace internal
} // namespace snd
} // namespace nw
