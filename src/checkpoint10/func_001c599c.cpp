#include "game/audio_voice.h"
#include "game/stream_manager.h"
#include <nn/snd.h>

using nn::snd::CTR::WaveBuffer;

extern "C" void func_001c599c(AudioChannelState *receiver, const WaveBuffer *notification)
{
    StreamLockGuard lock(&receiver->mutex);
    for (WaveBuffer *current = receiver->pending; current; current = current->next) {
        if (current == notification) {
            if (notification->status != WaveBuffer::STATUS_DONE)
                receiver->dirty |= 2;
            break;
        }
    }
}
