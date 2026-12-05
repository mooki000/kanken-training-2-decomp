#include "engine/scene.h"
#include "game/scene_lifecycle.h"
#include "game/screen.h"

void Scene_ClearDisplayLayers(void)
{
    int index;
    for (index = 0; index < 8; ++index) {
        func_00196230(3, index);
        func_00196230(4, index);
    }
}
