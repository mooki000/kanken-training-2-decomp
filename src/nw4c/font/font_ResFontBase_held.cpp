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
