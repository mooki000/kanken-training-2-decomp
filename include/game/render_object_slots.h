#ifndef GAME_RENDER_OBJECT_SLOTS_H
#define GAME_RENDER_OBJECT_SLOTS_H

namespace nw { namespace gfx { class GfxObject; } }

/* [INFERENCE] Eight 0xe0-byte render records following the camera selection
 * (bss_004989c0); only the owned NW4C graphics object at +0xdc is used here. Its
 * release is GfxObject::Destroy (virtual destructor, then Free through the allocator
 * reference at +4), so the field is typed as the GfxObject base. */
struct RenderObjectSlot {
    unsigned char reserved00[0xdc];
    nw::gfx::GfxObject *object;
};

extern "C" RenderObjectSlot bss_004989cc[8];

#endif
