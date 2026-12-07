#include "game/functions.h"
#include "game/notification.h"

/* Parameters follow struct TransformEntry's field order. Core and VFP argument registers are
 * allocated independently, so this order only shows at call sites (argument evaluation order
 * decides where an enclosing scene's literal pool lands). */
void func_0016f55c(int group, int index, unsigned value, float x, float y,
                   unsigned count, unsigned flags)
{
    struct TransformEntry *entry = &bss_00280af0.transforms[group][index];
    entry->reserved00 = value;
    entry->x = x;
    entry->y = y;
    entry->count = count;
    entry->flags = flags;
}
