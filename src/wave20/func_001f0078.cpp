#define NW_RELEASE
#include <preinclude.h>
#include <nw/font/font_WideTextWriter.h>

/* [INFERENCE] Body equals upstream CharWriter::GetFontHeight (font_CharWriter.cpp).
 * The image holds two identical copies, 0x0017a6c8 and 0x001f0078. CharWriter is
 * not a template, so at most one is the nw::font member, and which one is
 * unproven; both stay address-named functions with the native receiver type. */
extern "C" float func_001f0078(const nw::font::CharWriter *writer)
{
    return writer->m_pFont->GetHeight() * writer->m_Scale.y;
}
