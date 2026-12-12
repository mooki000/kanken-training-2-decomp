/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_MmlSequenceTrackAllocator.cpp
 * and include/nw/snd/snd_MmlSequenceTrackAllocator.h
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-13: address-named entries for AllocTrack and GetAllocatableTrackCount.
 *   Defining the key function would emit a vtable with both eliminated destructors.
 *   Keep the real receiver, pool and virtual declarations, not a second table.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/snd/snd_MmlSequenceTrackAllocator.h>

namespace nw {
namespace snd {
namespace internal {
namespace driver {

extern "C" SequenceTrack* func_001d9090(MmlSequenceTrackAllocator* allocator, SequenceSoundPlayer* player)
{
    MmlSequenceTrack* track = allocator->m_TrackPool.Alloc();
    if (track != NULL)
    {
        track->SetSequenceSoundPlayer(player);
        track->SetMmlParser(allocator->GetMmlParser());
    }
    return track;
}

extern "C" int func_001f4784(const MmlSequenceTrackAllocator* allocator)
{
    return allocator->MmlSequenceTrackAllocator::GetAllocatableTrackCount();
}

} // namespace driver
} // namespace internal
} // namespace snd
} // namespace nw
