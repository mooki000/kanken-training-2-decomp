/* SPDX-License-Identifier: GPL-3.0-only
 * Defines a member this project adds to include/nw/snd/snd_SoundArchiveFile.h (struct SoundArchiveFile::StreamSoundInfo),
 * a modified copy of the NintendoWare4Ctr upstream header at
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd (which does not declare this member)
 * Written for this project 2026-12-07 from the original's behaviour at 0x001f22c4 (stream sound
 * records of archive version 0x02030100 and later): the track table exists when its reference has
 * type 0x0101. Replaces the accepted C provider. [INFERENCE] member name. GNU GPL v3; see
 * LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundArchiveFile.h>

namespace nw {
namespace snd {
namespace internal {

const void* SoundArchiveFile::StreamSoundInfo::GetTrackInfoTable() const
{
    if(toTrackInfoTable.typeId != 0x0101)
    {
        return NULL;
    }
    return ut::AddOffsetToPtr(this, toTrackInfoTable.offset);
}

} // namespace internal
} // namespace snd
} // namespace nw
