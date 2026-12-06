#include "game/item_pages.h"
#include "game/runtime.h"

extern "C" void func_00172f50(ItemPageSet *list)
{
    if (list->count > 0 && list->pages != 0) {
        for (int i = 0; i < list->count; ++i) {
            if (list->pages[i] != 0) {
                list->pages[i]->vtable->destroy(list->pages[i]);
                list->pages[i] = 0;
            }
        }
        func_0019e08c(list->pages);
    }
    list->kind = 0;
    list->variant = -1;
    list->metric8 = 0;
    list->metrica = 0;
    list->identifier = -1;
    list->count = 0;
    list->pages = 0;
    list->content = 0;
}
