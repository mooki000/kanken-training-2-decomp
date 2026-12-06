#include "game/render_state.h"

/* [INFERENCE] Exact TextureBinding layout matching src/sdk/gx/gx_gl_alloc_texture_object.c. */
struct TextureBinding {
    void *resource;
    void *auxiliary;
    unsigned size;
    unsigned char reserved0c[0x30];
    unsigned module;
    unsigned identifier;
};

static void release_device_memory(struct TextureBinding *binding, unsigned kind)
{
    void (*release)(unsigned, unsigned, unsigned, void *) = data_002429f8;
    if (binding->resource && release)
        release(binding->module, kind, binding->identifier, binding->resource);
}

static void release_host_memory(struct TextureBinding *binding, unsigned kind)
{
    if (binding->auxiliary) {
        void (*release)(unsigned, unsigned, unsigned, void *) = data_002429f8;
        if (release)
            release(0x10000, kind, binding->identifier, binding->auxiliary);
    }
}

/* [INFERENCE] Releases device and/or host backing allocations for a TextureBinding
 * according to mode, then clears resource, auxiliary, and size. */
void func_0018c9d4(int mode, struct TextureBinding *binding)
{
    /* ORIGINAL BUG: binding is not null-checked before dereferencing fields. */
    switch (mode) {
    case 0x02010000:
        break;
    case 0x02020000:
    case 0x02030000:
        release_device_memory(binding, 0x101);
        break;
    case 0x01010000:
        release_host_memory(binding, 0x101);
        break;
    case 0x01020000:
    case 0x01030000:
        release_device_memory(binding, 0x101);
        release_host_memory(binding, 0x101);
        break;
    }
    binding->resource = 0;
    binding->auxiliary = 0;
    binding->size = 0;
}
