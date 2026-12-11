/* SPDX-License-Identifier: GPL-3.0-only
 * Defines a member this project adds to include/nw/snd/snd_SoundArchiveFileReader.h (class SoundArchiveFileReader),
 * a modified copy of the NintendoWare4Ctr upstream header at
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd (which does not declare this member)
 * Written for this project 2026-12-07 from the original's behaviour at 0x00131950, forwarding to
 * SoundArchiveFile::InfoBlockBody::GetItemPrefetchFileId; replaces the accepted C provider.
 * [INFERENCE] member name. GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundArchiveFileReader.h>

namespace nw {
namespace snd {
namespace internal {

SoundArchive::FileId SoundArchiveFileReader::GetItemPrefetchFileId(SoundArchive::ItemId id) const
{
    return m_pInfoBlockBody->GetItemPrefetchFileId(id);
}

} // namespace internal
} // namespace snd
} // namespace nw
