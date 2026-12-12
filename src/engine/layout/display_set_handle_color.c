#include "game/resource_runtime.h"
#include "game/scene_enter_decls.h"

/* [INFERENCE] The type codes select a pane color, both text colors, or a
 * material color. Both calls for type 5 use the same channel values. */
static void apply_color(struct ResourceEvent *object, unsigned char red,
                        unsigned char green, unsigned char blue, unsigned char alpha)
{
    if (!object)
        return;
    switch (func_0017a9a0(&object->bound.base, 0)) {
    case 3:
        func_00170088(&object->bound.base, red, green, blue, alpha);
        break;
    case 5:
        func_00170014(&object->bound, red, green, blue, alpha);
        func_0016fff8(&object->bound, red, green, blue, alpha);
        break;
    case 6:
        func_00170030(&object->bound.base, red, green, blue, alpha);
        break;
    }
}

/* Keep the slot lookup separate from the handle operation. Store the four
 * bytes even when there is no bound object, then dispatch the cached color.
 * OUTPUT-SHAPING (two spellings, c046 review a-F01/b-F01, re-probed):
 *  - the dispatch passes the stored handle->color[0..3] bytes, not the
 *    incoming arguments (the argument spelling compiles to 0xd0 bytes
 *    against the original 0xd4);
 *  - this helper stays a separate static function; writing its body directly
 *    in func_00175ab8 mismatches from +0x15. */
static void set_handle_color(struct W8DisplayHandle *handle, unsigned char red,
                             unsigned char green, unsigned char blue, unsigned char alpha)
{
    if (handle) {
        handle->color[0] = red;
        handle->color[1] = green;
        handle->color[2] = blue;
        handle->color[3] = alpha;
        apply_color(handle->object, handle->color[0], handle->color[1],
                    handle->color[2], handle->color[3]);
    }
}

void func_00175ab8(struct W8DisplaySet *screen, int index, unsigned char red,
                   unsigned char green, unsigned char blue, unsigned char alpha)
{
    /* No range check. The caller must supply a slot in handles[32];
     * the handwriting controller also colors slots 8..27 in states 14 and 15. */
    set_handle_color(screen->handles[index], red, green, blue, alpha);
}
