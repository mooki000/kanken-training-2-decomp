#include "game/category_progress.h"
#include "game/functions.h"
#include "game/messages.h"
#include "game/resource_tables.h"
#include "game/runtime.h"
#include "game/training_screen.h"

extern void func_0015d704(void *destination, const void *source, unsigned int count);
extern void func_001ad848(struct MessageLayout *layout, int index);
extern struct ResourceEvent *func_00170a20(int texture_slot, int screen, int arg2, int arg3,
                                           float x, float y, float z);

void func_00176c6c(struct MessageLayout *layout)
{
    unsigned char *source;
    unsigned int count;
    struct MessageEntry *entry;
    struct ResourceEvent *object;

    layout->ready = 0;
    layout->texture_slot = -1;
    /* ORIGINAL BUG: func_001971a0 (Archive_GetEntryData) can return NULL if entry lookup fails; dereferenced unchecked. */
    source = func_001971a0(14, (int)layout->position);
    if (source[0] == 'E' && source[1] == 'C' && source[2] == 'D') {
        count = ((unsigned int)source[13] << 16) + ((unsigned int)source[14] << 8) + source[15];
        if (source[3] != 0) {
            func_00192c20(source, layout->buffer);
        } else {
            func_0015d704(layout->buffer, source + 16, count);
        }
    }
    if (layout->texture_slot != -1) {
        func_00180314(layout->texture_slot);
        layout->texture_slot = -1;
    }
    layout->texture_slot = func_0017fe98(layout->texture_slot, layout->buffer, 0, 1);
    func_0019d95c(14, (int)layout->position, 0);
    func_001ad848(layout, 0);
    func_001ad848(layout, 1);
    entry = layout->entries[2];
    if (entry != 0 && entry->object == 0) {
        entry->x = 100.0f;
        entry->y = 86.0f;
        object = func_00170a20(layout->texture_slot, 3, 0, 0, 100.0f, 86.0f, 0.0f);
        if (object != 0)
            entry->object = object;
    }
}
