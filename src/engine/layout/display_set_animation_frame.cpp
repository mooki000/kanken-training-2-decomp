#include "game/screen.h"
#include <nw/lyt/lyt_Animation.h>

extern "C" void func_0015eac8(BoundDisplayObject *object, int index, float value)
{
    DisplayBinding *binding = object->bindings[index];
    binding->value = value;
    /* ORIGINAL BUG: unlike advance, setting a frame does not check target. */
    binding->target->SetFrame(value);
}
