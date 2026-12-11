/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_Util.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-10: selected the wave-sound Util::IsLoadedWaveArchive(wsdFile, index, arc, mgr)
 * (snd_Util.cpp:691) in its retail form: it returns the note's wave file,
 * WaveArchiveFileReader(waveArchiveFile, warcInfo.isLoadIndividual).GetWaveFile(noteInfo.waveIndex),
 * NULL when the wave archive is not loaded, instead of the upstream bool (and its isLoadIndividual
 * IsLoaded test). Replaces the accepted provider src/checkpoint10/func_0016a888.cpp.
 * GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_Util.h>
#include <nw/snd/snd_SoundArchive.h>
#include <nw/snd/snd_SoundArchiveLoader.h>
#include <nw/snd/snd_WaveSoundFileReader.h>
#include <nw/snd/snd_WaveArchiveFileReader.h>

namespace nw {
namespace snd {
namespace internal {

const void* Util::IsLoadedWaveArchive(const void* wsdFile, u32 index,
    const SoundArchive& arc, const SoundArchiveLoader& mgr)
{
    WaveSoundFileReader reader(wsdFile);
    WaveSoundNoteInfo noteInfo;
    // ORIGINAL BUG: as upstream, ReadNoteInfo's result is not checked (its NW_ASSERT is empty in
    // this build). For a wave-sound file whose note 0 wave-id index lies outside the file's own
    // wave-id table the read fails and writes nothing, and noteInfo's uninitialised waveArchiveId
    // and waveIndex are used below. [INFERENCE] The callers pass files of the game's own archive.
    bool isReadNoteInfo = reader.ReadNoteInfo(&noteInfo, index, 0);
    NW_ASSERT(isReadNoteInfo);

    const void* waveArchiveFile = mgr.detail_GetFileAddressByItemId(noteInfo.waveArchiveId);
    if (waveArchiveFile == NULL)
    {
        return NULL;
    }

    // Not marked ORIGINAL BUG: upstream only asserts this read; a failed read writes nothing and
    // warcInfo keeps its constructor defaults. [INFERENCE] It does not fail here: mgr has just
    // resolved the same id through the same archive (as in the bank-file overload, 0x0016a708).
    SoundArchive::WaveArchiveInfo warcInfo;
    bool isReadWarcInfo = arc.ReadWaveArchiveInfo(noteInfo.waveArchiveId, &warcInfo);
    NW_ASSERTMSG(isReadWarcInfo, "WARC(%08x) is invalid.", noteInfo.waveArchiveId);

    WaveArchiveFileReader warcReader(waveArchiveFile, warcInfo.isLoadIndividual);
    return warcReader.GetWaveFile(noteInfo.waveIndex);
}

} // namespace internal
} // namespace snd
} // namespace nw
