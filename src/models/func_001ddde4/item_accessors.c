#include "game/text.h"

/* [INFERENCE] Tiny item category accessor is a possible armlink-removed definition;
 * neither helper identity nor original spelling is recovered. */
int r41279_item_category(const struct MenuItem *item)
{
    return (signed char)item->reserved10;
}
