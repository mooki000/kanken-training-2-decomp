/* SPDX-License-Identifier: GPL-3.0-only
 * Defines a member declared in NintendoWare4Ctr upstream include/nw/snd/snd_SoundArchiveFileReader.h
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * The pinned commit has no out-of-class definition of any SoundArchiveFileReader member (it has no
 * sources/libraries/snd/snd_SoundArchiveFileReader.cpp). Written for this project 2026-12-07 from
 * the original's behaviour at 0x00139358; replaces the accepted C provider. GNU GPL v3; see
 * LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundArchiveFileReader.h>

namespace nw {
namespace snd {
namespace internal {

bool SoundArchiveFileReader::ReadSequenceSoundInfo(SoundArchive::ItemId soundId, SoundArchive::SequenceSoundInfo* info) const
{
    const SoundArchiveFile::SoundInfo* soundInfo = m_pInfoBlockBody->GetSoundInfo(soundId);
    if (soundInfo == NULL)
    {
        return false;
    }
    if (soundInfo->GetSoundType() != SoundArchive::SOUND_TYPE_SEQ)
    {
        return false;
    }

    const SoundArchiveFile::SequenceSoundInfo& sequenceSoundInfo = soundInfo->GetSequenceSoundInfo();
    info->startOffset = sequenceSoundInfo.GetStartOffset();
    info->allocateTrackFlags = sequenceSoundInfo.allocateTrackFlags;
    info->channelPriority = sequenceSoundInfo.GetChannelPriority();
    info->isReleasePriorityFix = sequenceSoundInfo.IsReleasePriorityFix();
    sequenceSoundInfo.GetBankIds(info->bankIds);
    return true;
}

} // namespace internal
} // namespace snd
} // namespace nw
