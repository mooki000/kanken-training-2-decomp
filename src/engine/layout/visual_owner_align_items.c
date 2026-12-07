#include "game/menu_controller.h"
#include "game/screen.h"
#include "game/w11_control.h"

static __inline void place_item(struct DisplayObject *item, const float *base, float ox, float oy)
{
    float ny = base[1] + oy;
    float nx = base[0] + ox;
    item->position[0] = nx;
    item->position[1] = ny;
}

/* [INFERENCE] Lays out a number node's items in a row at (x, y): the summed
 * scaled widths are right-anchored (flag 0x10), left-anchored (flag 0x20) or
 * centered, and each item is moved to its cell centre by its display kind.
 * Items whose kind is 10 or more are layout displays (DisplayData) sized by
 * func_0016f4ec; smaller kinds use a fixed 16-unit glyph cell. */
void func_001ea6d8(struct W11jVisualOwner *layout, int index, float x, float y)
{
    const struct W11jNumberFormat *format = &layout->formats[index];
    struct W11jVisualNode *node;
    float total;
    int i;

    if (format->kind != 0)
        return;

    /* ORIGINAL BUG: index is not bounds-checked against the 72 formats and
     * nodes[index] is dereferenced without a null check. */
    node = layout->nodes[index];
    total = 0.0f;
    node->position[0] = x;
    node->position[1] = y;

    for (i = 0; i < node->count; ++i) {
        struct DisplayObject *item = node->objects[i];
        if (item != 0) {
            float width, height;
            if (node->kinds[i] < 10)
                width = 16.0f;
            else
                func_0016f4ec((const struct DisplayData *)item, &width, &height);
            total += width * node->scale[0];
        }
    }

    if ((format->flags & 0x10u) == 0) {
        if ((format->flags & 0x20u) != 0)
            total = 0.0f;
        else
            total *= 0.5f;
    }

    for (i = 0; i < node->count; ++i) {
        struct DisplayObject *item = node->objects[i];
        if (item != 0) {
            float width, height;
            if (node->kinds[i] < 10)
                width = 16.0f;
            else
                func_0016f4ec((const struct DisplayData *)item, &width, &height);
            total -= width * node->scale[0];
            node->offset[0] = total + node->scale[0] * (width * 0.5f);
            node->offset[1] = 0.0f;
            place_item(item, node->position, node->offset[0], node->offset[1]);
            switch (func_0017a9a0(item, 0)) {
            case 6:
                func_00181700((struct BoundDisplayObject *)item,
                              item->position[0], item->position[1], item->position[2]);
                break;
            case 5:
                func_0015e684((struct BoundDisplayObject *)item, 0,
                              item->position[0], item->position[1], item->position[2]);
                break;
            }
        }
    }
}
