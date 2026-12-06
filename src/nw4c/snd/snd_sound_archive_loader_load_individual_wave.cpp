/* [INFERENCE] NW4C SoundArchiveLoader::LoadIndividualWave (0x00183d3c): ensures
 * the CWAR table is loaded, skips already-loaded waves, allocates device memory
 * with a 32-byte CIWV header, reads the wave payload, registers it, and flushes
 * cache. Explicit vtable pointers avoid VFE weak UND _ZTI references. */
#include <cstring>
#include <stdint.h>
#include "game/archive.h"

extern "C" {
uintptr_t CTR_OS_GetDeviceMemoryAddress(void);
unsigned int CTR_OS_GetDeviceMemorySize(void);
unsigned int _ZNK2nw3snd12SoundArchive13GetItemFileIdEj(const void *archive, unsigned int item_id);
const void *func_0014077c(void *loader, unsigned int warc_id,
                          void *allocator, unsigned int block_size);
int func_00140dac(const struct ArchiveReader *reader, int index);
int func_001839cc(void *loader, unsigned int file_id,
                  void *buffer, unsigned int size, int offset, unsigned int block_size);
unsigned int func_00183030(void *buffer, unsigned int size);
}

namespace {

struct SoundMemoryAllocatableView;
struct SoundMemoryAllocatableVTable {
    void *slots[2];
    void *(*alloc)(SoundMemoryAllocatableView *self, unsigned int size);
};
struct SoundMemoryAllocatableView {
    const SoundMemoryAllocatableVTable *vtable;
};

struct SoundArchiveLoaderView;
struct SoundArchiveLoaderVTable {
    void *slots[4];
    const void *(*get_file_address_impl)(const SoundArchiveLoaderView *self, unsigned int file_id);
};
struct SoundArchiveLoaderView {
    const SoundArchiveLoaderVTable *vtable;
    const void *sound_archive;
};

struct IndividualWaveHeader32 {
    unsigned int signature;
    unsigned int fileId;
    unsigned int waveIndex;
    unsigned char padding[20];
};

static inline const void *get_wave_address(const struct ArchiveReader *reader, unsigned int index)
{
    if (!reader->initialized) {
        return 0;
    }
    return func_00183bfc(reader, index);
}

static inline bool is_device_memory(uintptr_t memory, unsigned int size)
{
    const uintptr_t head = CTR_OS_GetDeviceMemoryAddress();
    const uintptr_t tail = head + CTR_OS_GetDeviceMemorySize();
    if (head <= memory && (memory + size) <= tail) {
        return true;
    }
    return false;
}

} // namespace

extern "C" bool func_00183d3c(SoundArchiveLoaderView *self,
                              unsigned int warcId,
                              unsigned int waveIndex,
                              SoundMemoryAllocatableView *pAllocator,
                              unsigned int loadBlockSize)
{
    unsigned int fileId = _ZNK2nw3snd12SoundArchive13GetItemFileIdEj(self->sound_archive, warcId);
    const void *fileAddr = self->vtable->get_file_address_impl(self, fileId);
    if (fileAddr == 0) {
        fileAddr = func_0014077c(self, warcId, pAllocator, loadBlockSize);
        if (fileAddr == 0) {
            return false;
        }
    }

    struct ArchiveReader reader;
    func_00183c84(&reader, static_cast<const struct ArchiveFile *>(fileAddr), 1);
    if (get_wave_address(&reader, waveIndex) != 0) {
        return true;
    }

    unsigned int waveSize = func_00140dac(&reader, waveIndex);
    unsigned int allocSize = waveSize + sizeof(IndividualWaveHeader32);
    void *buffer = pAllocator->vtable->alloc(pAllocator, allocSize);
    if (buffer == 0) {
        return false;
    }

    if (!is_device_memory((uintptr_t)buffer, allocSize)) {
        return false;
    }

    /* ORIGINAL BUG: padding[20] in IndividualWaveHeader32 is uninitialized when copied. */
    IndividualWaveHeader32 info;
    info.signature = 0x56574943u;
    info.fileId = fileId;
    info.waveIndex = waveIndex;
    std::memcpy(buffer, &info, sizeof(info));

    unsigned char *waveBuf = static_cast<unsigned char *>(buffer) + sizeof(IndividualWaveHeader32);
    unsigned int waveOffset = func_00140dd4(&reader, static_cast<int>(waveIndex));
    if (func_001839cc(self, fileId, waveBuf, waveSize, static_cast<int>(waveOffset), loadBlockSize) !=
        static_cast<int>(waveSize)) {
        return false;
    }

    func_00183bc8(&reader, waveIndex, waveBuf);
    func_00183030(waveBuf, waveSize);
    return true;
}
