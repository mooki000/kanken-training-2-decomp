#include "game/transition.h"

/* [INFERENCE] Candidate-only next-scene index setter on the common scene base,
 * inlined (one store) and removed by armlink at its callers. Its historical
 * identity and spelling are unrecovered. */
struct ScreenResourceManager *set_scene_index(struct ScreenResourceManager *scene, int index)
{
    scene->index = index;
    return scene;
}
