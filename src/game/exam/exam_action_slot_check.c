#include "game/screen.h"
#include "game/audio.h"

#include "game/selection_collections.h"


/* ARMCC inline spelling retained from the accepted action query. */
static __inline int query_action_slot(const struct PairHandle *slot)
{
    int result = 0;
    const struct ResourceEvent *object = slot->object;
    if (object)
        result = func_00195874(&object->bound.base, 0);
    return result;
}

int func_001c0e7c(const struct ExamResultIconSlots *container, int index)
{
    int result = 0;
    /* The only two calls from func_00163770 pass indices 1 and 2. */
    if (index < 3) {
        const struct PairHandle *slot = container->slots[index];
        if (slot && slot->active)
            result = query_action_slot(slot);
    }
    return result;
}
