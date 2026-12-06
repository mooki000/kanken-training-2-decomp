/* [INFERENCE] ChoicePanel_SelectModeSlot and ModePanelController layout
 * inferred from WidgetController prefix, slot indices 8/9, and +0x78 flag. */
#include "game/screen.h"

struct ModePanelController {
    struct WidgetController controller;
    struct WidgetSlot *slots[10];
    unsigned char reserved34[0x44];
    unsigned char flag78;
};

void func_00179e5c(struct ModePanelController *self, int mode, int value)
{
    int slot;

    /* ORIGINAL BUG: self is not null-checked before accessing self->flag78
     * and self->slots[slot]. Preserved verbatim for byte match. */
    if (mode == 0) {
        slot = 8;
        self->flag78 = 1;
    } else if (mode == 1) {
        slot = 9;
        self->flag78 = 0;
    } else {
        return;
    }
    func_001b5b60(&self->controller, slot, value ^ 1);
    if (self->slots[slot] != 0 && self->slots[slot]->object != 0)
        self->slots[slot]->state.flags |= 2;
    func_0016e7e0(&self->controller, slot, 1);
}
