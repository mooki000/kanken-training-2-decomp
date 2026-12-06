#include "game/screen.h"
#include "game/selection_collections.h"

void func_001b7530(struct ChoiceCollection *screen, int enabled, int first, int second)
{
    func_0016e1d0(screen, 0x34, enabled);
    func_0016e1d0(screen, 0x35, enabled);
    if (enabled) {
        func_001b7c9c(screen, 0x34, first, screen->labels);
        func_001b7c9c(screen, 0x35, second, screen->labels);
    }
}
