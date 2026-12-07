#include "game/animation.h"
#include "game/input.h"
#include "game/resource_runtime.h"
#include "game/runtime.h"
#include "game/w11_control.h"

/* [INFERENCE] Local helper decomposition for repeated display-object repositioning. */
static void set_bar_position(struct BoundDisplayObject *object, float x, float y)
{
    object->base.position[0] = x;
    object->base.position[1] = y;
    switch (func_0017a9a0(&object->base, 0)) {
    case 6:
        func_00181700(object, object->base.position[0], object->base.position[1], object->base.position[2]);
        break;
    case 5:
        func_0015e684(object, 0, object->base.position[0], object->base.position[1], object->base.position[2]);
        break;
    }
}

void func_0016f288(struct AnimationState *state, float value)
{
    float base = 76.0f;
    float y = 109.0f;
    if (state->slots[1] != 0) {
        /* ORIGINAL BUG: checks state->slots[1] instead of state->slots[2] and does not check ->asset before dereferencing. */
        set_bar_position(&state->slots[2]->asset->bound, base - value, y);
        if (state->slots[3] != 0) {
            set_bar_position(&state->slots[3]->asset->bound, base - value, y);
        }
    }
    {
        /* ORIGINAL BUG: state->drag_touch is dereferenced without a null check. */
        struct TouchMotion *touch = state->drag_touch;
        /* [INFERENCE] callee identity: func_001670e4 is inlined by armlink as vstmia r0, {s0..s3}. */
        func_001670e4(&touch->sample.rectangle, (base - state->bar_length) - value, 96.0f, state->bar_length, 26.0f);
        touch->sample.state = 1;
    }
}
