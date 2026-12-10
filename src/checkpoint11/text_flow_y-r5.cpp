#define NW_RELEASE
#include "game/text_flow.h"

static float next_flow_y(const TextFlowState *state, float advance)
{
    return state->position.y + advance;
}

extern "C" void func_0017a5f0(TextFlowState *state,
                              nw::font::PrintContext<wchar_t> *receiver,
                              nw::ut::Rect *bounds, float multiplier)
{
    float advance = state->advance_y * multiplier;
    float next_y, x;
    if (state->scaled_advance)
        advance = state->advance_y * state->multiplier;
    next_y = next_flow_y(state, advance);
    x = state->position.x;
    if (next_y > state->line_limit) {
        if (bounds) {
            bounds->left = x;
            bounds->top = state->position.y;
        } else {
            nw::font::WideTextWriter &target = *receiver->writer;
            x -= state->advance_x;
            state->position.x = x;
            float y = state->resetY();
            state->position.y = y;
            target.m_CursorPos.x = x;
            target.m_CursorPos.y = y;
        }
        return;
    }
    if (bounds) {
        bounds->left = x;
        bounds->bottom = next_flow_y(state, advance);
    } else {
        nw::font::WideTextWriter *target = receiver->writer;
        state->position.y = next_y;
        target->m_CursorPos.x = x;
        target->m_CursorPos.y = next_y;
    }
}
