#include "game/scene_dispatch.h"

extern "C" void SceneDispatch_EnterScene16(void)
{
    CallbackTarget *scene = static_cast<CallbackTarget *>(&bss_0028f850);
    scene->onEnter();
}
