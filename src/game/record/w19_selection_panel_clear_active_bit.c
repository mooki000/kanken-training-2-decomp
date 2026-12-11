#include "game/selection_components.h"
/* The caller identifies the selection bit to clear. */
void func_001adac8(struct W19SelectionPanel *panel, int selected_index)
{
    panel->active &= ~(1u << selected_index);
}
