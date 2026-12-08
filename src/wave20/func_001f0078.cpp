#define NW_RELEASE
#include <preinclude.h>
#include <nw/font/font_WideTextWriter.h>

extern "C" float func_001f0078(const nw::font::CharWriter *writer)
{
    return writer->m_pFont->GetHeight() * writer->m_Scale.y;
}
