#define NW_RELEASE
#include <cstring>
#include "game/text_flow.h"

static void set_cursor(nw::font::CharWriter *writer, float x, float y)
{
    writer->SetCursor(x, y);
}

extern "C" void func_001af59c(TextFlowState *state, nw::font::PrintContext<wchar_t> *receiver,
                   nw::ut::Rect *bounds)
{
    float advance = state->advance_x;
    float y;
    if (state->scaled_advance) {
        float multiplier = state->multiplier;
        advance = multiplier * advance;
    }
    y = state->position.y;
    if (y + advance > state->line_limit) {
        if (bounds) {
            std::memcpy(&bounds->left, &state->position.x, sizeof(float));
            std::memcpy(&bounds->top, &state->position.y, sizeof(float));
        } else {
            nw::font::WideTextWriter *target = receiver->writer;
            std::memcpy(&state->position.x, &state->origin.x, sizeof(float));
            float line_advance = state->advance_y;
            y = y + line_advance;
            state->position.y = y;
            std::memcpy(&target->m_CursorPos.x, &state->position.x, sizeof(float));
            target->m_CursorPos.y = y;
        }
        return;
    }
    if (bounds) {
        bounds->left = state->position.x + advance;
        std::memcpy(&bounds->bottom, &state->position.y, sizeof(float));
    } else {
        nw::font::WideTextWriter *target = receiver->writer;
        state->position.x += advance;
        set_cursor(target, state->position.x, state->position.y);
    }
}

