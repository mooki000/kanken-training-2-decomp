#define NW_RELEASE
#include <preinclude.h>
#include <nw/font/font_WideTextWriter.h>

/* [INFERENCE] Body equals upstream TextWriterBase<CharType>::GetLineHeight. The
 * image holds two identical copies, 0x0017a690 and 0x002175b4; which copy (or
 * which instantiation, if one is the char writer with the same layout) is the
 * nw::font member is unproven, so both stay address-named functions. */
extern "C" float func_0017a690(const nw::font::WideTextWriter *writer)
{
    const nw::font::Font *font = writer->GetFont();
    int lineFeed = font ? font->GetLineFeed() : 0;
    return lineFeed * writer->GetScaleV() + writer->GetLineSpace();
}
