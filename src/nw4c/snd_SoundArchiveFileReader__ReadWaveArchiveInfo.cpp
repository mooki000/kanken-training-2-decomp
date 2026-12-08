/* SPDX-License-Identifier: GPL-3.0-only
 * Defines a member declared in NintendoWare4Ctr upstream include/nw/snd/snd_SoundArchiveFileReader.h
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * The pinned commit has no out-of-class definition of any SoundArchiveFileReader member (it has no
 * sources/libraries/snd/snd_SoundArchiveFileReader.cpp). Written for this project 2026-12-07 from
 * the original's behaviour at 0x00140e88; replaces the accepted C provider. GNU GPL v3; see
 * LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundArchiveFileReader.h>

namespace nw {
namespace snd {
namespace internal {

bool SoundArchiveFileReader::ReadWaveArchiveInfo(SoundArchive::ItemId warcId, SoundArchive::WaveArchiveInfo* info) const
{
    const SoundArchiveFile::WaveArchiveInfo* waveArchiveInfo = m_pInfoBlockBody->GetWaveArchiveInfo(warcId);
    if (waveArchiveInfo == NULL)
    {
        return false;
    }

    info->fileId = waveArchiveInfo->fileId;
    info->waveCount = waveArchiveInfo->GetWaveCount();
    info->isLoadIndividual = waveArchiveInfo->isLoadIndividual;
    return true;
}

} // namespace internal
} // namespace snd
} // namespace nw
