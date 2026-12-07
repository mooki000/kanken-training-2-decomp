/* SPDX-License-Identifier: GPL-3.0-only
 * Adapted from ctrdecomp/NintendoWare4Ctr sources/libraries/snd/snd_SoundArchiveLoader.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: isolated native nw::snd::internal::SoundArchiveLoader::LoadWaveArchiveTable
 * (0x0014077c) using the canonical native SoundArchiveLoader class from
 * include/nw/snd/snd_SoundArchiveLoader.h (zero manual vtables or _ZTV definitions).
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <cstring>
#include <preinclude.h>
#include <stdint.h>
#include <nw/snd/snd_SoundArchiveLoader.h>
#include <nw/snd/snd_SoundMemoryAllocatable.h>
#include "game/archive.h"
#include "game/functions.h"

namespace nw {
namespace snd {
namespace internal {

namespace {

const u32 REQUIRED_SIZE_FOR_LOAD_WARC_FILE_HEADER = NW_ROUND_UP_32B(0x2c + 32);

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

const void *SoundArchiveLoader::LoadWaveArchiveTable(
    SoundArchive::ItemId warcId,
    SoundMemoryAllocatable *pAllocator,
    size_t loadBlockSize)
{
    SoundArchive::FileId fileId = m_pSoundArchive->GetItemFileId(warcId);
    const void *fileAddr = GetFileAddressImpl(fileId);
    if (fileAddr != NULL) {
        return fileAddr;
    }

    u32 waveCount;
    {
        SoundArchive::WaveArchiveInfo info;
        if (!m_pSoundArchive->ReadWaveArchiveInfo(warcId, &info)) {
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

        if (func_001839cc(this, fileId, headerBuf, 0x2c, 0, loadBlockSize) != 0x2c) {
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

    if (func_001839cc(this, fileId, buffer, headerSize, 0, loadBlockSize) != static_cast<s32>(headerSize)) {
        return NULL;
    }

    u8 *dst = static_cast<u8 *>(buffer) + headerSize;
    const unsigned *src = &data_00220b58;
    std::memcpy(dst, src, 4);

    struct ArchiveReader reader;
    func_00183c84(&reader, static_cast<const struct ArchiveFile *>(buffer), 1);
    func_00140970(&reader);

    SetFileAddressToTable(fileId, buffer);
    return buffer;
}

} // namespace internal
} // namespace snd
} // namespace nw
