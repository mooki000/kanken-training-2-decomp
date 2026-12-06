#include "game/archive.h"

struct SoundArchiveVTable {
    unsigned char reserved00[0x10];
    void *(*open_stream)(const struct SoundArchive *archive, void *buffer,
                         int size, unsigned start, unsigned length);
};

struct SoundArchiveFull : SoundArchive {
    char ext_file_root[0x100];
    unsigned base_offset;
};

extern "C" void *func_00143df4(const struct SoundArchive *archive, void *buffer,
                               int size, const char *path, void *cache_buf,
                               int cache_size, unsigned flags);

static inline bool read_location(const SoundArchive *archive, unsigned file_id,
                                 ArchiveFileLocation *out)
{
    bool result = func_00140e14(archive->reader, file_id, out, 0);
    if (result && archive->addon) {
        archive->addon->read_file_location(file_id, out, 0);
        return true;
    }
    return result;
}

extern "C" void *func_00181eac(const SoundArchiveFull *archive, unsigned file_id,
                               void *buffer, int size, void *cache_buf,
                               int cache_size, const char *ext_path, unsigned flags)
{
    ArchiveFileLocation loc;
    loc.size = 0xffffffffu;
    loc.offset = 0xffffffffu;
    loc.path = 0;

    if (!read_location(archive, file_id, &loc))
        return 0;

    if (loc.path != 0) {
        if (ext_path != 0)
            return func_00143df4(archive, buffer, size, ext_path, cache_buf, cache_size, flags);
        return func_00143df4(archive, buffer, size, loc.path, cache_buf, cache_size, flags);
    }

    if (loc.size == 0xffffffffu || loc.offset == 0xffffffffu)
        return 0;

    return static_cast<const SoundArchiveVTable *>(archive->vtable)->open_stream(
        archive, buffer, size, loc.offset + archive->base_offset, loc.size);
}
