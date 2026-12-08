/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_SoundArchiveFile.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: selected SequenceSoundInfo::GetBankIds with the inline helper
 * GetBankIdTable; body unchanged. Replaces the accepted C provider. GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundArchiveFile.h>

namespace nw {
namespace snd {
namespace internal {

inline const Util::Table<ut::ResU32>&
SoundArchiveFile::SequenceSoundInfo::GetBankIdTable() const
{
    return *reinterpret_cast<const Util::Table<ut::ResU32>*>(
        ut::AddOffsetToPtr(this, toBankIdTable.offset));
}

void SoundArchiveFile::SequenceSoundInfo::GetBankIds(u32* bankIds) const
{
    const Util::Table<ut::ResU32>& table = GetBankIdTable();
    for(u32 i = 0; i < SoundArchive::SEQ_BANK_MAX; i++)
    {
        if(i >= table.count)
        {
            bankIds[i] = SoundArchive::INVALID_ID;
        }
        else
        {
            bankIds[i] = table.item[i];
        }
    }
}

} // namespace internal
} // namespace snd
} // namespace nw
