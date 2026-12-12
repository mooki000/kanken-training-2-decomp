#include <string.h>
#include "game/resource_runtime.h"
#include "game/material.h"
#include "game/screen_transition.h"

/* [INFERENCE] onFinish passes its scene as well as the first-vector entry.
 * Screen and depth changes each require requeueing the display. */
void func_001ebb14(struct ScreenResourceManager *scene, struct DisplayResource4c *entry)
{
    (void)scene;
    if (!entry->dirty)
        return;

    /* ORIGINAL BUG: dirty operations assume an attached event. Missing
     * events are not skipped here as they are in scene cleanup. */
    if (entry->dirty & 0x200) {
        func_001963f8(&entry->object->bound);
        /* [INFERENCE] Slot zero belongs to the removed screen setter. */
        bound_display_set_screen(&entry->object->bound, 0, entry->screen);
        func_00181448(&entry->object->bound);
    }
    /* Same-type float copies preserve each component's representation.
     * Per-component memcpy selects the original core rather than VFP moves. */
    if (entry->dirty & 1) {
        memcpy(&entry->object->bound.base.position[0], &entry->position.x, sizeof(float));
        memcpy(&entry->object->bound.base.position[1], &entry->position.y, sizeof(float));
    }
    if (entry->dirty & 2) {
        func_001963f8(&entry->object->bound);
        memcpy(&entry->object->bound.base.position[2], &entry->position.z, sizeof(float));
        func_00181448(&entry->object->bound);
    }
    if (entry->dirty & 8) {
        memcpy(&entry->object->bound.base.scale[0], &entry->scale.x, sizeof(float));
        memcpy(&entry->object->bound.base.scale[1], &entry->scale.y, sizeof(float));
    }
    if (entry->dirty & 4) {
        memcpy(&entry->object->bound.base.rotation[0], &entry->rotation.x, sizeof(float));
        memcpy(&entry->object->bound.base.rotation[1], &entry->rotation.y, sizeof(float));
        memcpy(&entry->object->bound.base.rotation[2], &entry->rotation.z, sizeof(float));
    }
    if (entry->dirty & 0x10) {
        func_0015ea0c(&entry->object->bound, 0, entry->color[0], entry->color[1], entry->color[2]);
        func_0015e9dc(&entry->object->bound, 0, entry->color[3]);
    }
    if (entry->dirty & 0x20)
        func_0015e8c4(&entry->object->bound, 0, entry->animation);
    if (entry->dirty & 0x40)
        func_0015eac8(&entry->object->bound, 0, entry->frame);
    if (entry->dirty & 0x80)
        func_0015eaa8(&entry->object->bound, 0);
    if (entry->dirty & 0x100)
        func_0016f534(&entry->object->bound, 0, -1.0f);
    entry->dirty = 0;
}
