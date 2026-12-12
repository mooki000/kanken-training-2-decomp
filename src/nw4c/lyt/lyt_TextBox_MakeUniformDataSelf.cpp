/* SPDX-License-Identifier: GPL-3.0-only
 * Adapted from NintendoWare4Ctr include/nw/lyt/lyt_TextBox.h and
 * sources/libraries/lyt/lyt_TextBox.cpp at pinned commit
 * 15ddb5632db5a6f0d2f46e3827fc78df468684bd.
 * Modified 2026-12-12: recover the retail command cursor and the cached
 * buffer flag test preceding the dirty/generated-command checks.
 * See src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include "game/layout_draw.h"

namespace nw { namespace lyt {

unsigned char* TextBox::MakeUniformDataSelf(unsigned char* cursor,
    LayoutDrawInfo* info, LayoutRenderContext* renderer) const
{
    if (!GetStringLength() || !m_pFont || !m_pMaterial)
        return cursor;

    unsigned* commands = renderer->FlushBuffer(reinterpret_cast<unsigned*>(cursor));
    font::DispStringBuffer* buffer = GetDispStringBuffer();
    /* Bit 0 suppresses regeneration, not submission of the existing buffer. */
    if (!(buffer->flags & 1))
        UpdateDrawCharDataImpl(renderer, buffer);
    return reinterpret_cast<unsigned char*>(
        func_001cde44(renderer, commands, this, m_pMaterial, info));
}

} }
