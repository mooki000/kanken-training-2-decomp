#include "game/screen.h"

static __inline void set_part_top(struct DisplayBinding *binding, unsigned char red,
                                  unsigned char green, unsigned char blue,
                                  unsigned char alpha)
{
    func_0015e57c(binding->payload.surface, red, green, blue, alpha);
}

void func_00170014(struct BoundDisplayObject *object, unsigned char red,
                   unsigned char green, unsigned char blue, unsigned char alpha)
{
    set_part_top(object->bindings[0], red, green, blue, alpha);
}
