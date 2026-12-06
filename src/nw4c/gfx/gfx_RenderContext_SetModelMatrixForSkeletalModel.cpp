/* SPDX-License-Identifier: GPL-3.0-only
 * Adapted from ctrdecomp/NintendoWare4Ctr sources/libraries/gfx/gfx_RenderContext.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-06: isolated RenderContext::SetModelMatrixForSkeletalModel definition
 * using public headers and game/matrix.h.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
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
