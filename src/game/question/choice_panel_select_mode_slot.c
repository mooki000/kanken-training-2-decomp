/* [INFERENCE] CharacterPanel mode-slot selector (slots 8/9 and +0x78 primary flag). */
#include "game/character_panel.h"

void func_00179e5c(struct CharacterPanel *self, int mode, int value)
{
    int slot;

    /* ORIGINAL BUG: self is not null-checked before accessing self->primary
     * and self->slots[slot]. Preserved verbatim for byte match. */
    if (mode == 0) {
        slot = 8;
        self->primary = 1;
    } else if (mode == 1) {
        slot = 9;
        self->primary = 0;
    } else {
        return;
    }
    func_001b5b60(self, slot, value ^ 1);
    if (self->slots[slot] != 0 && self->slots[slot]->object != 0)
        self->slots[slot]->state.flags |= 2;
    func_0016e7e0(self, slot, 1);
}
