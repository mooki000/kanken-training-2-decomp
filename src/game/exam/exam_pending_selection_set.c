#include "game/selection_components.h"

int func_001ada88(struct W19SelectionPanel *panel)
{
    int pending = -1;
    if (panel->selected == -1)
        return -1;
    if (panel->previous_hovered != -1) {
        pending = panel->previous_hovered;
        panel->previous_hovered = -1;
    }
    return pending;
}
