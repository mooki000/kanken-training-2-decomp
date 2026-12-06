#include "game/input.h"
#include "game/list_controller.h"
#include "game/screen.h"
#include "game/playback_screen.h"

int func_001e9af8(struct W6ListItem *item, const struct PointerState *pointer)
{
    int result = 0;
    if (!(item->flags & 0x19)) {
        if (item->flags & 4) {
            result = 2;
            item->value = result;
        } else if (item->flags & 2) {
            result = 1;
            if (pointer->released) {
                if (item->countdown > 0) {
                    int mode = 1;
                    --item->countdown;
                    if (item->countdown <= 0) {
                        unsigned parameter = item->parameter;
                        item->flags |= 4;
                        if (!parameter)
                            parameter = 0x01000016;
                        mode = 0;
                        func_0015e31c(~0u, parameter);
                    }
                    if (item->saved_frame < item->table->count - 1) {
                        ++item->saved_frame;
                        /* ORIGINAL BUG: saved_frame is not lower-bound checked;
                         * a negative value (e.g. -2 incremented to -1) reads
                         * item->table->names[item->saved_frame] out of bounds. */
                        if (!item->table->names[item->saved_frame]) {
                            do {
                                ++item->saved_frame;
                                if (item->saved_frame >= item->table->count) {
                                    item->saved_frame = 0;
                                    break;
                                }
                            } while (!item->table->names[item->saved_frame]);
                        }
                        /* ORIGINAL BUG: a null item->object is forwarded as a null display
                         * object through func_0017a968 to func_00195900 without a guard. */
                        func_0017a968((struct DisplayObject *)item->object, item->table, item->saved_frame, mode);
                    }
                    item->value = result;
                    item->flags &= ~2u;
                }
            } else if (!func_001703c4(item->hit_bounds, pointer->position.x, pointer->position.y)) {
                item->countdown = 0;
                item->flags &= ~6u;
                item->saved_frame = item->frame;
                result = -1;
                /* ORIGINAL BUG: a null item->object is forwarded as a null display
                 * object through func_0017a968 to func_00195900 without a guard. */
                func_0017a968((struct DisplayObject *)item->object, item->table, item->saved_frame, 1);
                item->value = 0;
            }
        } else if (pointer->active == 1 && !pointer->previous_active) {
            if (func_001703c4(item->hit_bounds, pointer->position.x, pointer->position.y)) {
                item->flags |= 2;
                if (item->countdown <= 0) {
                    if (item->behavior == 0)
                        item->countdown = 1;
                    else if (item->behavior == 1) {
                        item->countdown = 2;
                        func_0015e31c(~0u, 0x01000015);
                    }
                }
            }
        }
    }
    return result;
}
