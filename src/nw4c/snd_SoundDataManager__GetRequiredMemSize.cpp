/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_SoundDataManager.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: select SoundDataManager::GetRequiredMemSize(const SoundArchive*) const;
 * body unchanged (the assertion is empty in this build). Replaces the accepted provider
 * src/nw4c/snd/snd_func_00143f04.c. GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundDataManager.h>

namespace nw {
namespace snd {

size_t SoundDataManager::GetRequiredMemSize(const SoundArchive* arc) const
{
    NW_NULL_ASSERT(arc);
    size_t size = 0;

    size += ut::RoundUp(
        sizeof(u32) + sizeof(FileAddress) * arc->detail_GetFileCount(), 4);
    return size;
}

} // namespace nw::snd
} // namespace nw
