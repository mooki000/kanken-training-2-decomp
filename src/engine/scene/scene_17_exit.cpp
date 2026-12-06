#include "game/scene_dispatch.h"

extern "C" void SceneDispatch_ExitScene17(void)
{
    CallbackTarget *scene = static_cast<CallbackTarget *>(&bss_0028fd24);
    scene->onExit();
}
