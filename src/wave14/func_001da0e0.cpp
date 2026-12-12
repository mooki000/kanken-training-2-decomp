#include "game/layout_draw.h"

extern "C" void func_001da0e0(LayoutDrawState *state)
{
    state->base.geometry->charCount = 0;
    nw::font::DispStringBuffer *buffer = state->base.geometry;
    buffer->ClearCommand();
    buffer->commandBufferSize = 0;
}
