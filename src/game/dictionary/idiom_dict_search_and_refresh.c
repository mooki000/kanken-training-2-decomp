#include "game/screen.h"
#include "game/selection.h"
#include "game/messages.h"
#include "game/screen_operations.h"
#include "game/drawing_screen.h"

extern const unsigned short data_001bc29c[];

/* [INFERENCE] Reading-order (mode 0) and character-order (mode 1) idiom
 * searches over the dictionary text resource; both fill an index list. */
extern int func_001dcaf0(struct W11TextResource *dictionary, const unsigned short *query,
                         short *output, int capacity, int start);

static void refresh_rows(struct IdiomDictionaryScene *screen)
{
    int base = screen->page * 5;
    int i = 0;
    int row;
    for (row = 0; row < 5; ++row) {
        int index = i + base;
        /* func_001bbc50 resets page to 0 before this refresh, so index = row
         * (0..4) here; the unchecked negative-page case belongs to the
         * page-driven refresh func_0016c9f0. */
        if (index < screen->item_count && index < 495)
            func_001eafa0(screen->base.display, i,
                          func_00170c00(screen->base.primary, screen->indices[index]));
        else
            func_001eafa0(screen->base.display, i, data_001bc29c);
        ++i;
    }
}

void func_001bbc50(struct IdiomDictionaryScene *screen)
{
    int i;
    for (i = 0; i < 7; ++i) {
        int ch = func_0016e03c(screen->base.characters, i);
        screen->query[i] = (unsigned short)ch;
        if (ch == 0)
            break;
    }
    switch (screen->input_mode) {
    case 0:
        screen->item_count = func_001dcaf0(screen->base.primary, screen->query, screen->indices, 495, 0);
        break;
    case 1:
        screen->item_count = func_001771fc(screen->base.primary, screen->query, screen->indices, 495, 0);
        break;
    }
    screen->last_page = (screen->item_count - 1) / 5;
    screen->page = 0;
    func_0017a034(screen->base.numbers, 0, 1);
    func_0017a034(screen->base.numbers, 1, screen->last_page + 1);
    if (screen->item_count == 0)
        func_00177198(screen->base.message, screen->base.primary, -1);
    func_0016cb00(screen);
    refresh_rows(screen);
    func_0016c9f0(screen);
}
