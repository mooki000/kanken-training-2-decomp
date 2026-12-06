#include "game/audio_voice.h"
#include "game/layout.h"

void func_001c5a08(struct AudioChannelState *state, unsigned alignment)
{
    unsigned short flags = state->flags;
    state->flag0e = (unsigned char)alignment;
    state->flags = flags | 0x20;
}
