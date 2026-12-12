#include "game/audio_voice.h"

extern "C" void func_001c5994(AudioChannel *channel, const nn::snd::CTR::WaveBuffer *buffer)
{
    func_001c599c(channel->state, buffer);
}
