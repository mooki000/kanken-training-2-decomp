#include "game/scene_dispatch.h"

extern "C" void SceneDispatch_ExitScene00(void)
{
    CallbackTarget *scene = static_cast<CallbackTarget *>(&bss_0028d9a4);
    scene->onExit();
}
