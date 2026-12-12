#include <preinclude.h>
#include <nn/snd.h>
#include "game/audio_voice.h"

extern "C" void func_001563a0(AudioChannelState* state, nn::snd::CTR::WaveBuffer* buffer);

extern "C" void func_00156398(AudioChannel* channel, nn::snd::CTR::WaveBuffer* buffer)
{
    func_001563a0(channel->state, buffer);
}
