#include "game/selection_collections.h"
#include "game/w11_control.h"
void func_001729e4(struct PairCollection *group)
{
    group->paused = 1;
    group->active = 0;
    group->complete = 0;
    group->elapsed = 0.0f;
    group->duration = 5.0f;
}
