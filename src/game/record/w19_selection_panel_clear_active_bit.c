#include "game/selection_components.h"
/* The caller identifies the selection bit to clear. */
void func_001adac8(struct W19SelectionPanel *panel, int selected_index)
{
    /* ORIGINAL BUG: selected_index is not range-checked against [0, 31]
     * before 1u << selected_index; a value outside that range is an undefined
     * shift in C (the original's register shift uses the low byte, so -1
     * clears nothing). The one caller, func_00163770 at 0x00163de8, passes
     * func_001795bc(), a signed global the program also sets to -1
     * ([INFERENCE] not expected to be out of range there; unproved). */
    panel->active &= ~(1u << selected_index);
}
