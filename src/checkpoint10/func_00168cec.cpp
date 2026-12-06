#include "game/character_panel.h"

/* The original forwards entry r1 unchanged as the full-word alpha argument.
 * The dispatcher reads the CharacterPanel slot vector at +0x0c. */
void func_00168cec(CharacterPanel *controller, int alpha)
{
    func_0016e300(controller, 6, 255, 255, 255, alpha);
}
