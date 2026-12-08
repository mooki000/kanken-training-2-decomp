/* SPDX-License-Identifier: GPL-3.0-only
 * Adapted from ctrdecomp/NintendoWare4Ctr at
 * 15ddb5632db5a6f0d2f46e3827fc78df468684bd.
 * See src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/ut/ut_Inlines.h>
#include <cstring>
#include "game/archive.h"

extern "C" char *func_001007d4(char *dst, const char *src, std::size_t n);

struct SoundArchiveFull : SoundArchive {
    char ext_file_root[256];
    unsigned int base_offset;
};

namespace {

struct SoundArchiveStreamVTable {
    unsigned char reserved00[0x10];
    void *(*open_stream)(const struct SoundArchive *archive, void *buffer,
                         int size, unsigned start, unsigned length);
    void *(*open_ext_stream)(const void *self, void *buffer, int size, const char *path,
                             void *cache_buf, int cache_size, unsigned int flags);
};

static inline std::size_t append_str(char *dest, std::size_t destCount,
                                     const char *src, std::size_t srcCount)
{
    std::size_t length = std::strlen(dest);
    if (destCount <= length + srcCount) {
        srcCount = destCount - length - 1;
    }
    func_001007d4(dest, src, srcCount);
    dest[destCount - 1] = '\0';
    return srcCount;
}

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

} // namespace

extern "C" void *func_00143df4(const SoundArchiveFull *self, void *buffer, int size,
                               const char *path, void *cache_buf, int cache_size, unsigned int flags)
{
    char full_path[256];
    const char *target_path = path;

    if (path[0] != '/') {
        std::size_t path_len = std::strlen(path);
        std::size_t root_len = std::strlen(self->ext_file_root);
        if (path_len + root_len >= sizeof(full_path)) {
            return NULL;
        }
        nw::ut::strncpy(full_path, sizeof(full_path), self->ext_file_root, root_len + 1);
        append_str(full_path, sizeof(full_path), path, path_len + 1);
        target_path = full_path;
    }

    return static_cast<const SoundArchiveStreamVTable *>(self->vtable)->open_ext_stream(
        self, buffer, size, target_path, cache_buf, cache_size, flags);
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

    return static_cast<const SoundArchiveStreamVTable *>(archive->vtable)->open_stream(
        archive, buffer, size, loc.offset + archive->base_offset, loc.size);
}
