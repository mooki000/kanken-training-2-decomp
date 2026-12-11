#include "game/sound_archive_loader.h"
static inline Result access_result(const SoundArchiveLoaderStateW9J *state)
{
    return state->file.result;
}

/* [INFERENCE] nw::snd::RomSoundArchive::LoadHeader(void*, unsigned long) (named in
 * config/names.json), kept as a C view of its object (game/sound_archive_loader.h; the native
 * class does not compile here). The INFO block's offset and size come from the native archive
 * reader's file header (SoundArchiveFile::FileHeader::GetInfoBlockOffset/GetInfoBlockSize), and
 * the loaded block is handed to SoundArchiveFileReader::SetInfoBlock. */
extern "C" int func_00143b28(SoundArchiveLoaderW9J *loader, void *buffer,
                              unsigned capacity)
{
    s32 offset = loader->state.reader.GetInfoBlockOffset();
    u32 size = loader->state.reader.GetInfoBlockSize();
    if (size > capacity)
        return 0;
    int seek_ok = func_00146dfc(&loader->state.file, offset, 0);
    SoundArchiveLoaderStateW9J *state = &loader->state;
    if (!seek_ok) {
        loader->state.result = access_result(state);
        return 0;
    }
    int transferred = 0;
    if (!func_00146d98(&loader->state.file, buffer, size, &transferred)) {
        loader->state.result = access_result(state);
        return 0;
    }
    if (transferred != size)
        return 0;
    loader->state.reader.SetInfoBlock(buffer);
    return 1;
}
