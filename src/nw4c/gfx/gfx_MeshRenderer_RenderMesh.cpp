/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/gfx/gfx_MeshRenderer.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-11: select MeshRenderer::RenderMesh (upstream line 66) only; omit the
 * debug-only assertions and the default-case fatal error (release build); the material lookup
 * goes through the file-local helper material_for_mesh (see below); algorithm unchanged.
 * Modified 2026-12-12: attribute the historical material-lookup comparison.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/gfx/gfx_GfxObject.h>
#include <nw/gfx/gfx_MeshRenderer.h>
#include <nw/gfx/gfx_RenderContext.h>
#include <nw/gfx/gfx_ParticleModel.h>
#include <nw/gfx/gfx_ParticleSet.h>
#include <nw/gfx/gfx_ParticleCollection.h>

namespace nw {
namespace gfx {

/* Output-shaping (project-written helper): upstream writes
 * model->GetMaterial(mesh.GetMaterialIndex()) inline in both cases; that spelling compiles to
 * different code from +0x65 in the supplied c053-salvage comparison. */
static Material* material_for_mesh(Model* model, ResMesh mesh)
{
    return model->GetMaterial(mesh.GetMaterialIndex());
}

void MeshRenderer::RenderMesh(ResMesh mesh, Model* model)
{
    ResShape shape = model->GetResModel().GetShapes(mesh.GetShapeIndex());

    switch (shape.ref().typeInfo)
    {
    case ResSeparateDataShape::TYPE_INFO:{
            this->m_RenderContext->SetMaterial(material_for_mesh(model, mesh));
            this->m_RenderContext->ActivateContext();
            this->m_RenderContext->ActivateVertexAttribute(mesh);
            this->RenderSeparateDataShape(model, ResStaticCast<ResSeparateDataShape>(shape), mesh.GetCurrentPrimitiveIndex());
            this->m_RenderContext->DeactivateVertexAttribute(mesh);
        }
        break;

    case ResParticleShape::TYPE_INFO:{
            ParticleModel* particleModel = static_cast<ParticleModel*>(model);

            ParticleSet* particleSet = particleModel->GetParticleSets(mesh.GetShapeIndex());

            if (particleSet->GetParticleCollection()->GetCount() == 0)
            {
                return;
            }

            this->m_RenderContext->SetMaterial(material_for_mesh(model, mesh));
            this->m_RenderContext->ActivateParticleContext();
            this->RenderParticleShape(model, ResStaticCast<ResParticleShape>(shape), mesh.GetShapeIndex());
        }
        break;
    default:{
        }
    }
}

} // namespace gfx
} // namespace nw
