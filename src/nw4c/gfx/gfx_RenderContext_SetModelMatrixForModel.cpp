/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/gfx/gfx_RenderContext.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-11: select RenderContext::SetModelMatrixForModel (upstream line 235) only;
 * omit the debug-only assertions; the world-matrix upload names the identity matrix through
 * the project's one model of that static (see below); algorithm unchanged.
 * Modified 2026-12-12: document the shared helper's ARMCC qualification.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/gfx/gfx_ShaderProgram.h>
#include <nw/gfx/gfx_RenderContext.h>
#include "game/matrix.h"

namespace nw {
namespace gfx {

void RenderContext::SetModelMatrixForModel(Model* model)
{
    /* Upstream: m_ShaderProgram->SetWorldMatrix(math::MTX34::Identity()). The identity matrix is
     * the one function-local static the image shares with game code; the project models it once,
     * as __forceinline matrix34Identity() in game/matrix.h (its static and guard are bound in names.json and
     * used by the accepted func_0010dd88 and func_00180234). The inline SetWorldMatrix body
     * (gfx_ShaderProgram.h: NWSetVertexUniform4fv(VERTEX_SHADER_UNIFORM_WRLDMTX_INDEX, 3, world))
     * is written out with that model's float storage, so no second model of the static and no
     * Matrix34-to-MTX34 cast is introduced. [INFERENCE] Guard-release identity is erased. */
    const Matrix34 *identity = matrix34Identity();
    internal::NWSetVertexUniform4fv(VERTEX_SHADER_UNIFORM_WRLDMTX_INDEX, 3, identity->elements);
    m_ShaderProgram->SetModelNormalMatrix(model->NormalMatrix());

    m_ModelCache = model;
}

} // namespace gfx
} // namespace nw
