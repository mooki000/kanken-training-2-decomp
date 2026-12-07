#include <string.h>
#include "game/functions.h"
#include "game/radar.h"
#include "game/render_state.h"
#include "game/wave2_pure_c_decls.h"

extern int func_0013396c(struct W6eGpuBuffer *object);

static int alloc_buffer(struct W6eGpuBuffer *object,
                        struct W6eGpuBufferPayload *buffer,
                        unsigned mode, unsigned size)
{
    buffer->mode = (int)mode;
    buffer->byte_size = size;
    return func_0013396c(object);
}

static void buffer_data_impl(unsigned target, unsigned size, const void *data,
                             unsigned usage, struct GpuState *state)
{
    struct W6eGpuBuffer *object;
    struct W6eGpuBufferPayload *buffer;
    unsigned mode;
    unsigned short kind;

    if (size == 0)
        return;

    kind = (unsigned short)target;
    mode = (target >> 16) << 16;

    switch (kind) {
    case 0x8892:
        object = data_00242a14.storage->array_buffer;
        break;
    case 0x8893:
        object = data_00242a14.storage->element_buffer;
        break;
    default:
        return;
    }

    if ((mode & 0xff000000u) == 0)
        mode |= 0x01000000u;
    if ((mode & 0x00ff0000u) == 0)
        mode |= 0x00010000u;

    buffer = object->payload.buffer;
    if (buffer->device_memory != 0) {
        if (buffer->byte_size != size || (unsigned)buffer->mode != mode)
            func_0018c784(object);
    }

    if (buffer->device_memory == 0) {
        buffer->usage = (unsigned short)usage;
        if (!alloc_buffer(object, buffer, mode, size))
            return;
    }

    if (data != 0) {
        buffer->client_data = data;
        switch (mode) {
        case 0x01010000u:
        case 0x01020000u:
        case 0x01030000u:
            memcpy(buffer->host_memory, buffer->client_data,
                   buffer->byte_size);
            break;
        case 0x02010000u:
            /* DMP client-pointer zero-copy mode (0x02010000); gx_gl_release_gpu_buffer.c never frees this mode. */
            buffer->device_memory = (void *)buffer->client_data;
            break;
        }

        switch (mode) {
        case 0x01020000u:
        case 0x01030000u:
            func_0018c5f0(buffer->device_memory, buffer->host_memory,
                          buffer->byte_size);
            break;
        case 0x02020000u:
        case 0x02030000u:
            func_0018c5f0(buffer->device_memory, buffer->client_data,
                          buffer->byte_size);
            break;
        }

        switch (mode) {
        case 0x01010000u:
        case 0x02010000u:
            func_0013776c(buffer->device_memory, buffer->byte_size);
            break;
        }
    }

    state->dirty |= 2u;
}

void func_0018d8e4(unsigned target, unsigned size, const void *data, unsigned usage)
{
    buffer_data_impl(target, size, data, usage, data_00242fd0);
}
