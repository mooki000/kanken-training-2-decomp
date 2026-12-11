/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/gfx/gfx_MeshRenderer.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-10: select MeshRenderer::RenderSeparateDataShape (upstream lines
 * 105-162) only; omit the debug-only assertions; retail difference: the shape test is
 * spelled `shape.ptr() == NULL` (see below); algorithm unchanged.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/gfx/gfx_Common.h>
#include <nw/gfx/res/gfx_ResMesh.h>
#include <nw/gfx/gfx_SceneObject.h>
#include <nw/gfx/gfx_MeshRenderer.h>
#include <nw/gfx/gfx_RenderContext.h>
#include <nw/gfx/gfx_ShaderProgram.h>
#include <nw/gfx/gfx_SkeletalModel.h>
#include <nw/gfx/gfx_Skeleton.h>
#include <nw/ut/ut_Inlines.h>
#include <nw/ut/ut_ResUtil.h>
#include <nw/gfx/gfx_CommandUtil.h>
#include <nw/gfx/gfx_ActivateCommand.h>

namespace nw{
namespace gfx{

void MeshRenderer::RenderSeparateDataShape(Model* model, ResSeparateDataShape shape, s32 currentPrimitiveIndex)
{
    NW_NULL_ASSERT(this->m_RenderContext);
    /* Output-shaping spelling: upstream tests `!shape.IsValid()`. With that spelling
     * ARMCC tests the shape before saving registers (cmp/bxeq ahead of the push); the
     * retail function saves them first and tests the shape's home-register copy
     * (movs r5, r2), which the equivalent pointer comparison reproduces. */
    if (shape.ptr() == NULL)
    {
        return;
    }

    internal::NWSetVertexUniform3fv(VERTEX_SHADER_UNIFORM_POSOFFS_INDEX, 1, shape.GetPositionOffset());

    SkeletalModel* skeletalModel = ut::DynamicCast<SkeletalModel*>(model);

    if (this->m_RenderContext->GetModelCache() != model)
    {
        if (skeletalModel)
        {
            this->m_RenderContext->SetModelMatrixForSkeletalModel(skeletalModel);
        }
        else{
            this->m_RenderContext->SetModelMatrixForModel(model);
        }
    }

    ResPrimitiveSetArray primitiveSets = shape.GetPrimitiveSets();
    ResPrimitiveSetArray::iterator primitiveSetEnd = primitiveSets.end();

    for (ResPrimitiveSetArray::iterator primitiveSet = primitiveSets.begin(); primitiveSet != primitiveSetEnd; ++primitiveSet)
    {
        NW_ASSERT((*primitiveSet).IsValid());

        s32 boneIndexCount = (*primitiveSet).GetBoneIndexTableCount();

        if (skeletalModel == NULL || boneIndexCount == 0)
        {
            const ShaderProgram* shaderProgram = m_RenderContext->GetShaderProgram();

            shaderProgram->SetVertexUniformBool(NW_GFX_VERTEX_UNIFORM(ISSMOSK), false);
            shaderProgram->SetVertexUniformBool(NW_GFX_VERTEX_UNIFORM(ISRGDSK), false);

            shaderProgram->SetUniversal(0, model->WorldMatrix());
        }
        else{
            SetMatrixPalette(skeletalModel, *primitiveSet, boneIndexCount);
        }

        this->m_RenderContext->RenderPrimitive((*primitiveSet).GetPrimitives(currentPrimitiveIndex));
    }
}

}
}
