#include "game/animation.h"
#include "game/choice_screen.h"
#include "game/drawing_screen.h"
#include "game/notification.h"
#include "game/scene_classes.h"
#include "game/screen.h"
#include "game/screen_operations.h"
#include "game/training_screen.h"
#include "game/wave2_pure_c_decls.h"

/* ARMCC extension (docs/rulings/2026-10-17-armcc-extensions.md): __forceinline. */
static __forceinline void set_position(struct BoundDisplayObject *object, float x, float y)
{
    /* ORIGINAL BUG: updating the cursor position assumes display_object is non-null. */
    object->base.position[0] = x;
    object->base.position[1] = y;
    switch (func_0017a9a0(&object->base, 0)) {
    case 6:
        func_00181700(object, object->base.position[0], object->base.position[1], object->base.position[2]);
        break;
    case 5:
        func_0015e684(object, 0, object->base.position[0], object->base.position[1], object->base.position[2]);
        break;
    }
}

void func_001e52a8(struct NameEditScene *scene)
{
    struct BoundDisplayObject *cursor;
    int length;
    float x, y;

    switch (func_0017710c(scene->base.controls, 5)) {
    case 0:
        func_001dc258(-1, scene->text);
        func_001dbea8(scene->flag_b8);
        func_0016dbc4(scene->base.controller);
        func_0016d4f8(scene->base.controller);
        func_001770cc(scene->base.controls, 4, 0);
        func_001770cc(scene->base.controls, 5, 0);
        func_001780c4(scene->base.controls, 5, 0, 0);
        func_001780c4(scene->base.controls, 5, 1, 0);
        scene->base.index = 4;
        {
            int next_phase = 0;
            scene->phases[scene->mode] = next_phase;
        }
        scene->initialized = 0;
        return;
    case 1:
        if (scene->phase != 2 && scene->text_length > 0) {
            scene->text_length -= 1;
            scene->text[scene->text_length] = 0;
            func_001eafa0(scene->base.display, 2, scene->text);
        }
        scene->phase = 0;
        break;
    case 2:
        func_00178e98(scene->base.controls, 5);
        scene->text_length = (scene->text_length == 10) ? 9 : scene->text_length;
        scene->text[scene->text_length] = 0x3000;
        scene->text_length = (scene->text_length < 10) ? (scene->text_length + 1) : scene->text_length;
        scene->text[scene->text_length] = 0;
        func_001eafa0(scene->base.display, 2, scene->text);
        scene->phase = 0;
        break;
    default:
        switch (func_001770b4(scene->base.controls, 0)) {
        case 0:
            func_0016d4f8(scene->base.controller);
            return;
        case 1:
        case 2:
            func_0016dbc4(scene->base.controller);
            return;
        }
        break;
    }

    switch (scene->phase) {
    case 0:
        func_00178e98(scene->base.controls, 5);
        if (scene->text_length == 0) {
            func_001780c4(scene->base.controls, 5, 0, 0);
            func_001780c4(scene->base.controls, 5, 1, 0);
        } else {
            func_001780c4(scene->base.controls, 5, 0, 1);
            func_001780c4(scene->base.controls, 5, 1, 1);
        }
        if (scene->text_length == 0 || scene->text[scene->text_length - 1] == 0x3000) {
            func_001780c4(scene->base.controls, 5, 2, 0);
        } else {
            func_001780c4(scene->base.controls, 5, 2, 1);
        }
        func_0016dbc4(scene->base.controller);
        scene->phase = 1;
        break;
    case 1:
        /* [INFERENCE] State accessor r41262_drawing_state may have been armlink-inlined
         * and removed; the historical helper identity is not established. */
        if (r41262_drawing_state(scene->base.controller) == 2) {
            scene->phase = 2;
            func_001780c4(scene->base.controls, 5, 1, 1);
        }
        break;
    case 2:
        if (func_0016d2fc(scene->base.controller)) {
            scene->text_length = (scene->text_length == 10) ? 9 : scene->text_length;
            scene->text[scene->text_length] = func_0016d2dc(scene->base.controller);
            if (scene->text[scene->text_length] != 0) {
                scene->text_length = (scene->text_length < 10) ? (scene->text_length + 1) : scene->text_length;
                scene->text[scene->text_length] = 0;
                func_001eafa0(scene->base.display, 2, scene->text);
            }
            scene->phase = 0;
        }
        break;
    }

    func_0016d038(scene->base.controller);
    length = scene->text_length;
    if (length == 10)
        length = 9;
    cursor = &scene->display_object->bound;
    y = -20.0f;
    x = (float)length * 26.5f - 124.0f;
    set_position(cursor, x, y);
}
