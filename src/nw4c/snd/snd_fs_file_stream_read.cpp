/* SPDX-License-Identifier: GPL-3.0-only
 * Adapted from ctrdecomp/NintendoWare4Ctr at
 * 15ddb5632db5a6f0d2f46e3827fc78df468684bd.
 * See src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
/* [INFERENCE] NW4C FsSoundArchive file-stream Read method: clamps end-of-range
 * reads to 32-byte alignment, seeks and reads via ResourceFile, notifies the
 * optional error callback on recoverable failure, and advances FilePosition. */
#include <preinclude.h>
#include "nw/io/io_FileStream.h"
#include "game/resource_stream.h"

namespace {

struct FilePositionAccessor : nw::io::FileStream {
    typedef FilePosition Type;
};

struct FsFileStreamLayout {
    unsigned char reserved00[0x34];
    ResourceFile *file;
    FilePositionAccessor::Type file_position;
    unsigned int base_offset;
    unsigned int base_size;
    void (*error_callback)(Result result, void *arg);
    void *error_callback_arg;
};

static inline int is_success(Result result)
{
    return (int)result.value >= 0;
}

static inline void check_result(unsigned pc, Result result)
{
    /* ARMCC extension intrinsics: __schedule_barrier() here and __current_pc()
     * at the callers below preserve the diagnostic PC capture before the result
     * test (matches src/wave9/func_001c44c0.cpp; qualified in checkpoint
     * known-issues). */
    __schedule_barrier();
    switch (result.failed()) {
    case 0: break;
    default: func_0019d6c4(result.value, pc); break;
    }
}

static inline void seek_checked(ResourceFile *file, long long offset, int origin)
{
    Result result = func_00180944(&file->stream, offset, origin);
    check_result(__current_pc(), result);
}

static inline int seek_file(ResourceFile *file, long long offset, int origin)
{
    int seek_origin;
    switch (origin) {
    case 0: seek_origin = 0; break;
    case 1: seek_origin = 1; break;
    case 2: seek_origin = 2; break;
    default: seek_origin = 0; break;
    }
    if (file->recoverable) {
        file->result = func_00180944(&file->stream, offset, seek_origin);
        return is_success(file->result);
    }
    seek_checked(file, offset, seek_origin);
    return 1;
}

static inline int read_checked(ResourceStream *stream, void *buffer, unsigned size)
{
    int count;
    Result result = func_0019d5e4(stream, &count, buffer, size);
    check_result(__current_pc(), result);
    return count;
}

static inline int read_file(ResourceFile *file, int *read_size, void *buffer, unsigned size)
{
    if (file->recoverable) {
        file->result = func_0019d5e4(&file->stream, read_size, buffer, size);
        return is_success(file->result);
    }
    *read_size = read_checked(&file->stream, buffer, size);
    return 1;
}

static inline void notify_error(FsFileStreamLayout *self, Result result)
{
    if (self->error_callback != 0) {
        self->error_callback(result, self->error_callback_arg);
    }
}

} // namespace

extern "C" int func_001d3384(FsFileStreamLayout *self, void *buffer, unsigned int size)
{
    unsigned int pos = self->file_position.Tell();
    /* ORIGINAL BUG: When `pos + size` exceeds `base_offset + base_size`, the
     * remaining length is rounded up to a 32-byte multiple via
     * `((base_offset + base_size - pos) + 31u) & ~31u`, which can exceed the
     * caller's requested `size` (e.g. base_offset=0, base_size=1, pos=0,
     * size=2 forwards 32 bytes to func_0019d5e4) and overrun `buffer` unless
     * callers satisfy an undocumented 32-byte destination-capacity precondition.
     * [INFERENCE] Whether gameplay passes unaligned buffers here is unproved. */
    if (self->base_offset + self->base_size < pos + size) {
        size = ((self->base_offset + self->base_size - pos) + 31u) & ~31u;
    }

    if (!seek_file(self->file, (long long)(int)pos, 0)) {
        notify_error(self, self->file->result);
        return -1;
    }

    int read_size = 0;
    if (!read_file(self->file, &read_size, buffer, size)) {
        notify_error(self, self->file->result);
        return -1;
    }

    if (read_size > 0) {
        self->file_position.Skip(read_size);
    }
    return read_size;
}
