/* SPDX-License-Identifier: GPL-3.0-only
 * Defines a member declared in NintendoWare4Ctr upstream include/nw/snd/snd_SoundArchiveFileReader.h
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * The pinned commit has no out-of-class definition of any SoundArchiveFileReader member (it has no
 * sources/libraries/snd/snd_SoundArchiveFileReader.cpp). Written for this project 2026-12-07 from
 * the original's behaviour at 0x001392b0; replaces the accepted C provider. GNU GPL v3; see
 * LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundArchiveFileReader.h>

namespace nw {
namespace snd {
namespace internal {

bool SoundArchiveFileReader::ReadWaveSoundInfo(SoundArchive::ItemId soundId, SoundArchive::WaveSoundInfo* info) const
{
    const SoundArchiveFile::SoundInfo* soundInfo = m_pInfoBlockBody->GetSoundInfo(soundId);
    if (soundInfo == NULL)
    {
        return false;
    }
    if (soundInfo->GetSoundType() != SoundArchive::SOUND_TYPE_WAVE)
    {
        return false;
    }

    const SoundArchiveFile::WaveSoundInfo& waveSoundInfo = soundInfo->GetWaveSoundInfo();
    info->index = waveSoundInfo.index;
    info->allocTrackCount = waveSoundInfo.allocTrackCount;
    info->channelPriority = waveSoundInfo.GetChannelPriority();
    info->isReleasePriorityFix = (waveSoundInfo.GetIsReleasePriorityFix() != 0);
    return true;
}

} // namespace internal
} // namespace snd
} // namespace nw
