#include "game/scene_dispatch.h"

extern "C" void SceneDispatch_ExitScene04(void)
{
    CallbackTarget *scene = static_cast<CallbackTarget *>(&bss_0028dfa4);
    scene->onExit();
}
