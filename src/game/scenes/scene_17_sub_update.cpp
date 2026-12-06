#include "game/scene_classes.h"
#include "game/selection.h"

void AbilityDetourScene::onSubUpdate()
{
    switch (stack_index) {
    case 0:
        func_001bda14(this);
        break;
    case 1:
        func_001bdb70(this);
        break;
    }
}
