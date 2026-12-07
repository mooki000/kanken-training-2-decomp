/* SPDX-License-Identifier: GPL-3.0-only
 * Adapted from ctrdecomp/NintendoWare4Ctr sources/libraries/snd/snd_StreamSoundFileLoader.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: isolated func_001d4554 using real nw::io::FileStream and
 * canonical game/archive.h contracts.
 * [INFERENCE] Target NW4C 3.7.5 binary takes a 4-register ABI (StreamFileLoader *self,
 * ResourceBlock *reader, void *buffer, unsigned int buffer_size), differing from the
 * public NW4C 3.7.4 header (include/nw/snd/snd_StreamSoundFileLoader.h) which embeds
 * m_Reader and takes (void *buffer, unsigned long size). Method identity, class
 * ownership, and the unused 8-byte stack prefix preceding ResourceData (required for
 * matching stack layout) therefore remain inferred/qualified (see known-issues-c029-deliv-b-v20-r15.md).
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <stdint.h>
#include <nw/io/io_FileStream.h>
#include "game/archive.h"
#include "game/archive_queries.h"
#include "game/prefetch_stream.h"

struct StreamFileLoader {
    nw::io::FileStream *stream;
    unsigned int seek_offset;
    unsigned int region_offset;
    unsigned short region_size;
};

static inline void *round_up_32(void *p)
{
    uintptr_t value = (uintptr_t)p;
    uintptr_t rounded = (value + 31u) & ~(uintptr_t)31u;
    return (void *)rounded;
}

static inline bool read_stream_header(nw::io::FileStream *stream, unsigned char *buf)
{
    return stream->Read(round_up_32(buf), 0x60) == 0x60;
}

extern "C" bool func_001d4554(StreamFileLoader *self, struct ResourceBlock *reader,
                              void *buffer, unsigned int buffer_size)
{
    /* [INFERENCE] Code-generation stack-layout qualification (status: QUALIFIED):
     * reserved_header (8 bytes) is never accessed directly; only &stack_info.info
     * is passed to func_001f28cc. Removing this 8-byte stack prefix mismatches
     * while any 8-byte prefix matches, so no historical enclosing object identity
     * is claimed beyond the observed stack frame offset. */
    struct {
        struct ResourceBlock reserved_header;
        struct ResourceData info;
    } stack_info;
    unsigned char header_buf[0x60 + 0x20];

    self->stream->Seek(0, 0);
    if (!read_stream_header(self->stream, header_buf))
        return false;

    struct ArchiveFile *header = static_cast<struct ArchiveFile *>(round_up_32(header_buf));
    if (!func_001f2894(reader, header))
        return false;

    unsigned int size = func_001f1f20(header) + func_001f1ef4(header);
    if (size > buffer_size)
        return false;

    self->stream->Seek(0, 0);
    if (self->stream->Read(buffer, size) != static_cast<int>(size))
        return false;

    func_001d47c8(reader, static_cast<const struct ArchiveFile *>(buffer));
    /* ORIGINAL BUG: func_0017ded4 returns null on unsupported reference types,
     * but the original code dereferences the returned info pointer without a null check. */
    self->region_offset = (reader->file != 0 && func_001f1ed8(reader->file))
        ? ((func_001f1f4c(reader->file) + 8) +
           static_cast<const struct ResourceData *>(func_0017ded4(reader->reference))->second_reference.second)
        : 0;
    self->region_size = static_cast<const struct ResourceData *>(func_0017ded4(reader->reference))->kind;

    if (!func_001f28cc(reader, &stack_info.info))
        return false;

    if (func_0017e184(stack_info.info.flags[0]) == 3) {
        self->seek_offset = (reader->file != 0 && func_001f1ebc(reader->file))
            ? func_001f1f34(reader->file) : 0;
    }
    return true;
}
