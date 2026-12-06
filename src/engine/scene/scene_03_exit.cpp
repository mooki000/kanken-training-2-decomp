#include "game/scene_dispatch.h"

extern "C" void SceneDispatch_ExitScene03(void)
{
    CallbackTarget *scene = static_cast<CallbackTarget *>(&bss_0028dd7c);
    scene->onExit();
}
