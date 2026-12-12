#include "game/text.h"

/* [INFERENCE] Tiny item kind accessor: an armlink-removed definition (the
 * two calls in func_0017a49c are the one-instruction body in the image);
 * neither helper identity nor original spelling is recovered. Candidate-only:
 * it is not in the image and is credited nowhere. */
int menu_item_kind(const struct MenuItem *item)
{
    return item->kind;
}
