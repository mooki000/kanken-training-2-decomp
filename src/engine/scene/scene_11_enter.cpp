#include "game/scene_dispatch.h"

extern "C" void SceneDispatch_EnterScene11(void)
{
    CallbackTarget *scene = static_cast<CallbackTarget *>(&bss_0028e900);
    scene->onEnter();
}
