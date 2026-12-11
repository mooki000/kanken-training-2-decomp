/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_WaveSoundFile.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: selected WaveSoundFile::FileHeader::GetInfoBlock; the retail info block type
 * is 0x6800 (0x7000 in the pinned commit). GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_WaveSoundFile.h>

namespace nw {
namespace snd {
namespace internal {

const WaveSoundFile::InfoBlock* WaveSoundFile::FileHeader::GetInfoBlock() const
{
    return reinterpret_cast<const InfoBlock*>(GetBlock(0x6800));
}

} // namespace internal
} // namespace snd
} // namespace nw
