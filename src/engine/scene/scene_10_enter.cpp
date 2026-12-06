#include "game/scene_dispatch.h"

extern "C" void SceneDispatch_EnterScene10(void)
{
    CallbackTarget *scene = static_cast<CallbackTarget *>(&bss_0028e848);
    scene->onEnter();
}
