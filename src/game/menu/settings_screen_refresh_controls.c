#include "game/animation.h"
#include "game/notification.h"
#include "game/screen_transition.h"
#include "game/selection.h"
#include "game/wave2_pure_c_decls.h"

static void enable_control(struct MainMenuScene *screen, int index, int enabled)
{
    func_00178e98(screen->base.controls, index);
    func_00179600(screen->base.controls, index, enabled);
    func_001770cc(screen->base.controls, index, enabled);
}

static void apply_value(int val, struct MainMenuScene *screen, int index, int flag)
{
    func_001e9818(screen->base.controls, index, val, flag);
}

void func_0016fa58(struct MainMenuScene *screen, int enabled)
{
    int i;
    int start, end;
    struct R41169OptionalPanel *panel = screen->base.optional_panel;
    func_001b472c(panel, enabled == 0 ? 12 : 15);
    for (i = 0; i < 16; ++i) {
        enable_control(screen, i, 0);
    }
    if (enabled != 0) {
        start = 10;
        end = 15;
    } else {
        start = 5;
        end = 10;
    }
    enable_control(screen, 15, 1);
    for (i = start; i < end; ++i) {
        int val;
        enable_control(screen, i, 1);
        switch (i) {
        case 5:
            val = func_00179148();
            break;
        case 6:
            val = func_001758d4();
            break;
        case 7:
            val = func_0016fa08();
            break;
        case 10:
            val = func_00170e38() ^ 1;
            break;
        case 11:
            val = func_00173608() ^ 1;
            break;
        case 12:
            val = func_0016f9f0() ^ 1;
            break;
        case 13:
            val = func_0016f9d8() ^ 1;
            break;
        default:
            continue;
        }
        if (val != -1) {
            apply_value(val, screen, i, 1);
        }
    }
}
