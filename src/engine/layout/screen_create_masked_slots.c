#include "game/pane_descriptors.h"
#include "game/screen.h"

/* [INFERENCE] Creates the display object for one enabled widget slot from its
 * name table on the lower screen (4), active, with a per-slot depth. */
/* Declaring target_screen and active before the depth preserves scheduling
 * versus passing the two constant call arguments directly. */
static void create_slot(struct Screen *screen, int index)
{
    struct WidgetSlot *slot = screen->slots[index];
    if (slot != 0 && slot->object == 0) {
        int target_screen = 4;
        int active = 1;
        float z;
        const struct NameTable *table;
        struct ResourceEvent *object;
        switch (index) {
        case 1: case 3: case 5: case 10: case 12:
        case 14: case 16: case 18: case 20:
            z = 0.6f;
            break;
        case 9: case 21:
            z = 1.1f;
            break;
        default:
            z = 0.5f;
            break;
        }
        table = bss_00244378[index];
        object = func_0017a818(&table->base, target_screen, active, 0.0f, 0.0f, z);
        /* No null display reaches 0x0017a968: a failed creation faults inside the
         * factory's own name binding for a named entry, and without one the label
         * call returns before using the display. */
        if (table->count > 0)
            func_0017a968(&object->bound.base, table, 0, 0);
        slot->object = object;
    }
}

/* [INFERENCE] Creates the objects of every slot whose bit is set in the
 * controller masks (at most 29 slots). */
void func_0017697c(struct Screen *screen)
{
    int index = 0;
    int word;
    int bit;
    for (word = 0; word < screen->controller.word_count; ++word) {
        for (bit = 0; bit < screen->controller.bits_per_word; ++bit) {
            if (screen->controller.masks[word] & (1u << bit))
                create_slot(screen, index);
            ++index;
            if (index >= 29)
                break;
        }
    }
}
