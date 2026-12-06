#include "game/service_result.h"

namespace {

struct SaveStream;

struct SaveStreamVTable {
    unsigned char reserved00[0x18];
    Result (*seek)(struct SaveStream *stream, long long offset);
    unsigned char reserved1c[0x0c];
    Result (*transfer)(struct SaveStream *stream, unsigned *transferred, void *buffer, unsigned size);
};

struct SaveStream {
    const struct SaveStreamVTable *vtable;
};

} // namespace

static unsigned result_field(Result code, unsigned mask, unsigned shift)
{
    return (code.value & mask) >> shift;
}

extern "C" int func_0019000c(struct SaveStream *stream, unsigned char *buffer,
                             int base_offset, int offset, unsigned size)
{
    int status = 0;
    unsigned transferred = 0;
    Result result = stream->vtable->seek(
        stream, (long long)(int)((unsigned int)base_offset + (unsigned int)offset));
    if ((result.value & 0x80000000u) == 0) {
        result = stream->vtable->transfer(stream, &transferred, buffer + offset, size);
    }
    if ((result.value & 0x80000000u) != 0) {
        status = 1;
        if ((int)result_field(result, 0x3fc00u, 10) == 0x11) {
            int desc = (int)result_field(result, 0x3ffu, 0);
            if (0x186 <= desc) {
                if (desc < 0x190) {
                    status = 2;
                }
            }
        }
    }
    return status;
}
