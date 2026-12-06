#include "game/command_state.h"
#include "game/exp_heap.h"
#include "game/messages.h"

void func_001757dc(struct MessageLayout *state)
{
    state->x = 0.0f;
    state->y = 0.0f;
    state->text = 0;
    state->buffer = func_0019d798(1, 4, 0x20100);
    state->position = 0;
    func_00181a4c(14, state->position, state->position, 3, 128);
}
