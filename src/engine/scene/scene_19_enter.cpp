#include "game/scene_dispatch.h"

extern "C" void SceneDispatch_EnterScene19(void)
{
    CallbackTarget *scene = static_cast<CallbackTarget *>(&bss_0028fe70);
    scene->onEnter();
}
