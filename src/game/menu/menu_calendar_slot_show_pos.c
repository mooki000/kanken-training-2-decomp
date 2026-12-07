#include "game/screen.h"
#include "game/display_animation.h"
#include "game/property_descriptor.h"

/* [INFERENCE] MainMenuScene calendar-slot show/position helper. Every caller
 * (MainMenuScene_Update and func_0016f72c) passes MainMenuScene::small
 * (+0x220, struct W17SmallCollection: DisplayHandle *handles[9]), so the slot
 * element is the canonical DisplayHandle used by func_001c3988 and
 * DisplayHandle::set_active. Index -1 hides all nine slots. */

static void set_handle_active(struct DisplayHandle *handle, int active)
{
    struct ResourceEvent *object = handle->object;
    if (object) {
        switch (func_0017a9a0(&object->bound.base, 0)) {
        case 3:
            func_00195a08(&object->bound.base, 0, active);
            break;
        case 6:
            func_001826fc(&object->bound.base, active);
            break;
        case 5:
            func_0015e948(&object->bound.base, active);
            break;
        }
    }
}

static void apply_entry(struct DisplayHandle *const *handles, int index, int active)
{
    /* ORIGINAL BUG: handles is not null-checked, and bss_00290e2c[index] is not
     * null-checked before reading table->count. */
    struct DisplayHandle *handle = handles[index];
    if (handle) {
        set_handle_active(handle, active);
        if (handle->object) {
            const struct NameTable *table = bss_00290e2c[index];
            if (table->count > 0) {
                func_0017a968(&handle->object->bound.base, table, 0, 0);
                func_0016bf80(&handle->object->bound, 0, 100.0f);
            }
        }
    }
}

static __forceinline void set_handle_position(struct DisplayHandle *const *handles, int index,
                                              float x, float y)
{
    struct DisplayHandle *handle = handles[index];
    struct ResourceEvent *object;
    if (!handle)
        return;
    /* ORIGINAL BUG: an existing handle's null object is not checked before the stores. */
    object = handle->object;
    object->bound.base.position[0] = x;
    object->bound.base.position[1] = y;
    switch (func_0017a9a0(&object->bound.base, 0)) {
    case 5:
        func_0015e684(&object->bound, 0, object->bound.base.position[0],
                      object->bound.base.position[1], object->bound.base.position[2]);
        break;
    case 6:
        func_00181700(&object->bound, object->bound.base.position[0],
                      object->bound.base.position[1], object->bound.base.position[2]);
        break;
    }
}

static __forceinline void show_all(struct DisplayHandle *const *handles, int active)
{
    int i;
    for (i = 0; i < 9; ++i)
        apply_entry(handles, i, active);
}

void func_0016fcdc(struct DisplayHandle *const *handles, int index, float x, float y)
{
    if (index < 0) {
        show_all(handles, 0);
        return;
    }
    if (index < 9) {
        apply_entry(handles, index, 1);
        set_handle_position(handles, index, x, y);
    }
}
