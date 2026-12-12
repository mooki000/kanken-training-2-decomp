#include "game/w11_control.h"
void func_0016ff08(struct DictionaryChoiceCollection *screen, int index, float x, float y)
{
    struct ChoiceDisplayHandle *slot = screen->entries[index];
    if (slot != 0) {
        struct BoundDisplayObject *object = slot->object != 0 ? &slot->object->bound : 0;
        /* ORIGINAL BUG: an existing slot's null object is not checked before the stores. */
        object->base.position[0] = x;
        object->base.position[1] = y;
        switch (func_0017a9a0(&object->base, 0)) {
        case 5:
            func_0015e684(object, 0,
                          object->base.position[0], object->base.position[1], object->base.position[2]);
            break;
        case 6:
            func_00181700(object,
                          object->base.position[0], object->base.position[1], object->base.position[2]);
            break;
        }
    }
}
