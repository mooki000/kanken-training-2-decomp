/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_WaveSoundFile.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: selected WaveSoundData::GetNoteInfo with the inline helper
 * GetNoteInfoReferenceTable; body unchanged (the assertions are empty in this build). Replaces the
 * accepted C provider. GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_WaveSoundFile.h>

namespace nw {
namespace snd {
namespace internal {

inline const Util::ReferenceTable& WaveSoundFile::WaveSoundData::GetNoteInfoReferenceTable() const
{
    return *reinterpret_cast<const Util::ReferenceTable*>(ut::AddOffsetToPtr(this, toNoteInfoReferenceTable.offset));
}

const WaveSoundFile::NoteInfo& WaveSoundFile::WaveSoundData::GetNoteInfo(u32 index) const
{
    NW_ASSERT(index < GetNoteCount());

    const void* pNoteInfo = GetNoteInfoReferenceTable().GetReferedItem(index, 0x4902);
    NW_NULL_ASSERT(pNoteInfo);

    return *reinterpret_cast<const NoteInfo*>(pNoteInfo);
}

} // namespace internal
} // namespace snd
} // namespace nw
