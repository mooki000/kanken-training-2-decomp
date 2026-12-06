#include "game/scene_classes.h"

void KanjiDictionaryScene::onUpdate()
{
    onSubUpdate();
    func_001b0600(rows);
    if (rows != 0 && animation != 0)
        func_0016d554(rows, func_0017a210(animation));
    onFinish();
}
