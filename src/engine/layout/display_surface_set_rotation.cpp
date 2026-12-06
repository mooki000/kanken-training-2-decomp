#include <preinclude.h>
#include "game/text_renderer.h"
#include "game/screen.h"

extern "C" void func_0015e5d4(DisplaySurface *surface, float x, float y, float z)
{
    SurfaceTextState *pane = surface->text;
    pane->rotation[0] = x;
    pane->rotation[1] = y;
    pane->rotation[2] = z;
    pane->flags &= 0xcf;
}
