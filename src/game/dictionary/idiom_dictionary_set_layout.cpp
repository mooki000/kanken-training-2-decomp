#include "game/drawing_screen.h"
#include "game/messages.h"
#include "game/notification.h"
#include "game/screen.h"
#include "game/selection.h"
#include "game/selection_collections.h"
#include "game/training_screen.h"
#include "game/w11_control.h"
#include "game/wave2_pure_c_decls.h"

/* Same byte as the accepted L034_set_input_enabled (panel_accessors.c). */
static inline void set_input_enabled(CharacterPanel *panel, int enabled)
{
    panel->input_enabled = static_cast<unsigned char>(enabled);
}

static void refresh_rows(IdiomDictionaryScene *screen, int first_page);

/* [INFERENCE] Switches the idiom dictionary between its list (0), detail (1)
 * and handwriting (2) control layouts. */
extern "C" void func_0016c60c(IdiomDictionaryScene *screen, int mode)
{
    func_00178e98(screen->controls, 2);
    func_00178e98(screen->controls, 3);
    func_00178e98(screen->controls, 1);
    func_00178e98(screen->controls, 6);

    switch (mode) {
    case 0:
        func_0017a6f4(screen->buttons, 18);
        func_00174210(screen->selector, 137);
        func_00173d8c(screen->handle_panel, 39);
        func_001795cc(screen->navigation, 7, -1);
        func_00170e50(screen->navigation, 8);
        func_00170e50(screen->navigation, 13);
        func_00170e50(screen->navigation, 14);
        func_0016de90(screen->scalar, 5);
        func_00173ef4(screen->optional_panel);
        func_00179600(screen->controls, 0, 1);
        func_00179600(screen->controls, 1, 1);
        func_00179600(screen->controls, 2, 1);
        func_00179600(screen->controls, 3, 0);
        func_00179600(screen->controls, 4, 0);
        func_00179600(screen->controls, 5, 0);
        func_00179600(screen->controls, 6, 0);
        func_001780c4(screen->controls, 2, 0, 0);
        func_001780c4(screen->controls, 2, 1, 0);
        func_0016de28(screen->animation, 0);
        func_00173fb4(screen->numbers);
        func_001b54e8(screen->characters, 1);
        func_001b5a28(screen->characters, 0);
        func_0016dd10(screen->rows, 0);
        refresh_rows(screen, 0);
        break;
    case 1:
        func_00176ae8(screen->buttons, 7, 9);
        func_00174210(screen->selector, -1);
        func_0016f888(screen->handle_panel);
        func_001795cc(screen->navigation, 8, -1);
        func_00170e50(screen->navigation, 7);
        func_00179600(screen->controls, 3, 1);
        func_00179600(screen->controls, 6, 1);
        func_00179600(screen->controls, 2, 0);
        func_00179600(screen->controls, 0, 0);
        func_00179600(screen->controls, 1, 0);
        func_0016de28(screen->animation, 1);
        func_001b54e8(screen->characters, 0);
        func_0016dd10(screen->rows, 1);
        func_001bbc50(screen);
        break;
    case 2:
        func_001795cc(screen->navigation, 13, 14);
        func_00170e50(screen->navigation, 7);
        func_00170e50(screen->navigation, 8);
        func_00170e50(screen->navigation, 9);
        func_00179600(screen->controls, 0, 0);
        func_00179600(screen->controls, 1, 0);
        func_00179600(screen->controls, 2, 0);
        func_00179600(screen->controls, 3, 1);
        func_00179600(screen->controls, 4, 1);
        func_00179600(screen->controls, 5, 1);
        func_001e9818(screen->controls, 4, func_001758d4(), 1);
        func_001e9818(screen->controls, 5, func_0016fa08(), 1);
        func_001b54e8(screen->characters, 0);
        set_input_enabled(screen->characters, 0);
        func_00172a14(screen->scalar, 5);
        func_001b472c(screen->optional_panel, 14);
        break;
    }
}

/* The refresh stores its page argument into both page and item_count; the
 * only call (list layout) passes 0, so every row shows the empty string and
 * the list starts empty. [INFERENCE] Whether item_count = page was intended
 * is unknown. The original stores one zero register to +0xbc and +0xc4
 * (0x0016c8ac, 0x0016c8bc) and keeps the page offset in a register of its
 * own; `item_count = 0`, or a reset before the page-driven refresh form,
 * give different code (output-shaping spelling). */
static void refresh_rows(IdiomDictionaryScene *screen, int first_page)
{
    int offset, i, row, index;
    screen->page = first_page;
    i = 0;
    offset = first_page * 5;
    screen->item_count = first_page;
    for (row = 0; row < 5; ++row) {
        index = i + offset;
        if (index < screen->item_count && index < 495)
            func_001eafa0(screen->display, i,
                          func_00170c00(screen->primary, screen->indices[index]));
        else
            func_001eafa0(screen->display, i, data_001bc29c);
        ++i;
    }
}
