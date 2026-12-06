#include "game/scene_classes.h"
#include "game/selection_components.h"

void AbilityIntroScene::onSubUpdate()
{
    switch (stack_index) {
    case 0:
        func_001ab680(this);
        break;
    case 1:
        func_001abf24(this);
        break;
    }
}
