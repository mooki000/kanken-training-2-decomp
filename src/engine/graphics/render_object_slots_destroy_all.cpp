#include <preinclude.h>
#include <nw/gfx/gfx_GfxObject.h>

#include "game/render_object_slots.h"

/* [INFERENCE] Shutdown step called once from nnMain: destroys every slot's object. */
extern "C" void func_00102474(void)
{
    for (int i = 0; i < 8; ++i) {
        RenderObjectSlot &slot = bss_004989cc[i];
        nw::gfx::SafeDestroy(slot.object);
    }
}
