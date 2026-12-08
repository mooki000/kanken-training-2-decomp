/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_SoundArchive.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: selected OpenExtStreamImpl with the retail signature (the cache buffer, its
 * size and the open flags replace begin and length and pass through to OpenExtStream); NW_WARNING
 * is empty in this build. Replaces the accepted C provider. GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundArchive.h>
#include <cstring>
#include <nw/ut/ut_Inlines.h>

namespace nw {
namespace snd {

io::FileStream* SoundArchive::OpenExtStreamImpl(void* buffer, int size, const char* externalFilePath,
                                                void* cacheBuffer, int cacheSize, u32 openFlags) const
{
    const char* fullPath;
    char pathBuffer[FILE_PATH_MAX];

    if (externalFilePath[0] == '/')
    {
        fullPath = externalFilePath;
    }
    else
    {
        std::size_t fileLen = std::strlen(externalFilePath);
        std::size_t dirLen = std::strlen(m_ExtFileRoot);
        if (fileLen + dirLen >= sizeof(pathBuffer) / sizeof(pathBuffer[0]))
        {
            NW_WARNING(false, "Too long file path \"%s/%s\"", m_ExtFileRoot, externalFilePath);
            return NULL;
        }
        ut::strncpy(pathBuffer, FILE_PATH_MAX, m_ExtFileRoot, dirLen + 1);
        ut::strncat(pathBuffer, FILE_PATH_MAX, externalFilePath, fileLen + 1);
        fullPath = pathBuffer;
    }

    return OpenExtStream(buffer, size, fullPath, cacheBuffer, cacheSize, openFlags);
}

} // namespace snd
} // namespace nw
