#include "game/sound_task.h"
#include "game/wave_player.h"

extern "C" W15iWaveSound *func_0014bd78(W15iWaveSound *sound, SoundPoolStorage *owner)
{
    sound = static_cast<W15iWaveSound *>(func_00180444(sound));
    sound->vtable = data_00224aac;
    sound->owner = owner;
    sound->flags120[0] = false;
    sound->flags120[1] = false;
    return W15iWaveSound::FromPlayer(func_0014d544(&sound->player));
}
