#include <preinclude.h>
#include "game/sound_loader.h"
#include <nw/snd/snd_SoundArchive.h>
#include <nw/snd/snd_WaveSoundFileReader.h>
#include <nw/snd/snd_WaveArchiveFileReader.h>


const void *func_0016a888(const void *file, unsigned index,
                        const nw::snd::SoundArchive *archive,
                        const nw::snd::internal::SoundArchiveLoader *loader)
{
    nw::snd::internal::WaveSoundFileReader resource(file);
    nw::snd::internal::WaveSoundNoteInfo info;
    /* ORIGINAL BUG: ignored lookup failure may leave wave identifiers uninitialized. */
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
