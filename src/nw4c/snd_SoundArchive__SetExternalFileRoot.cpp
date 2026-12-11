/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_SoundArchive.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-10: select SoundArchive::SetExternalFileRoot(const char*); body unchanged
 * (the assertion is empty in this build). GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundArchive.h>
#include <nw/snd/snd_SoundArchiveFileReader.h>
#include <nw/ut/ut_Inlines.h>
#include <cstring>

namespace nw {
namespace snd {

void SoundArchive::SetExternalFileRoot(const char* extFileRoot)
{
    // ORIGINAL BUG: as upstream, extFileRoot[len - 1] is read before the start of an empty root,
    // and a root of 256 or more characters (255 without a trailing '/') has its '/' or terminator
    // written past the 256-byte m_ExtFileRoot (the NW_ASSERT is empty in this build).
    // [INFERENCE] The only caller, RomSoundArchive::Open (0x00143bd0), passes the directory part of
    // the archive path: empty when its only '/' is the first character, and at most 255 characters.
    std::size_t len = std::strlen(extFileRoot);
    std::size_t nullPos = len;

    ut::strncpy(m_ExtFileRoot, FILE_PATH_MAX, extFileRoot, len);

    if (extFileRoot[len - 1] != '/')
    {
        m_ExtFileRoot[len] = '/';
        nullPos++;
    }

    NW_ASSERT(nullPos < FILE_PATH_MAX);
    m_ExtFileRoot[nullPos] = '\0';
}

} // namespace nw::snd
} // namespace nw
