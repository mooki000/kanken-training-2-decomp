#include "game/memory.h"

struct StrmSeekFile {
    PacketStream *stream;
    unsigned int base_offset;
};

extern "C" unsigned short bss_004e31a0[16];

extern "C" int func_001d46f8(StrmSeekFile *self, unsigned short *out_yn1,
                             unsigned short *out_yn2, int block_index, int channel_count)
{
    int i;
    unsigned int offset = 8u + (self->base_offset + ((unsigned int)channel_count << 2) * (unsigned int)block_index);
    self->stream->seek(offset, 0);
    if (self->stream->read(bss_004e31a0, 0x20u) != 0x20u) {
        return 0;
    }
    /* ORIGINAL BUG: channel_count is not bounds-checked against the 8-channel
     * (16-halfword) capacity of bss_004e31a0. */
    for (i = 0; i < channel_count; ++i) {
        out_yn1[i] = bss_004e31a0[i * 2];
        out_yn2[i] = bss_004e31a0[i * 2 + 1];
    }
    return 1;
}
