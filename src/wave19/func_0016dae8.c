#include "game/functions.h"
#include "game/selection.h"
#include "game/character_panel.h"
#include "game/drawing_screen.h"

void func_0016dae8(struct IdiomDictionaryScene *screen, int mode, int reset)
{
    screen->input_mode = mode;
    switch (mode) {
    case 0:
        func_0016e798(screen->base.characters, 2);
        func_00179724(screen->base.characters, 0, 0);
        screen->count = 7;
        func_0016dc94(screen->base.controller, 1);
        break;
    case 1:
        func_0016e798(screen->base.characters, 0);
        func_00179724(screen->base.characters, 4, 0);
        screen->count = 4;
        func_0016dc94(screen->base.controller, 0);
        break;
    }
    if (reset) {
        screen->selected = 0;
        func_0016dc50(screen->base.characters, screen->selected);
        func_00179ed4(screen->base.characters, 0);
    }
    func_001780c4(screen->base.controls, 2, 0, 0);
    func_001780c4(screen->base.controls, 2, 1, 0);
    func_0016dbc4(screen->base.controller);
}
