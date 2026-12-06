#include "game/character_panel.h"

void func_0017939c(struct CharacterPanel *owner, int enabled)
{
    struct WidgetSlot *binding = owner->slots[9];
    if (enabled) {
        if (binding != 0 && binding->object != 0)
            binding->state.flags &= ~1u;
    } else {
        if (binding != 0 && binding->object != 0)
            binding->state.flags |= 1;
    }
}
