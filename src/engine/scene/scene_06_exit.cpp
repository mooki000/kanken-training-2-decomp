#include "game/scene_dispatch.h"

extern "C" void SceneDispatch_ExitScene06(void)
{
    CallbackTarget *scene = static_cast<CallbackTarget *>(&bss_0028e27c);
    scene->onExit();
}
