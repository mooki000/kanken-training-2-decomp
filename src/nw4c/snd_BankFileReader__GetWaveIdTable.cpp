/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_BankFileReader.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: selected GetWaveIdTable with the retail result: a pointer, NULL while the
 * reader holds no valid bank file (m_IsInitialized). Replaces the accepted C provider. GNU GPL v3;
 * see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_BankFileReader.h>

namespace nw {
namespace snd {
namespace internal {

const Util::WaveIdTable* BankFileReader::GetWaveIdTable() const
{
    if (!m_IsInitialized)
    {
        return NULL;
    }
    return &m_pInfoBlockBody->GetWaveIdTable();
}

} // namespace internal
} // namespace snd
} // namespace nw
