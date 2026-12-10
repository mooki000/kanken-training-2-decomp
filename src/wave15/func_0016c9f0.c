#include "game/screen.h"
#include "game/selection.h"
#include "game/messages.h"
#include "game/drawing_screen.h"

extern const unsigned short data_001bc29c[];

void func_0016c9f0(struct IdiomDictionaryScene *screen)
{
    int base, i, row, index;
    func_0017a034(screen->base.numbers, 0, screen->page + 1);
    func_001780c4(screen->base.controls, 6, 0, screen->page != screen->last_page);
    func_001780c4(screen->base.controls, 6, 1, screen->page != 0);
    base = screen->page * 5;
    i = 0;
    for (row = 0; row < 5; ++row) {
        index = i + base;
        /* ORIGINAL BUG: negative page yields negative index, which passes both
         * signed upper-bound checks and reads screen->indices[index] out of bounds. */
        if (index < screen->item_count && index < 495)
            func_001eafa0(screen->base.display, i, func_00170c00(screen->base.primary, screen->indices[index]));
        else
            func_001eafa0(screen->base.display, i, data_001bc29c);
        ++i;
    }
    index = screen->item_index % 5 + screen->page * 5;
    if (index < screen->item_count)
        screen->item_index = index;
}
