#include "game/scene_dispatch.h"

extern "C" void SceneDispatch_ExitScene10(void)
{
    CallbackTarget *scene = static_cast<CallbackTarget *>(&bss_0028e848);
    scene->onExit();
}
