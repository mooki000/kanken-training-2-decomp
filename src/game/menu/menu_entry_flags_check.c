#include "game/selection.h"

void func_001e96b4(struct W6ListController *array, int index)
{
    struct W6ListGroup *entry = array->lists[index];
    if (entry)
        entry->flags |= 0x40;
}
