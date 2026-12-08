/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_WaveSoundFile.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: selected InfoBlockBody::GetWaveSoundData with the inline helper
 * GetWaveSoundDataReferenceTable; body unchanged (the assertions are empty in this build). Replaces
 * the accepted C provider. GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_WaveSoundFile.h>

namespace nw {
namespace snd {
namespace internal {

inline const Util::ReferenceTable& WaveSoundFile::InfoBlockBody::GetWaveSoundDataReferenceTable() const
{
    return *reinterpret_cast<const Util::ReferenceTable*>(ut::AddOffsetToPtr(this, toWaveSoundDataReferenceTable.offset));
}

const WaveSoundFile::WaveSoundData& WaveSoundFile::InfoBlockBody::GetWaveSoundData(u32 index) const
{
    NW_ASSERT(index < GetWaveSoundCount());
    const void* pWaveSoundData = GetWaveSoundDataReferenceTable().GetReferedItem(index, 0x4900);
    NW_NULL_ASSERT(pWaveSoundData);
    return *reinterpret_cast<const WaveSoundData*>(pWaveSoundData);
}

} // namespace internal
} // namespace snd
} // namespace nw
