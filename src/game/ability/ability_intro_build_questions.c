#include "game/item_pages.h"

extern void func_001e5ec0(struct ItemPageSet *source, int index);

void func_001e5dac(struct ItemPageSet *source, int index)
{
    if (source->content && source->kind == 5)
        func_001e5ec0(source, index);
}
