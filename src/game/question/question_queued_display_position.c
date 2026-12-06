#include "game/character_panel.h"

void func_001793e4(struct CharacterPanel *state, int active)
{
    struct WidgetSlot *handle = state->slots[7];
    struct BoundDisplayObject *object;
    if (!handle || !handle->object)
        return;
    func_001963f8(&handle->object->bound);
    if (active) {
        if (state->slots[7] && state->slots[7]->object)
            state->slots[7]->state.flags &= ~1u;
        object = &handle->object->bound;
        object->base.position[2] = 2.7f;
        switch (func_0017a9a0(&object->base, 0)) {
        case 6:
            func_00181700(object, object->base.position[0],
                         object->base.position[1], object->base.position[2]);
            break;
        case 5:
            func_0015e684(object, 0, object->base.position[0],
                         object->base.position[1], object->base.position[2]);
            break;
        }
    } else {
        if (state->slots[7] && state->slots[7]->object)
            state->slots[7]->state.flags |= 1;
        object = &handle->object->bound;
        object->base.position[2] = 0.6f;
        switch (func_0017a9a0(&object->base, 0)) {
        case 6:
            func_00181700(object, object->base.position[0],
                         object->base.position[1], object->base.position[2]);
            break;
        case 5:
            func_0015e684(object, 0, object->base.position[0],
                         object->base.position[1], object->base.position[2]);
            break;
        }
    }
    func_00181448(&handle->object->bound);
}
