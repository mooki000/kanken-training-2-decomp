#include "game/screen.h"
#include <nw/lyt/lyt_Layout.h>

/* [INFERENCE] Slot 11 is Layout::SetAnimationEnable. The selected transform
 * becomes the current target for frame updates on this binding. */
extern "C" void func_0015e8c4(BoundDisplayObject *object, int index, int selected)
{
    DisplayBinding *binding = object->bindings[index];
    if (selected >= 0 && binding->animation_count > selected) {
        /* Retain the comparison against the no-selection sentinel: its
         * spelling determines the signed test emitted by ARMCC. */
        if (-1 < binding->resource_index)
            binding->layout->SetAnimationEnable(binding->animations[binding->resource_index], false);
        binding->payload.previous_animation = binding->resource_index;
        binding->resource_index = selected;
        binding->layout->SetAnimationEnable(binding->animations[selected], true);
        binding->target = binding->animations[binding->resource_index];
    }
}
