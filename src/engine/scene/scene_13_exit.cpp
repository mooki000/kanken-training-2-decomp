#include "game/scene_dispatch.h"

extern "C" void SceneDispatch_ExitScene13(void)
{
    CallbackTarget *scene = static_cast<CallbackTarget *>(&bss_0028f080);
    scene->onExit();
}
