#ifndef GAME_SCENE_DISPATCH_H
#define GAME_SCENE_DISPATCH_H

#include "game/deferred_callback.h"

#ifdef __cplusplus
/* [INFERENCE] All 21 contiguous static scene singletons dispatched virtually via
 * CallbackTarget::onEnter() / CallbackTarget::onExit(). Concrete derived scene
 * classes arrive atomically in pkg4_scene_hierarchy_v20. */
extern "C" {
extern CallbackTarget bss_0028d9a4; /* Scene 00 */
extern CallbackTarget bss_0028da50; /* Scene 01 */
extern CallbackTarget bss_0028db2c; /* Scene 02 */
extern CallbackTarget bss_0028dd7c; /* Scene 03 */
extern CallbackTarget bss_0028dfa4; /* Scene 04 */
extern CallbackTarget bss_0028e1e0; /* Scene 05 */
extern CallbackTarget bss_0028e27c; /* Scene 06 */
extern CallbackTarget bss_0028e318; /* Scene 07 */
extern CallbackTarget bss_0028e404; /* Scene 08 */
extern CallbackTarget bss_0028e790; /* Scene 09 */
extern CallbackTarget bss_0028e848; /* Scene 10 */
extern CallbackTarget bss_0028e900; /* Scene 11 */
extern CallbackTarget bss_0028ecf4; /* Scene 12 */
extern CallbackTarget bss_0028f080; /* Scene 13 */
extern CallbackTarget bss_0028f200; /* Scene 14 */
extern CallbackTarget bss_0028f3d8; /* Scene 15 */
extern CallbackTarget bss_0028f850; /* Scene 16 */
extern CallbackTarget bss_0028fd24; /* Scene 17 */
extern CallbackTarget bss_0028fdd4; /* Scene 18 */
extern CallbackTarget bss_0028fe70; /* Scene 19 */
extern CallbackTarget bss_0028ff10; /* Scene 20 */
}
#endif

#endif
