#include "game/functions.h"
#include "game/scene_lifecycle.h"

static __forceinline void exit_user_setup(UserSetupScene *scene)
{
    if (!func_00177124(7)) {
        func_00177084();
        func_001c3854(scene->slots19->handles);
        func_001c42e8(scene->slots18->handles);
        if (scene->first_asset)
            func_00183208(scene->first_asset);
        if (scene->second_asset)
            func_00183208(scene->second_asset);
        func_0016f024(&scene->motion);
        if (scene->option) {
            func_0016d4f8(scene->controller);
            func_0016d310(scene->controller);
        }
        if (scene->option) {
            func_0016f55c(3, 1, 1u, 0.0f, 0.0f, 0u, 0u);
            scene->index = 10;
        } else {
            scene->index = 4;
        }
        func_00176e24(scene);
        func_00176df4();
        func_00176dc8(scene->index);
    }
}

UserSetupScene::~UserSetupScene()
{
    exit_user_setup(this);
}
