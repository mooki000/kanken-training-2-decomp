/* SPDX-License-Identifier: GPL-3.0-only
 * Adapted from ctrdecomp/NintendoWare4Ctr at
 * 15ddb5632db5a6f0d2f46e3827fc78df468684bd.
 * See src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/font/font_Font.h>

namespace {

struct TextBoxSize {
    float width;
    float height;
    TextBoxSize(float w, float h) : width(w), height(h) {}
    bool operator==(const TextBoxSize &rhs) const
    {
        return width == rhs.width && height == rhs.height;
    }
};

struct TextBoxView {
    unsigned char reserved00[0xe0];
    const nw::font::Font *font;
    TextBoxSize font_size;
    unsigned char reservedec[0x12];
    unsigned char dirty;

    bool UpdateDirty(bool changed)
    {
        dirty |= changed ? 1 : 0;
        return changed;
    }

    void SetFontSize(const TextBoxSize &size)
    {
        if (UpdateDirty(!(font_size == size))) {
            font_size = size;
        }
    }
};

} // namespace

extern "C" void func_001cf83c(TextBoxView *self, const nw::font::Font *pFont)
{
    if (pFont != NULL && pFont->GetCharacterCode() != nw::font::CHARACTER_CODE_UNICODE) {
        return;
    }

    if (self->UpdateDirty(self->font != pFont)) {
        self->font = pFont;
        if (self->font != NULL) {
            self->SetFontSize(TextBoxSize(
                static_cast<float>(self->font->GetWidth()),
                static_cast<float>(self->font->GetHeight())));
        } else {
            self->SetFontSize(TextBoxSize(0.0f, 0.0f));
        }
    }
}
