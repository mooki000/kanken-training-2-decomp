#include "game/screen.h"
#include "game/wave2_pure_c_decls.h"

/* [INFERENCE] armlink-inlined BoundDisplayObject::screen setter removed by --remove;
 * the inferred field operation does not establish historical helper identity. */
void set_radar_display_screen(struct BoundDisplayObject *object, int index, unsigned screen)
{
    (void)index;
    object->screen = screen;
}
