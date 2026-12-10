#include "game/notification.h"

struct TransformEntry *func_00174454(int group, int index)
{
    return &bss_00280af0.transforms[group][index];
}

/* [INFERENCE] Reset all four transform records for the supplied group.
 * Output-shaping: the reset reaches each record through the getter defined above in this
 * unit, in a four-iteration loop; without the co-located getter it mismatches at +0x0. */
void func_00170f20(int group)
{
    int i;
    for (i = 0; i < 4; ++i) {
        struct TransformEntry *entry = func_00174454(group, i);
        entry->reserved00 = 0;
        entry->x = 0.0f;
        entry->y = 0.0f;
        entry->count = 0;
        entry->flags = 0;
    }
}
