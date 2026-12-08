#include "game/material.h"
#include "game/screen.h"

/* [INFERENCE] Replace all texture-environment stages of the primary binding. */
extern "C" void func_0014aa94(BoundDisplayObject *object, int count,
                              const nw::lyt::TevStage *stages)
{
    nw::lyt::Material *material = object->bindings[0]->pane->GetMaterial();
    /* ORIGINAL BUG: a material-less pane returns null and is used here.
     * The setter takes u8, but the copy bound is the original signed count. */
    material->SetTevStageNum(static_cast<u8>(count));
    for (int i = 0; i < count; ++i)
        material->SetTevStage(i, stages[i]);
}
