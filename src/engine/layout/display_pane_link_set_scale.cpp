#include "game/screen.h"

extern "C" void func_0015e480(DisplayPaneLink *link, float x, float y)
{
    link->pane->SetScale(nw::math::VEC2(x, y));
}
