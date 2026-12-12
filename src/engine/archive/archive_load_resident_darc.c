#include "game/exp_heap.h"
#include "game/resource_runtime.h"
#include "game/resource_tables.h"
#include "game/runtime.h"
#include "game/scene_animation.h"
#include "game/screen.h"
#include "game/startup.h"

/* [INFERENCE] Layout operation selected by value: attach, layout or animation. */
extern void func_00196e14(struct ResourceEvent *event, int index, int operation,
                          void *data, const char *name);

static __inline void attach_archive(struct ResourceEvent *event, int index, void *data)
{
    func_00196e14(event, index, 0x30, data, 0);
}

static __inline void bind_layout(struct ResourceEvent *event, int index,
                                 void *data, const char *name)
{
    func_00196e14(event, index, 0x10, data, name);
}

static __inline void bind_animation(struct ResourceEvent *event, int index,
                                    void *data, const char *name)
{
    func_00196e14(event, index, 0x20, data, name);
}

static struct ResourceEvent *acquire_layout_event(struct ResourceEvent *event,
                                                  int index, int capacity)
{
    return func_0013566c(event, index, capacity, 0, 1, 0);
}

/* These setters apply only to type-3 slots. The DisplayBinding pointer
 * addresses the first member of the larger layout-pool record. */
static void set_visibility_mask(struct BoundDisplayObject *object, int slot, unsigned value)
{
    ((struct LayoutDisplayBinding *)object->bindings[slot])->visibility_mask = value;
}

static void set_transform_flags(struct BoundDisplayObject *object, int slot, unsigned value)
{
    ((struct LayoutDisplayBinding *)object->bindings[slot])->transform_flags = value;
}

static void setup_home_sign(int index, const char *layout_name, const char *anim_name)
{
    bss_0049db78.event = acquire_layout_event(bss_0049db78.event, index, 0x20);
    if (bss_0049db78.event) {
        attach_archive(bss_0049db78.event, index, bss_0049db78.allocation);
        bind_layout(bss_0049db78.event, index, bss_0049db78.allocation, layout_name);
        bind_animation(bss_0049db78.event, index, bss_0049db78.allocation, anim_name);
        bss_0049db78.event->bound.base.count_param = (float)bss_0049db78.count;
        bss_0049db78.event->bound.base.option_param = bss_0049db78.option_a;
        bss_0049db78.event->bound.base.mode_param = 0x5d;
        bss_0049db78.event->bound.screen = bss_0049db78.group;
        set_visibility_mask(&bss_0049db78.event->bound, index, 4);
        set_transform_flags(&bss_0049db78.event->bound, index, 7);
    }
}

/* func_00135908 sets the wrap bit on either animation boundary. */
static int animation_wrapped(const struct ResourceEvent *event, int slot)
{
    if ((event->bound.bindings[slot]->flags & 0x10) != 0)
        return 1;
    return 0;
}

static const unsigned char *first_entry(uintptr_t resource)
{
    return func_001971a0(resource, 0);
}

static unsigned resident_entry_size(void)
{
    const unsigned char *src = first_entry(0);

    /* ORIGINAL BUG: the lookup result, header and two offsets are trusted;
     * a null or short entry or malformed range can cause an invalid access. */
    if (src[0] == 'E' && src[1] == 'C' && src[2] == 'D') {
        return (src[13] << 16) + (src[14] << 8) + src[15];
    } else {
        const unsigned *table = data_0023fd80;
        const unsigned char *a = (const unsigned char *)table + table[0];
        const unsigned char *b = (const unsigned char *)table + table[1];
        return (unsigned)(b - a);
    }
}

void func_001050d8(void)
{
    if (!bss_0049db78.active)
        return;

    if (bss_0049db78.event && bss_0049db78.enabled == 0)
        func_00135908(bss_0049db78.event, 0);

    switch (bss_0049db78.pending) {
    case 0:
        /* The extent probe does a second lookup, not a read through source. */
        bss_0049db78.source = func_001971a0(0, 0);
        bss_0049db78.size = resident_entry_size();
        bss_0049db78.allocation = func_0019d798(4, 0x80, bss_0049db78.size);
        /* ORIGINAL BUG: allocation failure is not checked before the copy. */
        func_001110f0(bss_0049db78.allocation, 0,
                      bss_0049db78.source, bss_0049db78.size);
        setup_home_sign(0, "HomeNixSign", "HomeNixSign_InOut");
        /* ORIGINAL BUG: advances even when layout creation returned null. */
        bss_0049db78.pending = 1;
        break;
    case 1:
        /* ORIGINAL BUG: testing the wrap bit assumes both event and slot
         * exist, before the event null check in the release path. */
        if (animation_wrapped(bss_0049db78.event, 0) != 0) {
            if (bss_0049db78.event) {
                if (bss_0049db78.event->bound.active) {
                    func_0019d3b4(bss_0049db78.event);
                    --data_00242238.active_count;
                }
                bss_0049db78.event = 0;
            }
            if (bss_0049db78.allocation) {
                func_0019dc20(bss_0049db78.allocation);
                bss_0049db78.allocation = 0;
            }
            bss_0049db78.pending = 2;
        }
        break;
    case 2:
        bss_0049db78.active = 0;
        break;
    }
}
