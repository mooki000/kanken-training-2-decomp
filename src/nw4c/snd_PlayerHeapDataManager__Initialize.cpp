/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_PlayerHeapDataManager.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-08: select PlayerHeapDataManager::Initialize(const SoundArchive*); body
 * unchanged. Replaces the accepted provider src/wave16/func_001d4124.cpp.
 * GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_PlayerHeapDataManager.h>

namespace nw {
namespace snd {
namespace internal {

void PlayerHeapDataManager::Initialize(const SoundArchive* arc)
{
    if (m_IsInitialized)
    {
        return;
    }
    m_IsInitialized = true;
    m_IsFinalized = false;

    for (int i = 0; i < FILE_ADDRESS_COUNT; i++)
    {
        m_FileAddress[i].fileId = SoundArchive::INVALID_ID;
        m_FileAddress[i].address = NULL;
    }
    SetSoundArchive(arc);
}

} // namespace internal
} // namespace snd
} // namespace nw
