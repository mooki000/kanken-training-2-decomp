/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_SoundArchiveFile.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: selected StringBlockBody::GetString with the inline helper GetSection;
 * bodies unchanged. Replaces the accepted C provider. GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundArchiveFile.h>

namespace nw {
namespace snd {
namespace internal {

inline const void*
SoundArchiveFile::StringBlockBody::GetSection(Sections section) const
{
    if(section > Sections_Max) return NULL;
    return ut::AddOffsetToPtr(this, toSection[section].offset);
}

const char*
SoundArchiveFile::StringBlockBody::GetString(SoundArchive::ItemId stringId) const
{
    if(stringId == SoundArchive::INVALID_ID)
    {
        return NULL;
    }
    const StringTable* table = GetStringTable();
    if(table == NULL) return NULL;

    return table->GetString(stringId);
}

} // namespace internal
} // namespace snd
} // namespace nw
