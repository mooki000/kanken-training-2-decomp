#include "game/text.h"

const unsigned short *func_00178f5c(const struct MenuItem *item, int index)
{
    if (index >= 0) {
        int slot = 1;
        if (index < item->tables[slot].count)
            return item->tables[slot].entries[index];
    }
    return 0;
}
