#include "game/screen.h"

/* [INFERENCE] Records the binding's alpha and pushes it with the stored colour to its
 * linked text surface. */
void func_0015e96c(struct BoundDisplayObject *object, int index, unsigned char alpha)
{
    struct DisplayBinding *binding = object->bindings[index];
    binding->alpha = alpha;
    func_0015e3f4(binding->payload.link, binding->red, binding->green, binding->blue, alpha);
}
