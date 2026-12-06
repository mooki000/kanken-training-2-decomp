#include "game/command_state.h"
#include "game/messages.h"

void func_0017771c(struct MessageLayout *state, unsigned value)
{
    state->position = value;
    func_00181a4c(14, value, value, 3, 0x80);
}
