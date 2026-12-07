/* SPDX-License-Identifier: GPL-3.0-only
 * Defines a member declared in NintendoWare4Ctr upstream include/nw/snd/snd_SoundArchiveFileReader.h
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * The pinned commit has no out-of-class definition of any SoundArchiveFileReader member and
 * none of GetItemFileId (it has no sources/libraries/snd/snd_SoundArchiveFileReader.cpp; the
 * header defines only the destructor and six getters inline). Written for this project 2026-12-07
 * from the original's behaviour at 0x00140a08 (load m_pInfoBlockBody, +0x3c, and continue into
 * SoundArchiveFile::InfoBlockBody::GetItemFileId, 0x00140a10), the forwarding shape of upstream
 * SoundArchive::GetItemFileId; replaces the accepted C provider. GNU GPL v3; see LICENSE.txt.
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
