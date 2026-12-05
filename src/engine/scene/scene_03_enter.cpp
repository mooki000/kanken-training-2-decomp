#include "engine/scene.h"
#include "game/scene_dispatch.h"

/* [INFERENCE] Table callback has no evidenced incoming arguments; the
 * selected virtual method receives the global object as this. */

extern "C" void SceneDispatch_EnterScene03(void)
{
    bss_0028dd7c.invoke_slot02();
}
