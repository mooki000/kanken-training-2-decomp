#include "game/wave_player.h"

extern "C" W15iWaveSound *func_001d9c74(W15iWaveSound *sound)
{
    sound->vtable = data_00224aac;
    sound = W15iWaveSound::FromPlayer(func_001d603c(&sound->player));
    sound->vtable = data_0022459c;
    sound->active = 3;
    return sound;
}
