#include "game/scene_lifecycle.h"

void AbilityDetourScene::onUpdate()
{
    if (func_00171e30() == 0)
        return;
    onSubUpdate();
    func_001c20e8(objects);
    onFinish();
}
