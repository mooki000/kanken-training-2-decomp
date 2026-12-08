#ifndef GAME_SOUND_LOADER_H
#define GAME_SOUND_LOADER_H

struct SoundLoaderState;
struct DirectSoundLoaderState;
struct SoundLoaderVTable;

#include <stddef.h>
#include "game/archive.h"
#include "game/runtime.h"

#ifdef __cplusplus
#include <preinclude.h>
#include <nw/snd/snd_SoundArchive.h>
#include <nw/snd/snd_SoundArchiveLoader.h>
/* [INFERENCE] Descriptive types and callback roles follow the matching consumers. */




struct SoundLoaderState {
    const SoundLoaderVTable *vtable;
    const nw::snd::SoundArchive *archive;
    unsigned char reserved08[0x200];
    unsigned short loaded_count;
    unsigned char state;
    unsigned char reserved20b;
};
struct DirectSoundLoaderState {
    const void *heap_vtable;
    unsigned used;
    unsigned limit;
    SoundLoaderState loader;
    void *file;
    void *allocation;
};

extern "C" {

SoundLoaderState *func_001d4324(SoundLoaderState *loader);
void func_001d0324(DirectSoundLoaderState *owner);
extern const SoundLoaderVTable data_00224810;
/* [INFERENCE] The wave loader looks the wave archive up through the native loader.
 * The wave-archive reader, the WaveSoundFileReader constructor and ReadNoteInfo,
 * and SoundArchive::ReadWaveArchiveInfo it calls are native providers. */
const void *func_0016a888(const void *file, unsigned index,
                         const nw::snd::SoundArchive *archive,
                         const nw::snd::internal::SoundArchiveLoader *loader);
}
#endif

#endif
