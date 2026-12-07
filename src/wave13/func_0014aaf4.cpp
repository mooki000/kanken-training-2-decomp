#include "game/material.h"
#include "game/screen.h"

extern "C" void func_0014aaf4(struct BoundDisplayObject *object, int mode, float value)
{
    nw::lyt::Material *material = object->bindings[0]->pane->GetMaterial();
    /* ORIGINAL BUG: Pane::GetMaterial() returns null when GetMaterialNum() == 0 (dereferenced
     * unchecked), and nw::lyt::AlphaCompare leaves 3 padding bytes after func uninitialized. */
    nw::lyt::AlphaCompare compare(static_cast<nw::lyt::AlphaTest>(mode), value);
    material->SetAlphaCompare(compare);
}
