#include "game/scene_lifecycle.h"
#include "game/audio_voice.h"

void func_00183758(struct AudioVoice *voice)
{
    if (voice->group == 0)
        return;
    func_001835b8(voice->group);
    func_00183550(voice->group);
    voice->group = 0;
    voice->flag138 = 0;
    voice->flag139 = 0;
    if (voice->callback != 0)
        voice->callback(voice, 0, voice->callback_data);
    if (voice->flag13a != 0) {
        voice->flag13a = 0;
        func_00182994(func_00185cc0(), voice);
    }
}
