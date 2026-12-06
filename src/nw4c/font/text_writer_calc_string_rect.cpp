/* [INFERENCE] Multi-line string bounding-rect accumulator over TextWriterState
 * and TextBounds (sibling of src/wave20/func_00134190.cpp); helper names inferred. */
#include "game/text_writer.h"

static inline float min_f(float a, float b) { return (a <= b) ? a : b; }
static inline float max_f(float a, float b) { return (a >= b) ? a : b; }

extern "C" void func_0013420c(struct TextWriterState *writer, struct TextBounds *bounds,
                              const unsigned short *text, int length)
{
    /* ORIGINAL BUG: writer, bounds, and text are not null-checked, and the
     * do-while loop invokes func_00186afc at least once even when length <= 0. */
    const unsigned short *cursor = text;
    const unsigned short *end = text + length;
    int remaining = length;
    bounds->left = 0.0f;
    bounds->right = 0.0f;
    bounds->top = 0.0f;
    bounds->bottom = 0.0f;
    writer->cursor_x = 0.0f;
    writer->cursor_y = 0.0f;
    do {
        struct TextBounds line;
        line.left = 0.0f;
        line.top = 0.0f;
        line.right = 0.0f;
        line.bottom = 0.0f;
        func_00186afc(writer, &line, &cursor, remaining);
        remaining = (int)(end - cursor);
        bounds->left = min_f(bounds->left, line.left);
        bounds->top = min_f(bounds->top, line.top);
        bounds->right = max_f(bounds->right, line.right);
        bounds->bottom = max_f(bounds->bottom, line.bottom);
    } while (remaining > 0);
}
