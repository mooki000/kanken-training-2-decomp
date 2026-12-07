#include "game/audio_voice.h"

struct AudioLfo {
    float depth;
    unsigned int speed;
    unsigned int delay;
    unsigned char range;
    unsigned char wave;
    unsigned short pad0e;
    unsigned int counter;
    float phase;
    float cached_value;
    unsigned char flag1c;
    unsigned char refresh_random;
};

float func_0017e6c8(struct AudioLfo *lfo)
{
    float value;

    if (lfo->depth == 0.0f) {
        return 0.0f;
    }
    if (lfo->counter < lfo->delay) {
        return 0.0f;
    }

    {
        /* ORIGINAL BUG: lfo->wave (0..255) is not bounds-checked against the
         * 128-entry converter table before indexing bss_004b8440.entries[]. */
        float (*converter)(float) = bss_004b8440.entries[lfo->wave];
        if (converter == 0) {
            value = 1.0f;
        } else if (lfo->wave != 4) {
            value = converter(lfo->phase);
        } else {
            if (lfo->refresh_random == 0) {
                value = lfo->cached_value;
            } else {
                value = converter(lfo->phase);
                lfo->cached_value = value;
            }
        }
    }

    value = value * lfo->depth;
    return value * (float)lfo->range;
}
