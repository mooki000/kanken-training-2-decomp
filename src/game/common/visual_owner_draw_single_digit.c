#include <string.h>
#include "game/runtime.h"
#include "game/scene_enter_decls.h"
#include "game/screen.h"
#include "game/w11_control.h"

static void apply_position(struct DisplayObject *object, const float *position)
{
    memcpy(object->position, position, 2 * sizeof(float));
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

static void apply_scale(struct DisplayObject *object, const float *scale)
{
    memcpy(object->scale, scale, 2 * sizeof(float));
    object->scale[2] = 1.0f;
    switch (func_0017a9a0(object, 0)) {
    case 6:
        func_001816e0((struct BoundDisplayObject *)object,
                      object->scale[0], object->scale[1]);
        break;
    case 5:
        func_0015e474(object, 0, object->scale[0], object->scale[1], object->scale[2]);
        break;
    }
}

/* ORIGINAL BUG: kind indexes bss_00245344 without a bounds check, and the
 * caller's nodes[index] is dereferenced without a null check. */
static void draw_single_digit(unsigned kind, struct W11jVisualNode *node, int value)
{
    struct DisplayObject *object = node->objects[0];
    struct NameTable *table = bss_00245344[kind];
    if (object == 0)
        return;

    func_0017a968(object, table, value, 1);
    apply_position(object, node->position);
    apply_scale(object, &node->scale_x);
    func_00170088(object, node->color[0], node->color[1],
                  node->color[2], node->color[3]);
}

void func_001ea0cc(struct W11jVisualOwner *owner, int index,
                   const struct W11jNumberFormat *format, int value)
{
    struct W11jVisualNode *node = owner->nodes[index];
    unsigned kind = format->kind;
    draw_single_digit(kind, node, value);
}
