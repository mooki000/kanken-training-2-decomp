#include "game/archive.h"
#include "game/item_text.h"

static __forceinline unsigned read_addon_extension(struct SoundArchiveAddon *addon, unsigned sound_id,
                                                   struct W12cSoundOptionResult *output)
{
    if (addon->enabled)
        return addon->vtable->read_extension(addon, sound_id, output);
    return 0;
}

unsigned func_001f17a8(const struct SoundArchive *archive, unsigned sound_id,
                       struct W12cSoundOptionResult *output)
{
    unsigned result = func_001f2e3c(archive->reader, sound_id, output);
    struct SoundArchiveAddon *addon = archive->addon;
    if (addon != 0)
        result |= read_addon_extension(addon, sound_id, output);
    return result;
}
