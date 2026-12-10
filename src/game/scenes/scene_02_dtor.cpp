#include "game/functions.h"
#include "game/scene_lifecycle.h"

static __forceinline void exit_user_select(UserSelectScene *scene)
{
    if (!func_00177124(7)) {
        func_00177084();
        func_001c31c0(scene->slots3->handles);
        func_001c3618(scene->slots5->handles);
        if (scene->geometry)
            func_001c3c50(scene->geometry);
        func_001dc0a4(scene->review_index);
        if (func_0016d000(-1)) {
            scene->index = 13;
            func_00181b58(9);
        } else {
            func_00181b58(8);
            func_0016f55c(scene->index = 3, 0, 1u, 0.0f, 0.0f, 0u, 0u);
        }
        func_00176e24(scene);
        func_00176df4();
        func_00176dc8(scene->index);
    }
}

UserSelectScene::~UserSelectScene()
{
    exit_user_select(this);
}
