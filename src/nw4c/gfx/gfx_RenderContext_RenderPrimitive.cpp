/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/gfx/gfx_RenderContext.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-10: select RenderContext::RenderPrimitive (upstream lines 690-719)
 * only; omit the debug-only assertions; retail difference: the per-stream
 * internal::NWUseCmdlist(buffer, size) call is written out (see below); algorithm unchanged.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/gfx/gfx_RenderContext.h>
#include <nw/gfx/gfx_ShaderProgram.h>
#include <nw/gfx/res/gfx_ResShape.h>
#include <nw/gfx/gfx_CommandUtil.h>

namespace nw{
namespace gfx{

void RenderContext::RenderPrimitive(ResPrimitive primitive)
{
    NW_ASSERT(primitive.IsValid());

    m_ShaderProgram->FlushUniform();

    if ((primitive.GetFlags() & ResPrimitive::FLAG_COMMAND_HAS_BEEN_SETUP) == 0)
    {
        ResShaderProgramDescription description = m_ShaderProgram->GetActiveDescription();
        bool hasGeometryShader = (description.GetGeometryShaderObject() > 0);

        primitive.SetupDrawCommand(hasGeometryShader);
    }

    ResIndexStreamArray indexStreams = primitive.GetIndexStreams();
    ResIndexStreamArray::iterator end = indexStreams.end();
    for (ResIndexStreamArray::iterator stream = indexStreams.begin(); stream != end; ++stream)
    {
        ResIndexStream indexStream = *stream;

        if (!indexStream.IsVisible())
        {
            continue;
        }

        /* Output-shaping spelling: upstream calls internal::NWUseCmdlist(
         * m_CommandCache, m_CommandCacheSize), whose body is
         * nw::os::MemCpy(__cb_current_command_buffer, buffer, size) followed by
         * __cb_current_command_buffer += size >> 2, and nw::os::MemCpy forwards to
         * nn::nstd::ARMv6::MemCpy. Through that two-level inline chain ARMCC
         * loads the size into the argument register first; the retail code loads it
         * straight into its callee-saved home, which the same body written here
         * with a direct nn::nstd::ARMv6::MemCpy call reproduces. */
        int size = indexStream.ref().m_CommandCacheSize;
        nn::nstd::ARMv6::MemCpy(__cb_current_command_buffer, indexStream.ref().m_CommandCache, size);
        __cb_current_command_buffer += size >> 2;
    }
}

}
}
