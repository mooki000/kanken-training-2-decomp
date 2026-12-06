#include "game/training_screen.h"

static inline void update_modal_state(QuestionHandwritingScene *screen)
{
    switch (screen->states[6]) {
    case 39:
        func_001692f8(screen, 1);
        screen->states[screen->current] = 40;
        screen->phase = 0;
        break;
    case 40:
        func_001dd6c8(screen);
        if (func_0017710c(screen->controls, 3) == 0) {
            screen->states[screen->current] = 41;
            screen->phase = 0;
        }
        break;
    case 41: {
        int prev;
        func_001692f8(screen, 0);
        prev = screen->current;
        screen->current = screen->previous;
        screen->previous = prev;
        screen->phase = 0;
        break;
    }
    }
}

void QuestionHandwritingScene::onSubUpdate()
{
    switch (current) {
    case 0: func_001dfcb0(this); break;
    case 1: func_001de4f8(this); break;
    case 2: func_001dfe88(this); break;
    case 3: func_001df9d0(this); break;
    case 4: func_001de638(this); break;
    case 5: func_001df028(this); break;
    case 6: update_modal_state(this); break;
    case 7: func_001decc0(this); break;
    }
}
