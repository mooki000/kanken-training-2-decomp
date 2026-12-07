#include "game/screen.h"

extern "C" void func_0015e698(DisplayPaneLink *link, float x, float y, float z)
{
    link->pane->SetTranslate(nw::math::VEC3(x, y, z));
}
