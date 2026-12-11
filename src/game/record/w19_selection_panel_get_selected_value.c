#include "game/selection_components.h"
int func_001ada74(const struct W19SelectionPanel *panel)
{
    return panel->selected == -1 ? -1 : panel->value;
}
