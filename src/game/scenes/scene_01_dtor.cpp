#include "game/functions.h"
#include "game/selection_cleanup.h"
#include "game/scene_lifecycle.h"

TitleScreenScene::~TitleScreenScene()
{
    if (!func_00177124(7)) {
        func_00177084();
        func_00168618(first_options->handles);
        func_001685c0(second_options->handles);
        if (display)
            func_0016f024(&animation);
        func_00176e24(this);
        func_00176df4();
        func_00176dc8(index);
    }
}
