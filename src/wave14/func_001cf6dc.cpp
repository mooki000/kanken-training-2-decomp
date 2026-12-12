/* SPDX-License-Identifier: GPL-3.0-only
 * Adapted from NintendoWare4Ctr sources/libraries/lyt/lyt_TextBox.cpp at
 * pinned commit 15ddb5632db5a6f0d2f46e3827fc78df468684bd.
 * Modified 2026-12-12: use the native text owner, retail writer and
 * double-buffer selection before generating commands.
 * See src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include "game/layout_draw.h"
#include "game/functions.h"

namespace nw { namespace lyt {

void TextBox::SetupDrawCharData(LayoutRenderContext* renderer) const
{
    LayoutDrawState writer;
    writer.base.geometry = m_pDispStringBuf;
    func_001cf504(this, &writer);
    if (m_IsPTDirty) {
        func_001da0e0(&writer);
        func_00216670(&writer, m_pTextBuf, m_TextLen);
        /* [INFERENCE] Callee identity: inlined by armlink. */
        func_00125b54(&writer);
        m_IsPTDirty = false;
    }
    font::DispStringBuffer* buffer = m_pDispStringBuf;
    if (!buffer->IsGeneratedCommand() && renderer) {
        if ((buffer->flags & 8) && buffer->alternateCommandBuffer) {
            if (buffer->commandBuffer == buffer->primaryCommandBuffer)
                buffer->commandBuffer = buffer->alternateCommandBuffer;
            else
                buffer->commandBuffer = buffer->primaryCommandBuffer;
        }
        func_001da51c(renderer, &writer);
    }
    func_00125b50(&writer);
}

} }
