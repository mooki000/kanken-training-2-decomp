/* SPDX-License-Identifier: GPL-3.0-only
 * Adapted from ctrdecomp/NintendoWare4Ctr sources/libraries/font/font_CharWriter.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-06: isolated CharWriter::GetFontAscent definition using public headers.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/font/font_CharWriter.h>

namespace nw {
namespace font {

f32 CharWriter::GetFontAscent() const
{
    return static_cast<f32>(m_pFont->GetAscent()) * m_Scale.y;
}

}
}
