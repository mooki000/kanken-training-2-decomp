/* SPDX-License-Identifier: GPL-3.0-only
 * Project-authored ResPrimitive::SetupDrawCommand (neon32-res-cleanup), using
 * NintendoWare4Ctr contributors' headers adapted from ctrdecomp/NintendoWare4Ctr
 * at 15ddb5632db5a6f0d2f46e3827fc78df468684bd.
 * Modified 2026-12-12: identify the stream cache owner and command lifetime.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/gfx/res/gfx_ResShape.h>
#include <nw/gfx/gfx_ActivateCommand.h>

namespace nw {
namespace gfx {
namespace res {

void ResPrimitive::SetupDrawCommand(bool hasGeometryShader)
{
    ResIndexStreamArray indexStreams = this->GetIndexStreams();
    for (ResIndexStreamArray::iterator it = indexStreams.begin(); it != indexStreams.end(); ++it)
    {
        // The primitive retains the stream caches; only the write cursor is local.
        ResIndexStream indexStream = *it;
        internal::CommandBufferInfo bufferInfo(indexStream.ref().m_CommandCache,
                                               indexStream.ref().m_CommandCacheSize);
        internal::SetupDrawIndexStreamCommand(bufferInfo, indexStream, hasGeometryShader);
    }

    this->EnableFlags(FLAG_COMMAND_HAS_BEEN_SETUP);
}

} // namespace res
} // namespace gfx
} // namespace nw
