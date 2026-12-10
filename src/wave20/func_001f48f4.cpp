#define NW_RELEASE
#include <preinclude.h>
#include <nw/font/font_WideTextWriter.h>

/* [INFERENCE] Body equals upstream CharWriter::GetFontWidth (font_CharWriter.cpp).
 * The image holds two identical copies, 0x001f004c and 0x001f48f4. CharWriter is
 * not a template, so at most one is the nw::font member, and which one is
 * unproven; both stay address-named functions with the native receiver type. */
extern "C" float func_001f48f4(const nw::font::CharWriter *writer)
{
    return writer->m_pFont->GetWidth() * writer->m_Scale.x;
}
