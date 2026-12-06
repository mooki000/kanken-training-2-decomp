#include "game/functions.h"
#include "game/scene_lifecycle.h"

void KanjiDictionaryScene::onExit()
{
    if (!func_00177124(7)) {
        func_00177084();
        index = 4;
        func_0016d394(rows);
        if (controller) {
            func_0016d4f8(controller);
            func_0016d310(controller);
        }
        func_0017731c(secondary);
        func_00176e24(this);
        func_00176df4();
        func_00176dc8(index);
    }
}
