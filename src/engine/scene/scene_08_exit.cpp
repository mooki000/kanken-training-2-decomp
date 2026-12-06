#include "game/scene_dispatch.h"

extern "C" void SceneDispatch_ExitScene08(void)
{
    CallbackTarget *scene = static_cast<CallbackTarget *>(&bss_0028e404);
    scene->onExit();
}
