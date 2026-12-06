#include "game/scene_dispatch.h"

extern "C" void SceneDispatch_EnterScene20(void)
{
    CallbackTarget *scene = static_cast<CallbackTarget *>(&bss_0028ff10);
    scene->onEnter();
}
