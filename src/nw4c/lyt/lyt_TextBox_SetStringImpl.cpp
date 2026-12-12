/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/lyt/lyt_TextBox.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-10: select TextBox::SetStringImpl (upstream line 280) and an
 * in-unit inline copy of TextBox::GetStringBufferLength; retail differences
 * listed below. GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 *
 * Retail differences:
 * - the shipped SetStringImpl has two checks the pinned upstream lacks: it
 *   refuses a destination index beyond the current text length, and a
 *   non-zero length with a null or empty source string;
 * - GetStringBufferLength is out of line upstream (same file) and at
 *   0x001f15e0 in the image, where the accepted provider is the C view
 *   src/wave14/func_001f15e0.cpp. It is defined `inline` here so that this
 *   unit emits no second definition of that address. The shared declaration
 *   is inline too. This is its only use; the definition must be visible to
 *   any future caller. The upstream out-of-line spelling gives the same
 *   SetStringImpl bytes.
 * SetString(const wchar_t*, u16) (0x001cf418), upstream in this file, is the
 * separate unit src/nw4c/lyt/lyt_TextBox_SetString.cpp (reason there).
 */
#include <preinclude.h>
#include <cstring>
#include <nw/lyt/lyt_TextBox.h>

namespace nw{
namespace lyt{

inline u16 TextBox::GetStringBufferLength() const
{
    if (m_TextBufBytes == 0)
    {
        return 0;
    }

    return static_cast<u16>(m_TextBufBytes / sizeof(wchar_t) - 1);
}

u16 TextBox::SetStringImpl(const wchar_t* str,u16 dstIdx,u32 strLen)
{
    if (m_pFont == 0)
    {
        return 0;
    }

    if (m_pTextBuf == 0)
    {
        return 0;
    }

    const u16 bufLen = this->GetStringBufferLength();

    if (dstIdx >= bufLen)
    {
        return 0;
    }

    /* Retail only: appending past the current text is refused. */
    if (dstIdx > m_TextLen)
    {
        return 0;
    }

    /* Retail only: a counted copy needs a non-empty source. */
    if (strLen != 0 && (str == 0 || str[0] == 0))
    {
        return 0;
    }

    u32 cpLen = bufLen;
    cpLen -= dstIdx;

    cpLen = ut::Min(strLen, cpLen);

    /* ORIGINAL BUG: a zero count lets a null source through to memcpy,
     * which requires a valid source even for zero bytes. This is a source
     * contract issue, not evidence of a fault. The two-argument SetString
     * measures the source first and cannot pass that combination. */
    std::memcpy(this->m_pTextBuf + dstIdx, str, cpLen * sizeof(wchar_t));

    m_TextLen = static_cast<u16>(dstIdx + cpLen);
    m_pTextBuf[this->m_TextLen] = 0;

    this->UpdatePTDirty(true);

    return static_cast<u16>(cpLen);
}

}
}
