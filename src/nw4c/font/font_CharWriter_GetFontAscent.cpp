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
