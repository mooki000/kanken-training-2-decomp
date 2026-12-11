/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_SoundDataManager.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-10: select SoundDataManager::GetFileAddressImpl(SoundArchive::FileId) const;
 * body unchanged. Replaces the accepted providers src/wave14/func_001f1800.cpp and
 * src/wave14/func_001f4dd8.cpp. GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundDataManager.h>

namespace nw {
namespace snd {

const void* SoundDataManager::GetFileAddressImpl(SoundArchive::FileId fileId) const
{
    if (m_pFileManager != NULL)
    {
        const void* addr = m_pFileManager->GetFileAddress(fileId);
        if (addr != NULL)
        {
            return addr;
        }
    }

    {
        const void* addr = GetFileAddressFromSoundArchive(fileId);
        if (addr != NULL)
        {
            return addr;
        }
    }

    {
        const void* fileData = GetFileAddressFromTable( fileId );
        if (fileData != NULL)
        {
            return fileData;
        }
    }
    return NULL;
}

} // namespace nw::snd
} // namespace nw
