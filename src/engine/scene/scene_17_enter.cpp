#include "engine/scene.h"
#include "game/scene_dispatch.h"

/* [INFERENCE] Table callback has no evidenced incoming arguments; the
 * selected virtual method receives the global object as this. */

extern "C" void SceneDispatch_EnterScene17(void)
{
    bss_0028fd24.invoke_slot02();
}
