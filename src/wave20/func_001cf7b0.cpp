/* SPDX-License-Identifier: GPL-3.0-only
 * Native declaration and layout: ctrdecomp/NintendoWare4Ctr
 * include/nw/lyt/lyt_TextBox.h at 15ddb5632db5a6f0d2f46e3827fc78df468684bd.
 * Modified 2026-12-12: express the project's 001cf7b0 initializer on the
 * retail TextBox and forward its allocation flags through the native virtual.
 * See src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/lyt/lyt_TextBox.h>

namespace nw { namespace lyt {

void TextBox::Init(u16 allocStrLen, u8 flags)
{
    m_pTextBuf = 0;
    m_TextBufBytes = 0;
    m_TextLen = 0;
    m_pFont = 0;
    m_FontSize.width = 0.0f;
    m_FontSize.height = 0.0f;
    // [INFERENCE] Reads the existing position; initialization by the constructors is unproved.
    // The intermediate byte conversion matters: an input of 255 gives 3, not 4.
    m_TextPosition = static_cast<u8>(m_TextPosition / HORIZONTALPOSITION_MAX
        * HORIZONTALPOSITION_MAX + HORIZONTALPOSITION_CENTER);
    m_TextPosition = static_cast<u8>(m_TextPosition % HORIZONTALPOSITION_MAX
        + VERTICALPOSITION_CENTER * HORIZONTALPOSITION_MAX);
    m_LineSpace = 0.0f;
    m_CharSpace = 0.0f;
    m_pTagProcessor = 0;
    m_pDispStringBuf = 0;
    m_TextAlignment = TEXTALIGNMENT_SYNCHRONOUS;
    m_IsPTDirty = 0;
    AllocStringBuffer(allocStrLen, flags);
}

} }
