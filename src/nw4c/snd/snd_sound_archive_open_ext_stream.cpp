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

namespace {

struct ExtStreamVTable {
    unsigned int reserved00[5];
    void *(*open_impl)(const void *self, void *buffer, int size, const char *path,
                       void *cache_buf, int cache_size, unsigned int flags);
};

struct SoundArchiveFull : SoundArchive {
    char ext_root[256];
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

} // namespace

extern "C" void *func_00143df4(const SoundArchiveFull *self, void *buffer, int size,
                               const char *path, void *cache_buf, int cache_size, unsigned int flags)
{
    char full_path[256];
    const char *target_path = path;

    if (path[0] != '/') {
        std::size_t path_len = std::strlen(path);
        std::size_t root_len = std::strlen(self->ext_root);
        if (path_len + root_len >= sizeof(full_path)) {
            return NULL;
        }
        nw::ut::strncpy(full_path, sizeof(full_path), self->ext_root, root_len + 1);
        append_str(full_path, sizeof(full_path), path, path_len + 1);
        target_path = full_path;
    }

    return static_cast<const ExtStreamVTable *>(self->vtable)->open_impl(
        self, buffer, size, target_path, cache_buf, cache_size, flags);
}
