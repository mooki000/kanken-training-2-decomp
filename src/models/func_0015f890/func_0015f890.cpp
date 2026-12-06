#include "game/item_pages.h"
#include "game/runtime.h"
/* [INFERENCE] The empty base-destruction boundary may have been armlink-inlined
 * and removed; its historical identity and original outlining are unknown. */

void func_0015f890(ItemPage *page)
{
    page->vtable = &data_00223508;
    func_0015f5e4(page);
    func_0019dc1c(completeTextResourceDestruction(page));
}
