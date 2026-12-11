/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_SoundArchive.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: selected detail_ReadSoundGroupInfo. With the retail parameters hook: the
 * hook's result (through its inline enabled-flag wrapper) is ORed into the file reader's result.
 * GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundArchive.h>
#include <nw/snd/snd_SoundArchiveFileReader.h>

namespace nw {
namespace snd {

bool SoundArchive::detail_ReadSoundGroupInfo(ItemId soundGroupId, SoundGroupInfo* info) const
{
    bool result = m_pFileReader->ReadSoundGroupInfo(soundGroupId, info);
    if (m_pParametersHook != NULL)
    {
        result |= m_pParametersHook->ReadSoundGroupInfo(soundGroupId, info);
    }
    return result;
}

} // namespace snd
} // namespace nw
