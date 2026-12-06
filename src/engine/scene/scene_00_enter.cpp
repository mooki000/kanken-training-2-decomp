#include "game/scene_dispatch.h"

extern "C" void SceneDispatch_EnterScene00(void)
{
    CallbackTarget *scene = static_cast<CallbackTarget *>(&bss_0028d9a4);
    scene->onEnter();
}
