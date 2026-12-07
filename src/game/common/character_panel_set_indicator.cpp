#include "game/screen.h"
#include "game/character_panel.h"

/* [INFERENCE] Private slot-index helper; historical helper identity is unknown. */
static int indicator_slot(void) { return 10; }

extern "C" void func_0016e798(CharacterPanel *panel, int value)
{
    int index = indicator_slot();
    if ((unsigned)value >= 3) func_0016e7e0(panel, index, 0);
    func_001b5b60(panel, index, value);
    func_0016e7e0(panel, index, 1);
}
