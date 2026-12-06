#include "game/scene_classes.h"
#include "game/selection.h"

void TrainingScene::onUpdate()
{
    onSubUpdate();
    func_00171a98(this, 1);
    onFinish();
}
