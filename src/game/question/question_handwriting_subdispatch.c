#include "game/training_screen.h"

static __inline void update_modal_state(struct QuestionHandwritingScene *screen)
{
    switch (screen->states[6]) {
    case 39:
        func_001692f8(screen, 1);
        screen->states[screen->current] = 40;
        screen->phase = 0;
        break;
    case 40:
        func_001dd6c8(screen);
        if (func_0017710c(screen->base.controls, 3) == 0) {
            screen->states[screen->current] = 41;
            screen->phase = 0;
        }
        break;
    case 41: {
        int previous;
        func_001692f8(screen, 0);
        previous = screen->current;
        screen->current = screen->previous;
        screen->previous = previous;
        screen->phase = 0;
        break;
    }
    }
}

void func_001debb4(struct QuestionHandwritingScene *screen)
{
    switch (screen->current) {
    case 0: func_001dfcb0(screen); break;
    case 1: func_001de4f8(screen); break;
    case 2: func_001dfe88(screen); break;
    case 3: func_001df9d0(screen); break;
    case 4: func_001de638(screen); break;
    case 5: func_001df028(screen); break;
    case 6: update_modal_state(screen); break;
    case 7: func_001decc0(screen); break;
    }
}
