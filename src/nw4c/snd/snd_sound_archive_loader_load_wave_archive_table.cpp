/* SPDX-License-Identifier: GPL-3.0-only
 * Adapted from ctrdecomp/NintendoWare4Ctr sources/libraries/snd/snd_SoundArchiveLoader.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-06: isolated SoundArchiveLoader::LoadWaveArchiveTable (func_0014077c)
 * using canonical game/archive.h declarations without local extern blocks.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
/* [INFERENCE] NW4C SoundArchiveLoader::LoadWaveArchiveTable: reads the CWAR
 * file header into a 32-byte-aligned stack buffer, allocates the individual
 * wave archive table in device memory, copies the table marker, initializes
 * the reader table, and registers the loaded file address. */
#include <cstring>
#include <preinclude.h>
#include <stdint.h>
#include <nw/snd/snd_SoundArchive.h>
#include <nw/snd/snd_SoundMemoryAllocatable.h>
#include "game/archive.h"
#include "game/functions.h"

namespace {

const u32 REQUIRED_SIZE_FOR_LOAD_WARC_FILE_HEADER = NW_ROUND_UP_32B(0x2c + 32);

struct LoaderVTable {
    unsigned int reserved00[2];
    const void *(*set_file_address)(void *self, unsigned int file_id, const void *addr);
    unsigned int reserved0c;
    const void *(*get_file_address)(const void *self, unsigned int file_id);
};

struct LoaderView {
    const LoaderVTable *vtable;
    const nw::snd::SoundArchive *archive;
};

static inline bool is_device_memory(uintptr_t memory, u32 size)
{
    const uintptr_t head = func_0019d058();
    const uintptr_t tail = head + func_0019d048();
    if (head <= memory && (memory + size) <= tail) {
        return true;
    }
    return false;
}

} // namespace

extern "C" const void *func_0014077c(LoaderView *self,
                                     nw::snd::SoundArchive::ItemId warcId,
                                     nw::snd::SoundMemoryAllocatable *pAllocator,
                                     size_t loadBlockSize)
{
    nw::snd::SoundArchive::FileId fileId = self->archive->GetItemFileId(warcId);
    const void *fileAddr = self->vtable->get_file_address(self, fileId);
    if (fileAddr != NULL) {
        return fileAddr;
    }

    u32 waveCount;
    {
        nw::snd::SoundArchive::WaveArchiveInfo info;
        if (!self->archive->ReadWaveArchiveInfo(warcId, &info)) {
            return NULL;
        }
        if (info.waveCount == 0) {
            return NULL;
        }
        waveCount = info.waveCount;
    }

    u32 headerSize;
    {
        u8 rawHeaderBuf[REQUIRED_SIZE_FOR_LOAD_WARC_FILE_HEADER];
        void *headerBuf = (void *)(((uintptr_t)rawHeaderBuf + 31u) & ~31u);

        if (func_001839cc(self, fileId, headerBuf, 0x2c, 0, loadBlockSize) != 0x2c) {
            return NULL;
        }

        const struct ArchiveFile *headerFile = static_cast<const struct ArchiveFile *>(headerBuf);
        headerSize = func_00183c54(headerFile);
        u32 minSize = func_001440ec(headerFile);
        if (minSize > headerSize) {
            return NULL;
        }
    }

    u32 allocSize = headerSize + waveCount * 4 + 4;
    void *buffer = pAllocator->Alloc(allocSize);
    if (!is_device_memory((uintptr_t)buffer, allocSize)) {
        return NULL;
    }

    if (func_001839cc(self, fileId, buffer, headerSize, 0, loadBlockSize) != static_cast<s32>(headerSize)) {
        return NULL;
    }

    u8 *dst = static_cast<u8 *>(buffer) + headerSize;
    const unsigned *src = &data_00220b58;
    std::memcpy(dst, src, 4);

    struct ArchiveReader reader;
    func_00183c84(&reader, static_cast<const struct ArchiveFile *>(buffer), 1);
    func_00140970(&reader);

    self->vtable->set_file_address(self, fileId, buffer);
    return buffer;
}
