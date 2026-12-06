#include "game/scene_dispatch.h"

extern "C" void SceneDispatch_EnterScene04(void)
{
    CallbackTarget *scene = static_cast<CallbackTarget *>(&bss_0028dfa4);
    scene->onEnter();
}
