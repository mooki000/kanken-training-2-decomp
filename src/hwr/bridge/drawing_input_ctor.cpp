#include <string.h>

#include "game/framebuffer.h"
#include "game/image_activation.h"

/* [INFERENCE] A guarded two-float origin, modeled like matrix34Identity.
 * Neither the original type name nor the inline accessor name survives. */
struct DrawingOrigin : UpdateVec2 {
    DrawingOrigin() { x = 0.0f; y = 0.0f; }
};

inline const UpdateVec2 &drawing_zero_vec2()
{
    /* [INFERENCE] armlink inlined the local static's guard release. */
    static const DrawingOrigin zero;
    return zero;
}

/* [INFERENCE] Inlined pad and color initialization. The encoder uses the
 * dimensions; the capture loop instead reads the precomputed far edges. */
static inline void set_pad(W10DrawingInput *controller, float x, float y,
                           float width, float height)
{
    controller->pad.x = x;
    controller->pad.width = width;
    controller->pad.right = x + width;
    controller->pad.y = y;
    controller->pad.height = height;
    controller->pad.bottom = y + height;
}

static inline OffscreenColor *clear_border(OffscreenColor *color)
{
    color->red = 0.0f;
    color->green = 0.0f;
    color->blue = 0.0f;
    color->alpha = 0.0f;
    return color;
}

W10DrawingInput *func_0014992c(W10DrawingInput *controller)
{
    for (int i = 0; i < 2; ++i)
        controller->identifiers[i] = -1;
    for (int i = 0; i < 3; ++i)
        controller->displays[i] = 0;
    controller->notification_active = 0;

    memset(controller->characters, 0, sizeof(controller->characters));
    controller->field89a = 0;
    controller->count = 0;
    controller->progress = 0.0f;
    func_0019cecc(controller->buffer, sizeof(controller->buffer));
    controller->status = 0;

    set_pad(controller, 68.0f, 27.0f, 184.0f, 184.0f);
    controller->state = 0;
    /* [INFERENCE] Bitwise transfer of the third speed preset. */
    memcpy(&controller->scale, &data_002181c0.speed_scales[2], sizeof(controller->scale));
    controller->last_point.x = 0.0f;
    controller->last_point.y = 0.0f;
    controller->initial_point = drawing_zero_vec2();

    OffscreenColor border_color;
    func_0014ab50(256, 256, clear_border(&border_color), 4, 6);
    func_0014acd0(1);
    func_00180344();
    return controller;
}
