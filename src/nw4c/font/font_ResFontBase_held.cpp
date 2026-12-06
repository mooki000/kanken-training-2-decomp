/* SPDX-License-Identifier: GPL-3.0-only
 * Adapted from ctrdecomp/NintendoWare4Ctr sources/libraries/font/font_ResFontBase.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-06: isolated ResFontBase::GetGlyph and GetCharWidth definitions using
 * upstream GetGlyphIndex helper (sole definition in repo).
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#define NW_RELEASE
#include <nw/font/font_ResFontBase.h>

namespace nw {
namespace font {

inline ResFontBase::GlyphIndex ResFontBase::GetGlyphIndex(CharCode c) const
{
    GlyphIndex index = FindGlyphIndex(c);
    return (index != GLYPH_INDEX_NOT_FOUND) ? index : m_pFontInfo->alterCharIndex;
}

void ResFontBase::GetGlyph(Glyph* pGlyph, CharCode code) const
{
    GetGlyphFromIndex(pGlyph, GetGlyphIndex(code));
}

int ResFontBase::GetCharWidth(CharCode code) const
{
    return GetCharWidths(code).charWidth;
}

}
}
