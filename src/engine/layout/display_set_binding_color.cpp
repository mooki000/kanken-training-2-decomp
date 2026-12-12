#include "game/material.h"
#include <nw/lyt/lyt_Layout.h>

/* [INFERENCE] Sets the RGB of one colour binding (-1 red selects white) and
 * pushes it, with the binding's alpha, to the bound pane. */
/* The separate blue/green/red assignments shape the sdk-profile instruction order. */
void func_0015ea0c(struct BoundDisplayObject *object, int index, int red, int green, int blue)
{
    struct DisplayBinding *binding = object->bindings[index];
    nw::lyt::Pane *pane;
    if (red == -1) {
        blue = 255;
        green = 255;
        red = 255;
    }
    binding->red = (unsigned char)red;
    binding->green = (unsigned char)green;
    binding->blue = (unsigned char)blue;
    pane = binding->layout->GetRootPane();
    func_0017aa90(pane, (unsigned char)red, (unsigned char)green, (unsigned char)blue,
                  binding->alpha);
}
