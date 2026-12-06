#include "game/scene_dispatch.h"

extern "C" void SceneDispatch_ExitScene05(void)
{
    CallbackTarget *scene = static_cast<CallbackTarget *>(&bss_0028e1e0);
    scene->onExit();
}
