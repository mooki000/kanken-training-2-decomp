#include "game/item_text.h"

const unsigned short *func_001eb694(const struct MenuItem *item, int index)
{
    if (index >= 0) {
        int slot = 2;
        if (index < item->tables[slot].count)
            return item->tables[slot].entries[index];
    }
    return 0;
}
