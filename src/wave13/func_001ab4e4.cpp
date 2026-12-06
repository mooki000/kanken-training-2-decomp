#include "game/scene_classes.h"
#include "game/selection.h"

void MyKankenScene::onUpdate()
{
    onSubUpdate();
    func_001a78a4(this, 1);
    onFinish();
}
