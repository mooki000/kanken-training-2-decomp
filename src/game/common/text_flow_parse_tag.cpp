#define NW_RELEASE
#include <cstring>
#include "game/text_flow.h"

int func_0015ebfc(TextFlowState *state, int code,
                  nw::font::PrintContext<wchar_t> *receiver)
{
    if (!(state->flags & 1))
        return 0;
    float digit = (float)(code - 1);
    switch (state->remaining) {
    case 4:
        state->fixed_width += digit * 10.0f;
        break;
    case 3:
        state->fixed_width += digit;
        break;
    case 2:
        state->multiplier += digit * 10.0f;
        break;
    case 1:
        state->multiplier += digit;
        break;
    }
    if (--state->remaining <= 0) {
        nw::font::WideTextWriter *target = receiver->writer;
        state->multiplier /= state->fixed_width;
        target->m_FixedWidth = state->fixed_width;
        state->height = func_0017a6c8(target);
        std::memcpy(&state->advance_x, &target->m_FixedWidth, sizeof(float));
        state->advance_y = func_0017a690(target);
        std::memcpy(&state->x, &state->origin_x, sizeof(float));
        std::memcpy(&state->y, &state->origin_y, sizeof(float));
        std::memcpy(&target->m_CursorPos.x, &state->x, sizeof(float) * 2);
        state->flags_word &= ~1u;
    }
    return 1;
}
