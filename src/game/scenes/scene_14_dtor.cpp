#include "game/functions.h"
#include "game/scene_lifecycle.h"

NameEditScene::~NameEditScene()
{
    if (!func_00177124(7)) {
        func_00177084();
        func_00181b58(10);
        if (controller) {
            func_0016d4f8(controller);
            func_0016d310(controller);
        }
        if (display_object)
            func_00183208(display_object);
        func_0016f024(&motion);
        /* ORIGINAL BUG: input cleanup is repeated unconditionally, including for null. */
        func_0016d310(controller);
        func_00176e24(this);
        func_00176df4();
        func_00176dc8(index);
    }
}
