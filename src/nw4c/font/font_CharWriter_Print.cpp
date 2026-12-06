#include <preinclude.h>
#include <nw/font/font_CharWriter.h>

namespace nw {
namespace font {

f32 CharWriter::Print(CharCode code)
{
    Glyph glyph;
    f32 left;
    f32 advance;

    m_pFont->GetGlyph(&glyph, code);

    if (m_IsWidthFixed)
    {
        advance = m_FixedWidth;
        left = advance;
        left -= static_cast<f32>(glyph.widths.charWidth) * m_Scale.x;
        left *= 0.5f;
        left += static_cast<f32>(glyph.widths.left) * m_Scale.x;
    }
    else
    {
        const int leftPixels = glyph.widths.left;
        const int charWidth = glyph.widths.charWidth;
        const f32 scale = m_Scale.x;
        const f32 advanceWidth = static_cast<f32>(charWidth);
        const f32 leftWidth = static_cast<f32>(leftPixels);
        advance = advanceWidth * scale;
        left = leftWidth * scale;
    }

    PrintGlyph(m_CursorPos.x + left, glyph);
    m_CursorPos.x += advance;
    return advance;
}

}
}
