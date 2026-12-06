#include "game/material.h"
#include "game/screen.h"

extern void func_00167e08(struct BoundDisplayObject *object, int corner,
                          unsigned char red, unsigned char green,
                          unsigned char blue, unsigned char alpha);
extern void func_00167cfc(struct ResourceEvent *object,
                          float x, float y, float z,
                          float scale_x, float scale_y,
                          float rot_x, float rot_y);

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

/* [INFERENCE] Display_ConfigureTexturedQuad: binds a texture resource to an
 * existing quad display object, sets unit UVs, texture dimensions, centered
 * alignment, white vertex colors, transform, and visibility. */
void func_001e5b30(struct ResourceEvent *object, int texture_id,
                   int screen, int active, int priority,
                   float x, float y, float z)
{
    struct DisplayTexCoords coords;
    (void)screen;
    (void)priority;
    if (object == 0)
        return;

    coords.uv[0][0] = 0.0f;
    coords.uv[0][1] = 0.0f;
    coords.uv[1][0] = 1.0f;
    coords.uv[1][1] = 0.0f;
    coords.uv[2][0] = 0.0f;
    coords.uv[2][1] = 1.0f;
    coords.uv[3][0] = 1.0f;
    coords.uv[3][1] = 1.0f;

    func_00180404(&object->bound, 0);
    func_00181100(&object->bound, texture_id, 0);
    {
        float width = (float)func_0017e970(texture_id);
        float height = (float)func_0017e948(texture_id);
        func_00181734(&object->bound, width, height);
    }
    func_0014d000(&object->bound, &coords);
    set_alignment(&object->bound.base, 0, 0);
    set_quad_color(object, 255, 255, 255, 255);
    func_0018271c(object, 255);
    func_00167cfc(object, x, y, z, 1.0f, 1.0f, 0.0f, 0.0f);
    set_display_active(object, active);
}
