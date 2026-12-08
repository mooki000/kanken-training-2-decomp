/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_SoundArchive.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: selected detail_ReadFileInfo. With the retail parameters hook: after a
 * successful read the hook may amend the result (vtable +0x30, index 0) and the read reports
 * success. GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundArchive.h>
#include <nw/snd/snd_SoundArchiveFileReader.h>

namespace nw {
namespace snd {

bool SoundArchive::detail_ReadFileInfo(FileId fileId, FileInfo* info) const
{
    bool result = m_pFileReader->ReadFileInfo(fileId, info);
    if (result && m_pParametersHook != NULL)
    {
        m_pParametersHook->ReadFileInfo(fileId, info, 0);
        return true;
    }
    return result;
}

} // namespace snd
} // namespace nw
