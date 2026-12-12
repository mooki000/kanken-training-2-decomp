#include "game/material.h"
#include <nw/lyt/lyt_Layout.h>


void func_0015e9dc(struct BoundDisplayObject *object, int index,
                   unsigned char alpha)
{
    struct DisplayBinding *binding = object->bindings[index];
    nw::lyt::Pane *pane;
    binding->alpha = alpha;
    pane = binding->layout->GetRootPane();
    func_0017aa90(pane, binding->red, binding->green, binding->blue, alpha);
}
