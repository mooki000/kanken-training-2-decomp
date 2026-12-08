#include "game/screen.h"


void func_00195a08(struct DisplayObject *object, int index, int active)
{
    /* C99 6.7.2.1 first-member conversion from DisplayObject base (+0x00) to
     * its enclosing BoundDisplayObject (nested inside ResourceEvent). */
    struct DisplayBinding *slot = ((struct BoundDisplayObject *)object)->bindings[index];
    if (active == 0) {
        slot->flags &= ~2u;
    } else if (active == 1) {
        slot->flags |= 2u;
    } else if (active == 2) {
        slot->flags ^= 2u;
    }
}
