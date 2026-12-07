#include <preinclude.h>
#include "game/text_renderer.h"
#include "game/screen.h"

extern "C" void func_0015e5d4(DisplayPaneLink *surface, float x, float y, float z)
{
    surface->pane->SetRotate(nw::math::VEC3(x, y, z));
}
