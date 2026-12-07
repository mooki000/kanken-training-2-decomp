#include <preinclude.h>
#include "game/screen.h"
#include "game/text_renderer.h"


static __inline void set_top(struct DisplayPaneLink *surface, unsigned char red,
                             unsigned char green, unsigned char blue, unsigned char alpha)
{
    surface->pane->SetTextColor(nw::lyt::TEXTCOLOR_TOP, nw::ut::Color8(red, green, blue, alpha));
}

static __inline void set_bottom(struct DisplayPaneLink *surface, unsigned char red,
                                unsigned char green, unsigned char blue, unsigned char alpha)
{
    surface->pane->SetTextColor(nw::lyt::TEXTCOLOR_BOTTOM, nw::ut::Color8(red, green, blue, alpha));
}


void func_0015e3f4(DisplayPaneLink *surface, unsigned char red,
                  unsigned char green, unsigned char blue, unsigned char alpha)
{
    set_top(surface, red, green, blue, alpha);
    set_bottom(surface, red, green, blue, alpha);
}
