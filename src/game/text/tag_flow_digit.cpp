#define NW_RELEASE
#include <cstring>
#include "game/text_flow.h"

/* [INFERENCE] The encoded digit accumulates two decimal fields, then restores
 * the writer cursor when the four-part tag is complete. */
extern "C" unsigned char func_001af644(TextFlowState *state,
    unsigned short code, nw::font::PrintContext<wchar_t> *context)
{
    unsigned char active = state->collecting_digit;
    if (!active)
        return active;
    float digit = code - 1;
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
        /* ORIGINAL BUG: a zero fixed width is not rejected. */
        nw::font::WideTextWriter *writer = context->writer;
        state->multiplier /= state->fixed_width;
        writer->m_FixedWidth = state->fixed_width;
        state->height = func_0017a6c8(writer);
        std::memcpy(&state->advance_x, &writer->m_FixedWidth, sizeof(float));
        state->advance_y = func_0017a690(writer);
        /* Preserve the coordinate representations, then restore just X/Y;
         * the writer's Z coordinate is not part of the saved point. */
        std::memcpy(&state->position.x, &state->origin.x, sizeof(float));
        std::memcpy(&state->position.y, &state->origin.y, sizeof(float));
        std::memcpy(&writer->m_CursorPos, &state->position, sizeof(state->position));
        state->collecting_digit = 0;
    }
    return true;
}
