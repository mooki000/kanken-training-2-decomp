/* SPDX-License-Identifier: GPL-3.0-only
 * Lookup structure adapted from NintendoWare4Ctr contributors; upstream
 * sources/libraries/font/font_ResFontBase.cpp (ResFontBase::GetCharWidths,
 * GetGlyphIndex, both FindGlyphIndex overloads, GetCharWidthsFromIndex)
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: respelled as the address-named functions func_001f49b0 and
 * func_001f4a2c over the project FontResource/FontCodeMap/FontWidthBlock model; the
 * SCAN map is read through the native nw::font::CMapInfoScan/CMapScanEntry of
 * <nw/font/font_ResourceFormat.h>, as upstream FindGlyphIndex does; the map walk is a
 * separate helper, the cached index is kept in a local and FindGlyphIndex(c) is kept
 * out of line (__declspec(noinline)); algorithm unchanged. GNU GPL version 3; see
 * src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/font/font_ResourceFormat.h>
#include "game/font_resource.h"

/* [INFERENCE] Second ResFontBase-shaped font copy: vtable cells 0x00224c58 and
 * 0x00224d6c hold GetCharWidths (func_001f49b0) at the slot where the NW4C copy's
 * vtables hold func_001efd08 (cells 0x00223d14, 0x00223dd4); func_001f4a2c is its
 * FindGlyphIndex(c), which caches the last code/index pair, and GetGlyphIndex is
 * inlined into GetCharWidths. The font object uses the shared FontResource model,
 * as the accepted NW4C twin does. */

/* The method-2 (SCAN) code-map payload is the native nw::font::CMapInfoScan: an entry
 * count followed by sorted nw::font::CMapScanEntry {ccode, index} pairs. */

static unsigned short find_glyph_index(const FontCodeMap *map, unsigned short code)
{
    unsigned short index = 0xffff;
    switch (map->method) {
    case 0: {
        unsigned short offset = map->table()[0];
        index = static_cast<unsigned short>(code - map->first + offset);
        break;
    }
    case 1:
        index = map->table()[code - map->first];
        break;
    case 2: {
        const nw::font::CMapInfoScan *scan =
            reinterpret_cast<const nw::font::CMapInfoScan *>(map->table());
        const nw::font::CMapScanEntry *first = &scan->GetEntries()[0];
        const nw::font::CMapScanEntry *last = &scan->GetEntries()[scan->num - 1];
        while (first <= last) {
            const nw::font::CMapScanEntry *middle = first + (last - first) / 2;
            if (middle->ccode < code)
                first = middle + 1;
            else if (code < middle->ccode)
                last = middle - 1;
            else {
                index = middle->index;
                break;
            }
        }
        break;
    }
    }
    return index;
}

static unsigned short find_glyph_index(const FontResource *font, unsigned short code)
{
    for (const FontCodeMap *map = font->information->maps; map != 0; map = map->next) {
        if (map->first <= code && code <= map->last)
            return find_glyph_index(map, code);
    }
    return 0xffff;
}

/* The original keeps FindGlyphIndex(c) out of line: GetCharWidths calls it from
 * this unit (same-unit callee, no 8-byte stack realignment at the call); without
 * __declspec(noinline) ARMCC inlines it into func_001f49b0. */
extern "C" __declspec(noinline) unsigned short func_001f4a2c(const FontResource *font, unsigned short code)
{
    if (code == font->cached_code)
        return font->cached_index;
    font->cached_code = code;
    unsigned short index = find_glyph_index(font, code);
    font->cached_index = index;
    return index;
}

static inline unsigned short resolve_glyph_index(const FontResource *font, unsigned short code)
{
    unsigned short index = func_001f4a2c(font, code);
    return index == 0xffff ? font->information->alternate_index : index;
}

static inline const GlyphWidths *find_widths(const FontInformation *information, unsigned short index)
{
    const FontWidthBlock *widths;
    for (widths = information->widths; widths != 0; widths = widths->next) {
        if (widths->first <= index && index <= widths->last)
            return &widths->entries()[index - widths->first];
    }
    return &information->default_widths;
}

extern "C" GlyphWidths func_001f49b0(const FontResource *font, unsigned short code)
{
    unsigned index = resolve_glyph_index(font, code);
    return *find_widths(font->information, index);
}
