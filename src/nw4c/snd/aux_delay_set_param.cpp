#include <string.h>
#include "game/input_runtime.h"
#include "game/audio_dsp.h"
#include "game/aux_effect.h"

struct DelayParams {
    unsigned delay_ms;
    float gain;
    float feedback;
    unsigned char quad;
};


extern "C" int func_00151b90(AuxEffectState *state, const DelayParams *param)
{
    if (state->channel != 0 && state->channel != 1)
        return 0;
    unsigned size = 0;
    if (state->buffer)
        size = state->size;
    if (!state->buffer || !size)
        return 0;
    if (param->feedback < 0.0f || param->feedback > 1.0f)
        return 0;
    if (param->gain < 0.0f || param->gain > 1.0f)
        return 0;
    unsigned frames = (param->delay_ms * 1000u) / 4888u;
    if (frames == 0)
        frames = 1;
    unsigned channels = param->quad ? 4u : 2u;
    if (size < channels * frames * 640u)
        return 0;
    /* ORIGINAL BUG: unused command fields (including command.value, reserved04,
     * and data) are left uninitialized on the stack; func_0014ded8 reads
     * update->value unconditionally to update the global latch snapshot even
     * when command.flags == 4. */
    ShortInputUpdate command;
    command.parameters[0] = (unsigned short)frames;
    command.mode = (unsigned short)channels;
    command.parameters[1] = (unsigned short)(unsigned)(param->gain * 128.0f);
    float fb = param->feedback;
    if (fb > 0.95f) fb = 0.95f;
    command.parameters[2] = (unsigned short)(int)((1.0f - fb) * 128.0f);
    command.parameters[3] = (unsigned short)(int)(fb * 128.0f);
    command.flags = 4;
    memset(state->buffer, 0, state->size);
    func_00183034(state->buffer, state->size);
    int index = state->channel;
    return func_0014ded8(func_001861e0(), (signed char)index, &command);
}
