#include "game/category_progress.h"
#include "game/mode_dispatch.h"
#include "game/screen_transition.h"
#include "game/widget_slots.h"

static __inline void update_c12(struct RecordScene *screen)
{
    int i;
    for (i = 0; i <= 11; ++i) {
        screen->category_values[i] = func_001dc4a4(i);
        func_0017a034(screen->base.numbers, i + 12, screen->category_values[i]);
    }
    func_001c134c(screen->frame, screen->category_values, 12, 11.0f);
    func_001667e8(screen->frame->slots, 1, 12);
}

void func_001ed698(struct RecordScene *screen)
{
    switch (screen->states[screen->active_layer]) {
    case 9:
        func_00181b68(7, 1, 1);
        func_00166ae8(screen, 10, -1);
        break;
    case 10:
        if (!func_00177124(7)) {
            screen->transition_state = -1;
            func_001ec1b8(screen, 0);
            if (screen->states[0] == 6)
                func_00166ae8(screen, 12, -1);
            else if (screen->states[0] == 7)
                func_00166ae8(screen, 13, -1);
            else {
                func_00181b68(7, 0, 1);
                func_00166ae8(screen, 11, -1);
            }
        }
        break;
    case 11:
        if (func_00177124(7) == 0) {
            int *p = &screen->active_layer;
            screen->phase = 0;
            *p = 0;
        }
        break;
    case 12:
        update_c12(screen);
        func_00181b68(7, 0, 1);
        func_00166ae8(screen, 11, -1);
        break;
    case 13:
        if (!func_001ed464(screen)) {
            func_00181b68(7, 0, 1);
            func_00166ae8(screen, 11, -1);
        }
        break;
    }
}
