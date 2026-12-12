#include "game/screen.h"

/* [INFERENCE] Candidate-only R1 setter. Both callers pass slot zero, but
 * queue selection is per object. No original helper or index role is proved. */
void bound_display_set_screen(struct BoundDisplayObject *object, int index, int screen)
{
    (void)index;
    object->screen = screen;
}
