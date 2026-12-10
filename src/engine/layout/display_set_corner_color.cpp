#include "game/screen.h"

/* [INFERENCE] Sets one corner's vertex colour of the object's first bound
 * pane; corners 1 and 2 swap to the pane's vertex order. */
extern "C" void func_00167e08(BoundDisplayObject *object, int corner,
                              unsigned char red, unsigned char green,
                              unsigned char blue, unsigned char alpha)
{
    DisplayBinding *binding = object->bindings[0];
    nw::ut::Color8 color(red, green, blue, alpha);
    /* The 0, 2, 1, 3 label order preserves the retail branch layout. */
    switch (corner) {
    case 0:
        binding->pane->SetVtxColor(0, color);
        break;
    case 2:
        binding->pane->SetVtxColor(1, color);
        break;
    case 1:
        binding->pane->SetVtxColor(2, color);
        break;
    case 3:
        binding->pane->SetVtxColor(3, color);
        break;
    }
}
