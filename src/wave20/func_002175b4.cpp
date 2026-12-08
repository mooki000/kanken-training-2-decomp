#define NW_RELEASE
#include <preinclude.h>
#include <nw/font/font_WideTextWriter.h>

extern "C" float func_002175b4(const nw::font::WideTextWriter *writer)
{
    const nw::font::Font *font = writer->GetFont();
    int lineFeed = font ? font->GetLineFeed() : 0;
    return lineFeed * writer->GetScaleV() + writer->GetLineSpace();
}
