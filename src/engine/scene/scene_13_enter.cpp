#include "game/scene_dispatch.h"

extern "C" void SceneDispatch_EnterScene13(void)
{
    CallbackTarget *scene = static_cast<CallbackTarget *>(&bss_0028f080);
    scene->onEnter();
}
