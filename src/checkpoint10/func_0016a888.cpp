#include <preinclude.h>
#include "game/sound_loader.h"
#include <nw/snd/snd_SoundArchive.h>
#include <nw/snd/snd_WaveSoundFileReader.h>
#include <nw/snd/snd_WaveArchiveFileReader.h>

/* [INFERENCE] The retail wave-sound Util::IsLoadedWaveArchive(wsdFile, index, arc, mgr) declared in
 * nw/snd/snd_Util.h (retail const void* result), kept under its address name. */
const void *func_0016a888(const void *file, unsigned index,
                        const nw::snd::SoundArchive *archive,
                        const nw::snd::internal::SoundArchiveLoader *loader)
{
    nw::snd::internal::WaveSoundFileReader resource(file);
    nw::snd::internal::WaveSoundNoteInfo info;
    /* The ReadNoteInfo result is ignored; upstream only asserts it (NW_ASSERT, empty in this build).
     * It fails only when note 0's wave-id index lies outside the file's own wave-id table, and
     * [INFERENCE] both callers pass the wave sound's own index in the file they have just loaded, so
     * the failure is not expected; `info` would then stay uninitialized. */
    resource.ReadNoteInfo(&info, index, 0);
    const void *loaded_file = loader->detail_GetFileAddressByItemId(info.waveArchiveId);
    if (loaded_file == 0)
        return 0;
    {
        nw::snd::SoundArchive::WaveArchiveInfo group;
        archive->ReadWaveArchiveInfo(info.waveArchiveId, &group);
        nw::snd::internal::WaveArchiveFileReader reader(loaded_file, group.isLoadIndividual);
        return reader.GetWaveFile(info.waveIndex);
    }
}
