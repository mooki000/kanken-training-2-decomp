#include "engine/scene.h"
#include "game/scene_dispatch.h"

/* [INFERENCE] Shared scene-prefix type and virtual method names. */
/* Stored in the no-argument callback array at data_0023eec0.
 * Scene callback dispatchers discard their results.
 * [INFERENCE] The virtual result contract is void, as for the callback. */

extern "C" void SceneDispatch_EnterScene06(void)
{
    bss_0028e27c.invoke_slot02();
}
