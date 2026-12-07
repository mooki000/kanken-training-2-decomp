#include <preinclude.h>
#include "game/text_renderer.h"
#include "game/screen.h"


extern "C" void func_0015e634(DisplayPaneLink *surface, float width, float height)
{
    surface->pane->set_text_size(nw::lyt::Size(width, height));
}
