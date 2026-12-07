#include <preinclude.h>
#include "game/text_renderer.h"
#include "game/screen.h"
using nw::ut::Color8;
extern "C" void func_0015e534(DisplayPaneLink *surface, unsigned char red, unsigned char green,
                              unsigned char blue, unsigned char alpha)
{
    surface->pane->SetTextColor(nw::lyt::TEXTCOLOR_BOTTOM, Color8(red, green, blue, alpha));
}
