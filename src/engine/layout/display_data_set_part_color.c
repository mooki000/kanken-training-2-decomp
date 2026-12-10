#include "game/screen.h"

/* [INFERENCE] Colour counterpart of func_0015e96c (display_data_set_part_alpha.c): records
 * the binding's RGBA and pushes the stored colour to its linked text surface. */
void func_0015e998(struct BoundDisplayObject *object, int index, unsigned char red,
                   unsigned char green, unsigned char blue, unsigned char alpha)
{
    struct DisplayBinding *binding = object->bindings[index];
    binding->red = red;
    binding->green = green;
    binding->blue = blue;
    binding->alpha = alpha;
    /* Output-shaping: passing the stored channels, not the incoming arguments, selects the
     * original registers (the argument spelling compiles to 0x48 bytes against 0x44). */
    func_0015e3f4(binding->payload.link, binding->red, binding->green, binding->blue,
                  binding->alpha);
}
