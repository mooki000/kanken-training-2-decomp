/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/gfx/gfx_RenderContext.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-11: select RenderContext::ActivateVertexAttribute (upstream line 318) only;
 * omit the debug-only assertion; the call to internal::ClearVertexAttribute() is spelled with
 * that function's accepted C identity func_00130f04 (see below); algorithm unchanged.
 * Modified 2026-12-12: clarify the C linkage qualification.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/gfx/gfx_ShaderProgram.h>
#include <nw/gfx/gfx_RenderContext.h>
#include <nw/gfx/gfx_ActivateCommand.h>
#include <nw/gfx/gfx_ShaderUniforms.h>
#include "game/material.h"

namespace nw {
namespace gfx {

void RenderContext::ActivateVertexAttribute(ResMesh mesh)
{
    if (m_IsVertexAttributeDirty)
    {
        /* Upstream: internal::ClearVertexAttribute(). Its body at 0x00130f04 is the accepted C
         * unit src/wave14/func_00130f04.c (void(void), declared in game/material.h); binding the
         * native name to that address would give the accepted C provider a native alias, so the
         * call keeps the address identity rather than changing the external symbol. */
        func_00130f04();
        m_IsVertexAttributeDirty = false;
    }

    internal::NWUseCmdlist(mesh.ref().m_ActivateCommandCache, mesh.ref().m_ActivateCommandCacheSize);
    internal::NWUseCmdlist(mesh.ref().m_IrScaleCommand, sizeof(mesh.ref().m_IrScaleCommand));

    const bool hasVertexAlpha = (mesh.ref().m_Flags & ResMesh::FLAG_HAS_VERTEX_ALPHA) ? true : false;
    const bool hasBoneWeightW = (mesh.ref().m_Flags & ResMesh::FLAG_HAS_BONE_WEIGHT_W) ? true : false;

    m_ShaderProgram->SetVertexUniformBool(NW_GFX_VERTEX_UNIFORM(ISVERTA), hasVertexAlpha);
    m_ShaderProgram->SetVertexUniformBool(NW_GFX_VERTEX_UNIFORM(ISBONEW), hasBoneWeightW);
}

} // namespace gfx
} // namespace nw
