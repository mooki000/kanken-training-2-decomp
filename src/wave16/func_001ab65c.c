#include "game/scene_classes.h"
#include "game/selection_components.h"

void func_001ab65c(struct AbilityIntroScene *state)
{
    switch (state->stack_index) {
    case 0:
        func_001ab680(state);
        break;
    case 1:
        func_001abf24(state);
        break;
    }
}
