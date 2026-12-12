#include "game/packed_records.h"
#include "game/screen.h"
#include "game/training_screen.h"
#include "game/w11_control.h"
#include "game/wave2_pure_c_decls.h"

/* [INFERENCE] Both uses start at cell zero on the first page: layout 0
 * clears the grid; the search starts a new result set. The first slot is
 * a helper argument rather than a local (output-shaping: changing this or
 * reversing the slot/offset argument order changes the inlined layout).
 * The offset in the bound is added, not subtracted; here it is always zero. */
static void refresh_candidate_grid(struct KanjiDictionaryScene *screen, int slot, int page_offset)
{
    int row, col;

    screen->query[1] = 0;
    for (row = 0; row < 5; ++row) {
        for (col = 0; col < 3; ++col) {
            if (slot < screen->item_count + page_offset) {
                screen->query[0] = screen->entries[slot + page_offset];
                func_001eafa0(screen->base.display, slot, screen->query);
            } else {
                func_001eafa0(screen->base.display, slot, data_001b8234);
            }
            ++slot;
        }
    }
}

/* [INFERENCE] Reading search (mode 0) and single-character lookup (mode 1)
 * both use the secondary dictionary. Only the first seven query slots are
 * filled from the panel; the last is reserved for the terminator. */
void func_001b7ff4(struct KanjiDictionaryScene *screen)
{
    int i;
    for (i = 0; i < 7; ++i) {
        int ch = func_0016e03c(screen->base.characters, i);
        screen->query[i] = (unsigned short)ch;
        if (ch == 0)
            break;
    }
    if (screen->mode == 0) {
        screen->item_count = func_001dcfc0(screen->base.secondary, screen->query,
                                          screen->entries, 450);
    } else if (screen->mode == 1) {
        if (func_00169874(screen->base.secondary, screen->query[0]) != -1) {
            screen->entries[0] = screen->query[0];
            screen->item_count = 1;
        } else {
            screen->item_count = 0;
        }
    }
    screen->last_page = (screen->item_count - 1) / 15;
    screen->page = 0;
    func_0017a034(screen->base.numbers, 0, screen->page + 1);
    func_0017a034(screen->base.numbers, 1, screen->last_page + 1);
    if (screen->item_count == 0)
        func_001773cc(screen->base.message, screen->base.secondary, 0);
    /* The query is no longer needed, so the grid can reuse its first two
     * characters. The following page refresh also updates navigation. */
    refresh_candidate_grid(screen, 0, screen->page * 15);
    func_0016df0c(screen);
}

/* [INFERENCE] Layouts for input (0), results (1) and options (2).
 * L034_set_input_enabled denotes the same removed panel setter as in
 * func_001b8908; its historical name has not been recovered. */
void func_0016d6dc(struct KanjiDictionaryScene *screen, int mode)
{
    func_00178e98(screen->base.controls, 2);
    func_00178e98(screen->base.controls, 3);
    func_00178e98(screen->base.controls, 1);
    func_00178e98(screen->base.controls, 6);

    switch (mode) {
    case 0:
        func_0017a6f4(screen->base.buttons, 18);
        func_00174210(screen->base.selector, 137);
        func_00173d8c(screen->base.handle_panel, 38);
        func_001795cc(screen->base.navigation, 7, -1);
        func_00170e50(screen->base.navigation, 8);
        func_00170e50(screen->base.navigation, 13);
        func_00170e50(screen->base.navigation, 14);
        func_0016de90(screen->base.scalar, 5);
        func_00173ef4(screen->base.optional_panel);
        func_00179600(screen->base.controls, 0, 1);
        func_00179600(screen->base.controls, 1, 1);
        func_00179600(screen->base.controls, 2, 1);
        func_00179600(screen->base.controls, 3, 0);
        func_00179600(screen->base.controls, 4, 0);
        func_00179600(screen->base.controls, 5, 0);
        func_00179600(screen->base.controls, 6, 0);
        func_001e9818(screen->base.controls, 0, screen->mode, 1);
        func_001780c4(screen->base.controls, 2, 0, 0);
        func_001780c4(screen->base.controls, 2, 1, 0);
        func_0016de28(screen->base.animation, 0);
        func_00173fb4(screen->base.numbers);
        func_001b54e8(screen->base.characters, 1);
        func_001b5a28(screen->base.characters, 0);
        func_0016dd10(screen->rows, 0);

        screen->page = 0;
        screen->item_count = 0;
        refresh_candidate_grid(screen, 0, 0);
        break;
    case 1:
        func_00176ae8(screen->base.buttons, 7, 9);
        func_00174210(screen->base.selector, -1);
        func_0016f888(screen->base.handle_panel);
        func_001795cc(screen->base.navigation, 8, -1);
        func_00170e50(screen->base.navigation, 7);
        func_00179600(screen->base.controls, 3, 1);
        func_00179600(screen->base.controls, 6, 1);
        func_00179600(screen->base.controls, 2, 0);
        func_00179600(screen->base.controls, 0, 0);
        func_00179600(screen->base.controls, 1, 0);
        func_0016de28(screen->base.animation, 1);
        func_001b54e8(screen->base.characters, 0);
        func_0016dd10(screen->rows, 1);
        func_001b7ff4(screen);
        break;
    case 2:
        func_001795cc(screen->base.navigation, 13, 14);
        func_00170e50(screen->base.navigation, 7);
        func_00170e50(screen->base.navigation, 8);
        func_00170e50(screen->base.navigation, 9);
        func_00179600(screen->base.controls, 0, 0);
        func_00179600(screen->base.controls, 1, 0);
        func_00179600(screen->base.controls, 2, 0);
        func_00179600(screen->base.controls, 3, 1);
        func_00179600(screen->base.controls, 4, 1);
        func_00179600(screen->base.controls, 5, 1);
        func_001e9818(screen->base.controls, 4, func_001758d4(), 1);
        func_001e9818(screen->base.controls, 5, func_0016fa08(), 1);
        func_001b54e8(screen->base.characters, 0);
        L034_set_input_enabled(screen->base.characters, 0);
        func_00172a14(screen->base.scalar, 5);
        func_001b472c(screen->base.optional_panel, 14);
        break;
    }
}
