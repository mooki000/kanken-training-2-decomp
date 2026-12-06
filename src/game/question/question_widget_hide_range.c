#include "game/character_panel.h"

void func_00179964(struct CharacterPanel *screen)
{
    int index;
    for (index = 5; index <= 6; ++index) {
        struct WidgetSlot *slot;
        func_0016e7e0(screen, index, 0);
        slot = screen->slots[index];
        if (slot != 0 && slot->object != 0)
            slot->state.flags &= ~2u;
    }
}
