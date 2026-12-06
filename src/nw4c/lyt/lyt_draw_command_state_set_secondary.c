#include "game/event_route.h"
#include "game/runtime.h"

static unsigned *flush_if_nonempty(struct DrawCommandState *state, unsigned *commands)
{
    if (state->vertex_count != 0)
        commands = func_0016b42c(state, commands);
    return commands;
}

unsigned *func_001659fc(struct DrawCommandState *state, unsigned *commands,
                        const struct CommandVector *source, int count)
{
    if (state->secondary_components != count) {
        commands = flush_if_nonempty(state, commands);
        state->secondary_components = count;
    }
    if (count != 0) {
        if (count >= 2)
            commands = flush_if_nonempty(state, commands);
        state->current.z = (float)state->secondary_count;
        func_00192720(&state->secondary[state->secondary_count], source, (unsigned int)count * sizeof(*source));
        state->secondary_count += (unsigned char)count;
    }
    return commands;
}
