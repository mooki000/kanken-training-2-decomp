#include "game/counted_list.h"

/* [INFERENCE] List-head wrapper forwarding &list->head to func_001f478c. */
struct CountedList {
    unsigned reserved00[2];
    const struct CountedNode *head;
};

int func_001f4784(const struct CountedList *list)
{
    return func_001f478c(&list->head);
}
