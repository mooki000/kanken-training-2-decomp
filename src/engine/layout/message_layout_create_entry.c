/* Project-written. Creates the text object of one message-layout entry
 * (0x001ad848); the sibling src/engine/layout/message_layout_select_index.c
 * repositions it. [INFERENCE] role names. */
#include "game/messages.h"
#include "game/scene_enter_decls.h"

static void set_alignment(struct BoundDisplayObject *object, signed char horizontal,
                          signed char vertical)
{
    if (object == 0)
        return;
    {
        unsigned char type = func_0017a9a0(&object->base, 0);
        switch (type) {
        case 6:
            func_00180358(&object->base, horizontal, vertical);
            break;
        case 5:
            func_0015e780(object, (unsigned char)(horizontal + 1));
            func_0015e824(object, (unsigned char)(vertical + 1));
            break;
        }
    }
}

static void create_entry(struct MessageLayout *layout, int index)
{
    /* ORIGINAL BUG: index is not checked against the three entries; an index
     * outside 0..2 reads a word outside the array as an entry pointer.
     * [INFERENCE] The only caller, func_00176c6c, passes 0 and 1. */
    struct MessageEntry *entry = layout->entries[index];
    struct ResourceEvent *object;
    float x, y, box_height;

    if (entry == 0 || entry->object != 0)
        return;
    entry->x = 100.0f;
    entry->y = 86.0f;
    entry->spacing = 24.0f;
    x = entry->x + layout->x;
    y = entry->y + layout->y;
    /* Output-shaping: the box height is a local set before the text is
     * assigned (the original holds it across that call); written as a literal
     * argument the function is four bytes short. */
    box_height = 215.0f;
    func_001ad3c8(layout, index, L"\x3000", 0);
    object = func_0017060c(layout->text, entry->output, 0, 0, 0, 0xff, 1, 0, 3, 0, 0,
                           entry->spacing, entry->spacing, 0.0f, box_height, x, y, 0.0f);
    if (object != 0)
        set_alignment(&object->bound, 1, -1);
    entry->object = object;
    entry->width = 0.0f;
}

/* Output-shaping: the body is the helper above; written directly in the
 * exported function the entry pointer and the index take each other's
 * registers (4 rows). An exported function that forwards to a file-local
 * implementation is also the form of the accepted
 * src/sdk/snd/ndsp_aux_set_enable.cpp (func_0017e858). */
void func_001ad848(struct MessageLayout *layout, int index)
{
    create_entry(layout, index);
}
