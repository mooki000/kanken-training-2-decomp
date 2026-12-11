/* SPDX-License-Identifier: GPL-3.0-only
 * Defines a member this project adds to include/nw/snd/snd_SoundArchiveFile.h (struct SoundArchiveFile::StreamSoundInfo),
 * a modified copy of the NintendoWare4Ctr upstream header at
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd (which does not declare this member)
 * Written for this project 2026-12-07 from the original's behaviour at 0x001f22e0: the record
 * exists when the reference offset is valid and its type is 0x2210. Replaces the accepted C
 * provider. [INFERENCE] member name. GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundArchiveFile.h>

namespace nw {
namespace snd {
namespace internal {

const SoundArchiveFile::StreamSoundExtension*
SoundArchiveFile::StreamSoundInfo::GetStreamSoundExtension() const
{
    if(toStreamSoundExtension.offset != Util::Reference::INVALID_OFFSET &&
       toStreamSoundExtension.typeId == 0x2210)
    {
        return reinterpret_cast<const StreamSoundExtension*>(
            ut::AddOffsetToPtr(this, toStreamSoundExtension.offset));
    }
    return NULL;
}

} // namespace internal
} // namespace snd
} // namespace nw
