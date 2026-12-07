/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_WaveArchiveFileReader.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: selected HasIndividualLoadTable and the SIGNATURE_WARC_TABLE definition; retail answers false for an unavailable reader (native adoption of the accepted C provider).
 * GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_WaveArchiveFileReader.h>

namespace nw {
namespace snd {
namespace internal {

const u32 WaveArchiveFileReader::SIGNATURE_WARC_TABLE = NW_UT_MAKE_SIGWORD('C', 'W', 'A', 'T');

bool WaveArchiveFileReader::HasIndividualLoadTable() const
{
    if (IsAvailable())
    {
        const u32* signature = reinterpret_cast<const u32*>(
            ut::AddOffsetToPtr(m_pHeader, m_pHeader->GetFileBlockOffset()));
        if (*signature == SIGNATURE_WARC_TABLE)
        {
            return true;
        }
    }
    return false;
}

} // namespace internal
} // namespace snd
} // namespace nw
