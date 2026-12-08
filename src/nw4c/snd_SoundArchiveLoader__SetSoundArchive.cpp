/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_SoundArchiveLoader.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-08: select SoundArchiveLoader::SetSoundArchive(const SoundArchive*); body
 * unchanged. Replaces the accepted provider src/wave8/func_001d4174.c.
 * GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundArchiveLoader.h>

namespace nw {
namespace snd {
namespace internal {

void SoundArchiveLoader::SetSoundArchive(const SoundArchive* arc)
{
    m_pSoundArchive = arc;
}

} // namespace internal
} // namespace snd
} // namespace nw
