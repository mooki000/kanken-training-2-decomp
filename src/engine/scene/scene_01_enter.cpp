#include "game/scene_dispatch.h"

extern "C" void SceneDispatch_EnterScene01(void)
{
    CallbackTarget *scene = static_cast<CallbackTarget *>(&bss_0028da50);
    scene->onEnter();
}
