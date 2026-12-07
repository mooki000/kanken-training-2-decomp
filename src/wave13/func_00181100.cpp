#include "game/material.h"
#include "game/runtime.h"
#include "game/screen.h"

extern "C" void func_00181100(BoundDisplayObject *object, int resource, int replace)
{
    DisplayBinding *binding = object->bindings[0];
    binding->texture_resource = resource;
    if (resource != -1) {
        func_0014c5c4(binding->pane, binding->material, resource, replace);
        return;
    }
    nw::lyt::Material **slot = binding->material;
    DisplayPane *pane = binding->pane;
    if (*slot) {
        delete *slot;
        nw::lyt::Material *material = static_cast<nw::lyt::Material *>(
            ::operator new(sizeof(nw::lyt::Material), data_002232d5));
        if (material)
            material = func_0017fe04(material);
        *slot = material;
        /* ORIGINAL BUG: allocation failure is not checked before this access. */
        material->SetUserAllocated();
        func_0017fda4(pane, *slot);
    }
    /* ORIGINAL BUG: Pane::GetMaterial() returns null when GetMaterialNum() == 0;
     * dereferenced without a null check. */
    binding->pane->GetMaterial()->SetTexMapNum(0);
    binding->pane->GetMaterial()->SetTexCoordGenNum(0);
}
