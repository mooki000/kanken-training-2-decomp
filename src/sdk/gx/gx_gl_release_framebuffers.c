/* [INFERENCE] Release the framebuffer registry. Ported from the uncredited
 * c012 teardown to the current shared framebuffer and callback contracts.
 * The surface tag is opaque: compare addresses only, never treat the surface
 * as a Renderbuffer or inspect the pointee through another type. */
#include "game/render_state.h"
#include <stddef.h>
#include <string.h>

static void detach_renderbuffer(struct Renderbuffer *resource)
{
    struct FramebufferManager *manager = data_002426d8;
    struct Framebuffer *fb;
    for (fb = manager->framebuffers; fb; fb = fb->previous) {
        int i;
        for (i = 0; i < 2; ++i) {
            struct FramebufferAttachment *slot = &fb->attachments[i];
            if (slot->surface == (const void *)resource) {
                if (manager->bound_framebuffer == fb)
                    data_00242fd0->dirty |= 1;
                slot->surface = 0;
                /* Output-shaping: clear the three metadata words together
                 * after the surface. Named stores unroll the slot loop. */
                memset(slot, 0, offsetof(struct FramebufferAttachment, surface));
            }
        }
    }
}

/* Output-shaping: keep the nullable release helpers from the c012 proposal.
 * Both lists here have only non-null elements; these are the ordinary null
 * checks of the release operations, not evidence of null entries. */
static void release_renderbuffer(struct Renderbuffer *resource)
{
    if (resource) {
        detach_renderbuffer(resource);
        if (resource->memory && data_002429f8)
            data_002429f8(resource->module, 0x103, resource->handle, resource->memory);
        if (data_002429f8)
            data_002429f8(0x10000, 0x100, 0, resource);
    }
}

static void release_framebuffer(struct Framebuffer *fb)
{
    if (fb && data_002429f8)
        data_002429f8(0x10000, 0x100, 0, fb);
}

void func_00117f2c(void)
{
    struct Renderbuffer *resource;
    struct Framebuffer *fb;
    if (!data_002426d8)
        return;
    resource = data_002426d8->renderbuffers;
    while (resource) {
        struct Renderbuffer *next = resource->next;
        release_renderbuffer(resource);
        resource = next;
    }
    fb = data_002426d8->framebuffers;
    while (fb) {
        struct Framebuffer *next = fb->previous;
        release_framebuffer(fb);
        fb = next;
    }
    data_002426d8 = 0;
}
