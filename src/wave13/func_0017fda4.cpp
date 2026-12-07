#include "game/material.h"
#include "game/shader.h"
#include <nw/lyt/lyt_Layout.h>

extern "C" void func_0017fda4(DisplayPane *pane, nw::lyt::Material *material)
{
    nw::lyt::Material *previous = pane->material;
    if (previous == material)
        return;
    if (previous && !previous->IsUserAllocated()) {
        previous->~Material();
        nw::lyt::Layout::FreeMemory(previous);
    }
    pane->material = material;
    if (material)
        material->SetTextureDirty(true);
}
