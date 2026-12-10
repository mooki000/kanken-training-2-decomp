#include "game/material.h"
#include "game/screen.h"

/* [INFERENCE] Replace all texture-environment stages of the primary binding. */
extern "C" void func_0014aa94(BoundDisplayObject *object, int count,
                              const nw::lyt::TevStage *stages)
{
    nw::lyt::Material *material = object->bindings[0]->pane->GetMaterial();
    /* The sole caller (0x00149888) has already dereferenced this binding's
     * material through 0x0014aaf4 and 0x0014ab30 and passes one stage. The
     * setter takes u8, while the copy bound is the full signed count. */
    material->SetTevStageNum(static_cast<u8>(count));
    for (int i = 0; i < count; ++i)
        material->SetTevStage(i, stages[i]);
}
