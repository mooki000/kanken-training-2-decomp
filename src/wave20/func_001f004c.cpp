#define NW_RELEASE
#include <preinclude.h>
#include <nw/font/font_WideTextWriter.h>

extern "C" float func_001f004c(const nw::font::CharWriter *writer)
{
    return writer->m_pFont->GetWidth() * writer->m_Scale.x;
}
