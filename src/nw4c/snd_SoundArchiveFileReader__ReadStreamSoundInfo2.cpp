/* SPDX-License-Identifier: GPL-3.0-only
 * Defines a member this project adds to include/nw/snd/snd_SoundArchiveFileReader.h (class SoundArchiveFileReader),
 * a modified copy of the NintendoWare4Ctr upstream header at
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd (which does not declare this member)
 * Written for this project 2026-12-07 from the original's behaviour at 0x001f2e3c: archives from
 * 0x02030100 keep the loop settings in StreamSoundExtension, older ones in the legacy option word;
 * replaces the accepted C provider. [INFERENCE] member name. GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundArchiveFileReader.h>

namespace nw {
namespace snd {
namespace internal {

bool SoundArchiveFileReader::ReadStreamSoundInfo2(SoundArchive::ItemId soundId, SoundArchive::StreamSoundInfo2* info) const
{
    const SoundArchiveFile::SoundInfo* soundInfo = m_pInfoBlockBody->GetSoundInfo(soundId);
    if (soundInfo == NULL)
    {
        return false;
    }
    if (soundInfo->GetSoundType() != SoundArchive::SOUND_TYPE_STRM)
    {
        return false;
    }

    if (m_Header.version >= 0x02030100)
    {
        const SoundArchiveFile::StreamSoundExtension* extension =
            soundInfo->GetStreamSoundInfo().GetStreamSoundExtension();
        if (extension == NULL)
        {
            return false;
        }
        u8 isLoop = Util::DevideBy8bit(extension->streamTypeInfo, 1);
        if (isLoop != 1)
        {
            isLoop = 0;
        }
        info->isLoop = isLoop;
        info->loopStartFrame = extension->loopStartFrame;
        info->loopEndFrame = extension->loopEndFrame;
    }
    else
    {
        const SoundArchiveFile::LegacyStreamSoundInfo& legacyInfo = soundInfo->GetLegacyStreamSoundInfo();
        info->isLoop = legacyInfo.IsLoop();
        info->loopStartFrame = legacyInfo.GetLoopStartFrame();
        info->loopEndFrame = legacyInfo.GetLoopEndFrame();
    }
    return true;
}

} // namespace internal
} // namespace snd
} // namespace nw
