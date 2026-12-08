#include "game/character_panel.h"
#include "game/runtime.h"
#include "game/screen.h"
#include "game/text.h"

static void set_active_ex(struct DisplayObject *object, int enabled)
{
    if (object == 0)
        return;
    switch (func_0017a9a0(object, 0)) {
    case 3:
        func_00195a08(object, 0, enabled);
        break;
    case 5:
        func_0015e948(object, enabled);
        break;
    case 6:
        func_001826fc(object, enabled);
        break;
    }
}

/* [INFERENCE] Shows one character in a panel slot (0 hides the slot). */
void func_0016e648(struct CharacterPanel *controller, int index, int character)
{
    struct WidgetSlot *slot = controller->slots[index];
    unsigned short text[2];
    if (slot == 0 || slot->object == 0)
        return;
    if (character == 0) {
        slot->state.flags &= ~0x10u;
        set_active_ex(&slot->object->bound.base, 0);
    } else {
        text[0] = (unsigned short)character;
        text[1] = 0;
        slot->state.flags |= 0x10u;
        func_00178f28(slot->text, 0x10u, text);
        func_0019df08(slot->output, 0x20u);
        func_00170c20(slot->object, 1, text, slot->output, 1);
        set_active_ex(&slot->object->bound.base, 1);
    }
}
