#include "game/bss_0049ecf0.h"
#include "game/render_resource.h"
#include "game/render_state.h"

void func_0011dab4(unsigned format, int width, int height, unsigned memory_type)
{
    struct CommandResource *resource = bss_0049ecf0.selected[bss_0049ecf0.resource_index];
    unsigned bpp;
    void *memory;

    switch (format) {
    case 0x8051u:
        bpp = 3u;
        break;
    case 0x8056u:
    case 0x8057u:
    case 0x8d62u:
        bpp = 2u;
        break;
    default:
        bpp = 0u;
        break;
    }

    if (bpp == 0u) {
        return;
    }

    if (memory_type != 0x10000u && memory_type != 0x20000u && memory_type != 0x30000u) {
        return;
    }

    {
        struct AllocationSystem *alloc = &data_002429f4;
        if (resource->memory != 0 && alloc->release != 0) {
            alloc->release(resource->module, 0x104u, resource->id, resource->memory);
        }

        if (alloc->allocate != 0) {
            memory = alloc->allocate(memory_type, 0x104u, resource->id,
                                     bpp * (unsigned)width * (unsigned)height);
        } else {
            memory = 0;
        }
    }

    resource->module = memory_type;
    resource->memory = memory;
    resource->format = format;
    resource->width = width;
    resource->height = height;
}
