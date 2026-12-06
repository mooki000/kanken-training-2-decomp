#include "game/mode_dispatch.h"

void RecordScene::onSubUpdate()
{
    if (active_layer == 0)
        func_001ec890(this);
    else if (active_layer == 1)
        func_001ed698(this);
}
