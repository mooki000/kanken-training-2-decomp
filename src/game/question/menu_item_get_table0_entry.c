#include "game/text.h"

const unsigned short *func_001791e0(const struct MenuItem *item, int index)
{
    if (index >= 0 && index < item->tables[0].count)
        return item->tables[0].entries[index];
    return 0;
}
