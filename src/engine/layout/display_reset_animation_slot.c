#include "game/screen.h"

#include "game/animation.h"

void func_0015eaa8(struct BoundDisplayObject *object, int index)
{
    struct DisplayBinding *slot = object->bindings[index];
    slot->mode = 0;
    slot->duration = 0.0f;
}
