#include "game/functions.h"
#include "game/screen.h"

void func_0015ea60(struct BoundDisplayObject *object, int index, int operation)
{
    struct DisplayBinding *slot = object->bindings[index];
    switch (operation) {
    case 0:
        slot->flags &= ~1u;
        break;
    case 1:
        slot->flags |= 1u;
        break;
    case 2:
        slot->flags ^= 1u;
        break;
    }
}
