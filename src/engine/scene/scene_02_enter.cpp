#include "game/scene_dispatch.h"

extern "C" void SceneDispatch_EnterScene02(void)
{
    CallbackTarget *scene = static_cast<CallbackTarget *>(&bss_0028db2c);
    scene->onEnter();
}
