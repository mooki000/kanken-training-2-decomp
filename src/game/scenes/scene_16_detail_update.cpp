/* [INFERENCE] callee identity: tier4_menu_row_selected is an armlink-inlined and removed getter; historical identity is unproved. */
#include "game/drawing_screen.h"
#include "game/training_screen.h"

void func_001bbfc4(IdiomDictionaryScene *screen)
{
    switch (screen->states[screen->mode]) {
    case 6:
        if (func_00177124(7) == 0) {
            screen->item_index = 0;
            func_0016c60c(screen, 1);
            func_001770cc(screen->controls, 3, 0);
            func_001770cc(screen->controls, 6, 0);
            func_0016cb00(screen);
            func_00181b68(7, 0, 1);
            screen->set_state(7);
        }
        break;
    case 7:
        if (func_00177124(7) == 0)
            screen->set_state(8);
        break;
    case 8:
        if (screen->counter == 0) {
            screen->counter = 1;
            func_001770cc(screen->controls, 3, 1);
            func_001770cc(screen->controls, 6, 1);
        }
        if (func_0017710c(screen->controls, 3) == 0) {
            screen->set_state(10);
            break;
        }
        switch (func_00178f84(screen->controls, 6)) {
        case 0:
            if (screen->page < screen->last_page) {
                ++screen->page;
                func_0016c9f0(screen);
                func_0016cb00(screen);
            }
            break;
        case 1:
            if (screen->page > 0) {
                --screen->page;
                func_0016c9f0(screen);
                func_0016cb00(screen);
            }
            break;
        }
        if (tier4_menu_row_selected(screen->rows) != -1) {
            screen->item_index = tier4_menu_row_selected(screen->rows) + screen->page * 5;
            func_0016cb00(screen);
        } else {
            float pos = func_001775a4(screen->animation);
            func_00177598(screen->message, pos, 0.0f);
        }
        break;
    case 9:
        break;
    case 10: {
        func_001770cc(screen->controls, 3, 0);
        func_001770cc(screen->controls, 6, 0);
        func_00181b68(7, 1, 1);
        {
            int m = 0;
            int prev = screen->mode;
            int st = 2;
            screen->mode = m;
            screen->previous_mode = prev;
            screen->states[0] = st;
        }
        break;
    }
    }
}
