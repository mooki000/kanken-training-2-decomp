/* [INFERENCE] matrix34Identity() emits one armlink-inlined __cxa_guard_release
 * (0x00215ec4) inline_nop site, identical to other matrix34Identity() callers. */
#include <preinclude.h>
#include <nw/gfx/gfx_ShaderProgram.h>
#include <nw/gfx/gfx_RenderContext.h>
#include <nw/gfx/gfx_Skeleton.h>
#include "game/matrix.h"

void nw::gfx::RenderContext::SetModelMatrixForSkeletalModel(SkeletalModel* skeletalModel)
{
    if (ut::CheckFlag(skeletalModel->GetSkeleton()->GetResSkeleton().GetFlags(),
                      static_cast<bit32>(ResSkeletonData::FLAG_MODEL_COORDINATE)))
    {
        internal::NWSetVertexUniform4fv(VERTEX_SHADER_UNIFORM_WRLDMTX_INDEX, 3,
                                        skeletalModel->WorldMatrix());
    }
    else
    {
        const Matrix34* identity = matrix34Identity();
        internal::NWSetVertexUniform4fv(VERTEX_SHADER_UNIFORM_WRLDMTX_INDEX, 3,
                                        identity->elements);
    }
    m_ShaderProgram->SetModelNormalMatrix(skeletalModel->NormalMatrix());
    m_ModelCache = skeletalModel;
}
