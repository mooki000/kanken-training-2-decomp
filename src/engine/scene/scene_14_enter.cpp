#include "game/scene_dispatch.h"

extern "C" void SceneDispatch_EnterScene14(void)
{
    CallbackTarget *scene = static_cast<CallbackTarget *>(&bss_0028f200);
    scene->onEnter();
}
