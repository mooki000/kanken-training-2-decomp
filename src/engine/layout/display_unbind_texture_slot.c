#include "game/display_animation.h"
#include "game/material.h"
#include "game/screen.h"


void func_001810e4(struct BoundDisplayObject *object, int index)
{
    struct DisplayBinding *slot = object->bindings[index];
    slot->payload.texture_mode = 2;
    func_00181100(object, -1, 0);
}
