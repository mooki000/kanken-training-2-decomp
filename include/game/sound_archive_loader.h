#ifndef GAME_SOUND_ARCHIVE_LOADER_H
#define GAME_SOUND_ARCHIVE_LOADER_H
#include <preinclude.h>
#include <nw/snd/snd_SoundArchiveFileReader.h>
#include "game/resource_stream.h"
/* [INFERENCE] C view of the retail nw::snd::RomSoundArchive members that LoadHeader (0x00143b28)
 * reads, from its SoundArchive base onwards (0x11c bytes, reserved here). The retail file reader
 * at +0x11c is the game's ResourceFile model, and the embedded archive reader at +0x13c is the
 * native SoundArchiveFileReader (its file header, then the three block-body pointers). The
 * pinned include/nw/snd/snd_RomSoundArchive.h does not compile in this project (it includes the
 * absent <nn/fs.h>) and places its members differently, so the view stays (known issues). */
struct SoundArchiveLoaderStateW9J {
    unsigned char reserved00[0x1c];
    ResourceFile file;
    nw::snd::internal::SoundArchiveFileReader reader;
    Result result;
};
struct SoundArchiveLoaderW9J {
    unsigned char reserved00[0x100];
    SoundArchiveLoaderStateW9J state;
};
extern "C" int func_00143b28(SoundArchiveLoaderW9J *loader, void *buffer, unsigned capacity);
#endif
