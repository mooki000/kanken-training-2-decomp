/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_SoundArchiveFileReader.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: selected GetItemFileId (native adoption of the accepted C provider).
 * GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundArchiveFileReader.h>

namespace nw {
namespace snd {
namespace internal {

SoundArchive::FileId SoundArchiveFileReader::GetItemFileId(SoundArchive::ItemId id) const
{
    return m_pInfoBlockBody->GetItemFileId(id);
}

} // namespace internal
} // namespace snd
} // namespace nw
