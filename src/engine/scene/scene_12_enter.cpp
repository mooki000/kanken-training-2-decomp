#include "game/scene_dispatch.h"

extern "C" void SceneDispatch_EnterScene12(void)
{
    CallbackTarget *scene = static_cast<CallbackTarget *>(&bss_0028ecf4);
    scene->onEnter();
}
