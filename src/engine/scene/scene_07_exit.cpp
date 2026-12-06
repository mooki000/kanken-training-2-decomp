#include "game/scene_dispatch.h"

extern "C" void SceneDispatch_ExitScene07(void)
{
    CallbackTarget *scene = static_cast<CallbackTarget *>(&bss_0028e318);
    scene->onExit();
}
