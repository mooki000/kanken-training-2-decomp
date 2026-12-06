#include "game/item_text.h"
#include "game/text.h"
#include "game/selection.h"
#include "game/scene_classes.h"

void func_001dd884(struct QuestionHandwritingScene *screen)
{
    struct ItemPageSet *set = data_0023ecf4;
    struct ItemPage *page = func_0017a4e8(set, screen->page);
    /* ORIGINAL BUG: page and item lookup results are used without null checks. */
    struct MenuItem *item = func_0017a49c(page, screen->item, 0);
    int kind = item->text.kind;
    screen->display_mode = 0;
    screen->audio_mode = 0;
    screen->practice_selected = -1;
    switch (kind) {
    case 0: case 1: case 3: case 25:
        func_0016dc94(screen->base.controller, 1);
        goto finish;
    case 4:
        func_0016dc94(screen->base.controller, 2);
        goto finish;
    case 8: case 9: case 10: case 11: case 12: case 13: case 15:
    case 20: case 21: case 22: case 23:
        func_0016dc94(screen->base.controller, 0);
        goto finish;
    case 14:
        func_0016dc94(screen->base.controller, 6);
        goto finish;
    case 32:
        screen->display_mode = 2;
        break;
    default:
        screen->display_mode = 1;
        if (func_0017adc4(func_001791e0(&item->text, 0)) == 1)
            screen->audio_mode = 1;
        else
            screen->audio_mode = 2;
        break;
    }
finish:
    screen->lesson_view = func_00179148() ? 11 : 12;
    if (func_00179090(item))
        screen->alternate = 1;
    else
        screen->alternate = 0;
    if (screen->display_mode == 1)
        func_00179068(screen->base.controls, 8, 1);
    else
        func_00179068(screen->base.controls, 8, 0);
}
