#include "game/animation.h"
#include "game/notification.h"
#include "game/scene_classes.h"
#include "game/screen.h"
#include "game/screen_operations.h"
#include "game/selection.h"
#include "game/training_screen.h"

/* ARMCC extension (docs/rulings/2026-10-17-armcc-extensions.md): __forceinline. */
static __forceinline void refresh_name_text(struct ResourceEvent *widget,
                                            const unsigned short *text,
                                            unsigned short *output)
{
    func_00170c20(widget, 0, text, output, 1);
}

static __forceinline void set_cursor_position(struct BoundDisplayObject *object,
                                              float x, float y)
{
    /* ORIGINAL BUG: updating the cursor position assumes second_asset is non-null. */
    object->base.position[0] = x;
    object->base.position[1] = y;
    switch (func_0017a9a0(&object->base, 0)) {
    case 5:
        func_0015e684(object, 0,
                      object->base.position[0], object->base.position[1], object->base.position[2]);
        break;
    case 6:
        func_00181700(object,
                      object->base.position[0], object->base.position[1], object->base.position[2]);
        break;
    }
}

/* [INFERENCE] UserSetupScene_UpdateNameInput: handles confirmation, backspace,
 * full-width space insertion, handwriting capture, and cursor placement. */
void func_001c09e8(struct UserSetupScene *screen)
{
    int len;
    unsigned short *text = screen->profile.name;

    switch (func_0017710c(screen->base.controls, 3)) {
    case 2:
        func_001dc258(-1, text);
        func_0016dbc4(screen->base.controller);
        func_0016d4f8(screen->base.controller);
        func_001770cc(screen->base.controls, 3, 0);
        func_001770cc(screen->base.controls, 2, 0);
        screen->name_state = 6;
        return;
    case 1:
        if (screen->drawing_state != 2 && screen->text_length > 0) {
            --screen->text_length;
            text[screen->text_length] = 0;
            refresh_name_text(screen->first_asset, text, screen->name_text_buf);
        }
        screen->drawing_state = 0;
        break;
    case 0:
        func_00178e98(screen->base.controls, 3);
        screen->text_length = (screen->text_length == 10) ? 9 : screen->text_length;
        text[screen->text_length] = 0x3000;
        screen->text_length = (screen->text_length < 10) ? screen->text_length + 1 : screen->text_length;
        text[screen->text_length] = 0;
        refresh_name_text(screen->first_asset, text, screen->name_text_buf);
        screen->drawing_state = 0;
        break;
    }

    switch (screen->drawing_state) {
    case 0:
        func_00178e98(screen->base.controls, 3);
        if (screen->text_length == 0)
            goto disable_actions;
        func_001780c4(screen->base.controls, 3, 2, 1);
        func_001780c4(screen->base.controls, 3, 1, 1);
check_space:
        if (screen->text_length == 0 || text[screen->text_length - 1] == 0x3000)
            goto disable_space;
        func_001780c4(screen->base.controls, 3, 0, 1);
start_drawing:
        func_0016dbc4(screen->base.controller);
        screen->drawing_state = 1;
        break;
disable_actions:
        func_001780c4(screen->base.controls, 3, 2, 0);
        func_001780c4(screen->base.controls, 3, 1, 0);
        goto check_space;
disable_space:
        func_001780c4(screen->base.controls, 3, 0, 0);
        goto start_drawing;
    case 1:
        /* [INFERENCE] State accessor scene_drawing_state may have been armlink-inlined
         * and removed; the historical helper identity is not established. */
        if (scene_drawing_state(screen->base.controller) == 2) {
            screen->drawing_state = 2;
            func_001780c4(screen->base.controls, 3, 1, 1);
        }
        break;
    case 2:
        if (func_0016d2fc(screen->base.controller)) {
            screen->text_length = (screen->text_length == 10) ? 9 : screen->text_length;
            text[screen->text_length] = func_0016d2dc(screen->base.controller);
            if (text[screen->text_length] != 0) {
                screen->text_length = (screen->text_length < 10) ? screen->text_length + 1 : screen->text_length;
                text[screen->text_length] = 0;
                refresh_name_text(screen->first_asset, text, screen->name_text_buf);
            }
            screen->drawing_state = 0;
        }
        break;
    }

    func_0016d038(screen->base.controller);
    {
        struct BoundDisplayObject *cursor;
        float x, y;
        len = screen->text_length;
        if (len == 10)
            len = 9;
        cursor = &screen->second_asset->bound;
        y = -44.0f;
        x = (float)len * 24.0f - 96.0f;
        set_cursor_position(cursor, x, y);
    }
}
