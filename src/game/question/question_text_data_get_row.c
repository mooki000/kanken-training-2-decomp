#include "game/item_pages.h"

/* [INFERENCE] Code unit `column` of text row `row` of an item page (0 when the
 * row is absent). */
int func_0015f6d0(const struct ItemPage *page, int row, int column)
{
    const unsigned short *text = page->values[row];
    int character = 0;
    if (text != 0)
        character = text[column];
    return character;
}
