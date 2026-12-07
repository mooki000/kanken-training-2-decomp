#include "game/screen.h"

static __inline void set_part_bottom(struct DisplayBinding *binding, unsigned char red,
                                     unsigned char green, unsigned char blue,
                                     unsigned char alpha)
{
    func_0015e534(binding->payload.surface, red, green, blue, alpha);
}

void func_0016fff8(struct BoundDisplayObject *object, unsigned char red,
                   unsigned char green, unsigned char blue, unsigned char alpha)
{
    set_part_bottom(object->bindings[0], red, green, blue, alpha);
}
