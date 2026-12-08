#include <string.h>

#include "game/scene_enter_decls.h"
#include "game/w11_control.h"

static void forward_position(struct DisplayObject *object)
{
    switch (func_0017a9a0(object, 0)) {
    case 6:
        func_00181700((struct BoundDisplayObject *)object,
                      object->position[0], object->position[1], object->position[2]);
        break;
    case 5:
        func_0015e684((struct BoundDisplayObject *)object, 0,
                      object->position[0], object->position[1], object->position[2]);
        break;
    }
}

static void forward_scale(struct DisplayObject *object)
{
    switch (func_0017a9a0(object, 0)) {
    case 6:
        func_001816e0((struct BoundDisplayObject *)object, object->scale[0], object->scale[1]);
        break;
    case 5:
        func_0015e474(object, 0, object->scale[0], object->scale[1], object->scale[2]);
        break;
    }
}

/* The y coordinate and the scale pair are copied with memcpy, as in
 * animation_owner_set_bounds.c, which keeps the original word copies. */
static void update_number(int value, const struct NameTable *table,
                          struct W11jVisualNode *node, int offset)
{
    struct DisplayObject *object = node->objects[0];
    if (object) {
        float y;
        func_0017a968(object, table, value, 1);
        memcpy(&y, &node->position[1], sizeof(y));
        object->position[0] = node->position[0] + offset;
        memcpy(&object->position[1], &y, sizeof(y));
        forward_position(object);
        memcpy(object->scale, node->scale, sizeof(node->scale));
        object->scale[2] = 1.0f;
        forward_scale(object);
        func_00170088(object, node->color[0], node->color[1], node->color[2], node->color[3]);
    }
}

/* [INFERENCE] Shows value + 1 with the number format's name table; centred
 * formats (flag 0x10) shift the narrow values 1, 3 and 11 right. */
void func_001ea1cc(struct W11jVisualOwner *owner, int index,
                   const struct W11jNumberFormat *format, int value)
{
    struct W11jVisualNode *node = owner->nodes[index];
    int offset = 0;
    if (format->flags & 0x10) {
        if (value == 1 || value == 3)
            offset = 23;
        else if (value == 11)
            offset = 10;
    }
    /* ORIGINAL BUG: kind indexes bss_00245344 without a bounds check, and
     * nodes[index] is dereferenced without a null check. */
    update_number(value + 1, bss_00245344[format->kind], node, offset);
}
