#include "game/material.h"
#include "game/screen.h"

/* A texture binding uses a mode word where other binding kinds have a link. */

void func_00180404(struct BoundDisplayObject *object, int index)
{
    struct DisplayBinding *binding = object->bindings[index];
    binding->payload.texture_mode = 3;
}
