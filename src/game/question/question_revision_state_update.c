#include "game/sound_cache_registration.h"

int func_001b4920(struct SoundResourceCache *state)
{
    if (state->enabled && state->previous != state->current) {
        state->previous = state->current;
        return state->current;
    }
    return -1;
}
