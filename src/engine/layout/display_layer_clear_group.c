#include "game/screen.h"
#include "game/wave2_pure_c_decls.h"

static __inline void unlink_node(struct DisplayObjectList *object,
                                 struct BoundDisplayObject *target)
{
    struct BoundDisplayObject *cur = object->head;
    struct BoundDisplayObject *prev = 0;

    target->queued = 0;
    while (cur != 0 && cur != target) {
        prev = cur;
        cur = cur->next;
    }
    if (cur != 0) {
        if (prev == 0) {
            cur = cur->next;
            object->head = cur;
        } else {
            prev->next = cur->next;
            cur->next = 0;
        }
    }
}

void func_00186884(struct DisplayObjectList *object)
{
    struct BoundDisplayObject *node = object->head;
    if (node == 0)
        return;
    /* ORIGINAL BUG: unlinking a non-head node clears cur->next = 0 before
     * advancing node = node->next, terminating the walk early. */
    do {
        if (node->queued != 0 && (node->base.types[0] == 6 || node->base.types[0] == 5))
            unlink_node(object, node);
        node = node->next;
    } while (node != 0);
    object->head = 0;
}
