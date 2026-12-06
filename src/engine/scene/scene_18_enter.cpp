#include "game/scene_dispatch.h"

extern "C" void SceneDispatch_EnterScene18(void)
{
    CallbackTarget *scene = static_cast<CallbackTarget *>(&bss_0028fdd4);
    scene->onEnter();
}
