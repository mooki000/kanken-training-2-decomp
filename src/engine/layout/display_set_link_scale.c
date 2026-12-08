#include "game/screen.h"

/* [INFERENCE] Scales the text pane linked through the object's first binding;
 * the index and z arguments are not used by the original. */
void func_0015e474(struct DisplayObject *object, int index, float x, float y, float z)
{
    struct BoundDisplayObject *bound = (struct BoundDisplayObject *)object;
    func_0015e480(bound->bindings[0]->payload.link, x, y);
}
