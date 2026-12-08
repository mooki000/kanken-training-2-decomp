/* SPDX-License-Identifier: GPL-3.0-only
 * Defines a member this project adds to include/nw/snd/snd_SoundArchive.h (class SoundArchive),
 * a modified copy of the NintendoWare4Ctr upstream header at
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd (which does not declare this member)
 * Written for this project 2026-12-07 from the original's behaviour at 0x001f17a8, in the form of
 * the upstream SoundArchive::detail_ReadStreamSoundInfo with the retail parameters hook: the file
 * reader's ReadStreamSoundInfo2 result ORed with the hook's (vtable +0x44). [INFERENCE] member
 * name. GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundArchive.h>
#include <nw/snd/snd_SoundArchiveFileReader.h>

namespace nw {
namespace snd {

bool SoundArchive::detail_ReadStreamSoundInfo2(ItemId soundId, StreamSoundInfo2* info) const
{
    bool result = m_pFileReader->ReadStreamSoundInfo2(soundId, info);
    if (m_pParametersHook != NULL)
    {
        result |= m_pParametersHook->ReadStreamSoundInfo2(soundId, info);
    }
    return result;
}

} // namespace snd
} // namespace nw
