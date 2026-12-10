#include "game/character_panel.h"
#include "game/runtime.h"
#include "game/screen.h"
#include "game/text.h"
#include "game/wave2_pure_c_decls.h"

/* ARMCC lays out these if branches differently from the equivalent switch. */
static void set_display_active(struct ResourceEvent *event, int enabled)
{
    if (event != 0) {
        struct DisplayObject *object = &event->bound.base;
        int kind = func_0017a9a0(object, 0);
        if (kind == 3) func_00195a08(object, 0, enabled);
        else if (kind == 5) func_0015e948(object, enabled);
        else if (kind == 6) func_001826fc(object, enabled);
    }
}

/* [INFERENCE] Replaces a character panel slot's label text (NULL hides the
 * slot) and, when asked, reformats it into the slot's text box. */
void func_0016e47c(struct CharacterPanel *panel, int index,
                   const unsigned short *text, int enabled)
{
    struct WidgetSlot *slot = panel->slots[index];
    if (slot == 0) {
        return;
    }
    if (slot->label != 0) {
        func_0019e08c(slot->label);
        slot->label = 0;
    }
    if (text != 0) {
        int len, fmt_len;
        slot->state.flags |= 0x10;
        len = func_0017adc4(text) + 7;
        /* ORIGINAL BUG: unchecked allocation return from func_00193110 */
        slot->label = (unsigned short *)func_00193110((unsigned int)len * 2, data_002232d5);
        func_0019df08(slot->label, (unsigned int)len * 2);
        func_00178f28(slot->label, (unsigned int)len * 2, text);
        if (slot->formatted != 0) {
            func_0019e08c(slot->formatted);
            slot->formatted = 0;
        }
        /* ORIGINAL BUG: unchecked allocation return from func_00193110 */
        fmt_len = len * 3 + 10;
        slot->formatted = (unsigned short *)func_00193110((unsigned int)fmt_len * 2, data_002232d5);
        if (enabled != 0 && slot->object != 0) {
            func_00170c20(slot->object, 1, slot->label, slot->formatted, 1);
        }
    } else {
        slot->state.flags &= ~0x10u;
        set_display_active(slot->object, 0);
    }
}
