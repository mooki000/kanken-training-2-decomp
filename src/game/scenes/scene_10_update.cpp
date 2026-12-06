#include "game/scene_lifecycle.h"

void AbilityIntroScene::onUpdate()
{
    onSubUpdate();
    func_001c20e8(objects);
    onFinish();
}
