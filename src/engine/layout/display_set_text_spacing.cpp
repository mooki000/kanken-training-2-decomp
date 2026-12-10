#include <preinclude.h>
#include "game/text_renderer.h"
#include "game/screen.h"


extern "C" void func_0015e4a8(DisplayPaneLink *surface, float character_spacing, float line_spacing)
{
    surface->pane->SetCharSpace(character_spacing);
    surface->pane->SetLineSpace(line_spacing);
}
