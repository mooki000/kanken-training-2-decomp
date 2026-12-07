#include "game/display_animation.h"
#include "game/screen.h"
#include "game/wave2_pure_c_decls.h"

extern struct ResourceEvent *func_00181748(int kind, int flags);

static void set_origin_2d(struct BoundDisplayObject *object,
                          float width, float height)
{
    if (object != 0) {
        float h = height;
        func_00181734(object, (float)(int)width, h);
    }
}

static void set_alignment(struct DisplayObject *widget,
                          int horizontal, int vertical)
{
    unsigned char x = horizontal + 1;
    unsigned char y = vertical + 1;
    func_001803d0(widget, x);
    func_00180388(widget, y);
}

static __inline void set_quad_color(struct ResourceEvent *object,
                                    unsigned char red, unsigned char green,
                                    unsigned char blue, unsigned char alpha)
{
    int i;
    for (i = 0; i < 4; ++i)
        func_00167e08(&object->bound, i, red, green, blue, alpha);
}

static __inline void set_display_active(struct ResourceEvent *object, int active)
{
    if (object == 0)
        return;
    switch (func_0017a9a0(&object->bound.base, 0)) {
    case 3: func_00195a08(&object->bound.base, 0, active); break;
    case 6: func_001826fc(&object->bound.base, active); break;
    case 5: func_0015e948(&object->bound.base, active); break;
    }
}

/* [INFERENCE] Display_CreateColoredQuad: creates and configures a colored quad
 * display object with size, centered alignment, vertex colors, layer, transform,
 * and initial visibility. */
struct ResourceEvent *func_0016eea4(
    unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha,
    int layer, int active, int kind,
    float width, float height, float x, float y, float z)
{
    struct ResourceEvent *object = func_00181748(0, 0);
    if (object != 0) {
        func_001810e4(&object->bound, 0);
        set_origin_2d(&object->bound, width, height);
        set_alignment(&object->bound.base, 0, 0);
        set_quad_color(object, red, green, blue, alpha);
        func_0018271c(&object->bound, 255);
        func_001815a8(&object->bound, layer, kind);
        func_00167cfc(object, x, y, z, 1.0f, 1.0f, 0.0f, 0.0f);
        set_display_active(object, active);
    }
    return object;
}
