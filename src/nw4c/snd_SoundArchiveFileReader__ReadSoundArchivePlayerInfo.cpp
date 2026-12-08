/* SPDX-License-Identifier: GPL-3.0-only
 * Defines a member declared in NintendoWare4Ctr upstream include/nw/snd/snd_SoundArchiveFileReader.h
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * The pinned commit has no out-of-class definition of any SoundArchiveFileReader member (it has no
 * sources/libraries/snd/snd_SoundArchiveFileReader.cpp). Written for this project 2026-12-07 from
 * the original's behaviour at 0x0014a3c4 (streamBufferTimes is read from archive version 0x02030200
 * and is 1 before it; every field goes through one version-gated copy, an [INFERENCE] helper
 * shape); replaces the accepted C provider. GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundArchiveFileReader.h>

namespace nw {
namespace snd {
namespace internal {

namespace
{
// Every field is copied through one version check: a field present from archive version
// minimumVersion on is read, an older archive yields defaultValue. [INFERENCE] helper shape,
// from the original's code for streamBufferTimes.
template <typename T>
inline void ReadPlayerInfoField(int* dst, const T& src, u32 minimumVersion, const u32& version, int defaultValue)
{
    if (minimumVersion <= version)
    {
        *dst = src;
    }
    else
    {
        *dst = defaultValue;
    }
}
} // namespace

bool SoundArchiveFileReader::ReadSoundArchivePlayerInfo(SoundArchive::SoundArchivePlayerInfo* info) const
{
    const SoundArchiveFile::SoundArchivePlayerInfo* src = m_pInfoBlockBody->GetSoundArchivePlayerInfo();
    if (src == NULL)
    {
        return false;
    }

    ReadPlayerInfoField(&info->sequenceSoundMax, src->sequenceSoundMax, 0, 0, 0);
    ReadPlayerInfoField(&info->sequenceTrackMax, src->sequenceTrackMax, 0, 0, 0);
    ReadPlayerInfoField(&info->streamSoundMax, src->streamSoundMax, 0, 0, 0);
    ReadPlayerInfoField(&info->streamTrackMax, src->streamTrackMax, 0, 0, 0);
    ReadPlayerInfoField(&info->streamChannelMax, src->streamChannelMax, 0, 0, 0);
    ReadPlayerInfoField(&info->waveSoundMax, src->waveSoundMax, 0, 0, 0);
    ReadPlayerInfoField(&info->waveTrackMax, src->waveTrackmax, 0, 0, 0);
    ReadPlayerInfoField(&info->streamBufferTimes, src->streamBufferTimes, 0x02030200, m_Header.version, 1);
    return true;
}

} // namespace internal
} // namespace snd
} // namespace nw
