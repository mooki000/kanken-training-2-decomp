#include "game/category_progress.h"
#include "game/functions.h"
#include "game/messages.h"
#include "game/resource_tables.h"
#include "game/runtime.h"

extern void func_0015d704(void *destination, const void *source, unsigned int count);

static __inline void set_animation_offset(struct MessageLayout *layout, int index, float x, float y)
{
    struct MessageEntry *entry = layout->entries[index];
    if (entry != 0 && entry->object != 0) {
        entry->animation_x = x;
        entry->animation_y = y;
    }
}

void func_001775e0(struct MessageLayout *layout)
{
    unsigned char *source;
    unsigned int count;
    struct MessageEntry *entry;

    layout->activity_state = 1;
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
    entry = layout->entries[2];
    if (entry != 0 && entry->object != 0) {
        func_001e5b30(entry->object, layout->texture_slot, 3, 1, 2, 0.0f, 0.0f, 2.0f);
    }
    func_00170dc0(layout, 2, 1);
    set_animation_offset(layout, 2, 0.0f, 0.0f);
}
