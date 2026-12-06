#include "game/font_resource.h"

extern unsigned short func_001efd80(const struct FontResource *font, unsigned short code);

static __forceinline unsigned short resolve_glyph_index(const struct FontResource *font,
                                                        unsigned short code)
{
    unsigned short index = func_001efd80(font, code);
    return index == 0xffff ? font->information->alternate_index : index;
}

static __forceinline const struct GlyphWidths *find_widths(const struct FontInformation *information,
                                                           unsigned index)
{
    const struct FontWidthBlock *widths;
    for (widths = information->widths; widths != 0; widths = widths->next) {
        if (widths->first <= index && index <= widths->last)
            return &widths->entries[index - widths->first];
    }
    return &information->default_widths;
}

struct GlyphWidths func_001efd08(const struct FontResource *font, unsigned short code)
{
    unsigned index = resolve_glyph_index(font, code);
    return *find_widths(font->information, index);
}
