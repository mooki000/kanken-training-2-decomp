#include "game/material.h"
#include "game/screen.h"

extern "C" void func_0014ab30(struct BoundDisplayObject *object, nw::lyt::BlendMode mode)
{
    nw::lyt::Material *material = object->bindings[0]->pane->GetMaterial();
    /* ORIGINAL BUG: Pane::GetMaterial() returns null when GetMaterialNum() == 0;
     * dereferenced without a null check. */
    material->SetBlendMode(mode);
}
