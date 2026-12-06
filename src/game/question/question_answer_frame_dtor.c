#include "game/character_panel.h"

/* [INFERENCE] CharacterPanel destructor wrapper preserves the object pointer. */
struct CharacterPanel *func_001b63ec(struct CharacterPanel *screen)
{
    func_001b5114(screen);
    return screen;
}
