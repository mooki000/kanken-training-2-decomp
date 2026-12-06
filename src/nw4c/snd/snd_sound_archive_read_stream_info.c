#include "game/archive.h"

static __forceinline unsigned read_addon_stream(struct SoundArchiveAddon *addon, unsigned sound_id,
                                                struct ArchiveStreamSoundInfo *output)
{
    if (addon->enabled)
        return addon->vtable->read_stream(addon, sound_id, output);
    return 0;
}

unsigned func_001f1750(const struct SoundArchive *archive, unsigned sound_id,
                       struct ArchiveStreamSoundInfo *output)
{
    unsigned result = func_001f2bac(archive->reader, sound_id, output);
    struct SoundArchiveAddon *addon = archive->addon;
    if (addon != 0)
        result |= read_addon_stream(addon, sound_id, output);
    return result;
}
