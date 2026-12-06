#include "game/scene_dispatch.h"

extern "C" void SceneDispatch_EnterScene09(void)
{
    CallbackTarget *scene = static_cast<CallbackTarget *>(&bss_0028e790);
    scene->onEnter();
}
