/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_SoundArchiveFile.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: selected SoundInfo::GetStreamSoundInfo; body unchanged (the assertion is
 * empty in this build). Replaces the accepted C provider. GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundArchiveFile.h>

namespace nw {
namespace snd {
namespace internal {

const SoundArchiveFile::StreamSoundInfo&
SoundArchiveFile::SoundInfo::GetStreamSoundInfo() const
{
    NW_ASSERT(toDetailSoundInfo.typeId == 8705);

    return *reinterpret_cast<const StreamSoundInfo*>(
        ut::AddOffsetToPtr(this, toDetailSoundInfo.offset));
}

} // namespace internal
} // namespace snd
} // namespace nw
