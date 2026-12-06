#include "game/scene_dispatch.h"

extern "C" void SceneDispatch_EnterScene15(void)
{
    CallbackTarget *scene = static_cast<CallbackTarget *>(&bss_0028f3d8);
    scene->onEnter();
}
