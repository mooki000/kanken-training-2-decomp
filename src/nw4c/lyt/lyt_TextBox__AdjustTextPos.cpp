/* SPDX-License-Identifier: GPL-3.0-only
 * Adapted from ctrdecomp/NintendoWare4Ctr at
 * 15ddb5632db5a6f0d2f46e3827fc78df468684bd.
 * See src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/lyt/lyt_TextBox.h>
#include <nn/math/math_Arithmetic.h>
extern "C" float func_00186a6c(float x);
namespace nw { namespace lyt {
using namespace math;
static inline f32 half_coord(f32 v, bool isCeil)
{
    f32 h = v * 0.5f;
    if (isCeil)
        h = func_00186a6c(h);
    return h;
}
VEC2 TextBox::AdjustTextPos(const Size& size, bool isCeil) const
{
    bool ceil = isCeil;
    const Size *pSize = &size;
    HorizontalPosition hPos = GetTextPositionH();
    u8 textPos = m_TextPosition;
    f32 x;
    switch (hPos) {
    case HORIZONTALPOSITION_LEFT:
    default:
        x = 0.0f;
        break;
    case HORIZONTALPOSITION_CENTER:
        x = half_coord(pSize->width, ceil);
        break;
    case HORIZONTALPOSITION_RIGHT:
        x = pSize->width;
        break;
    }
    f32 y;
    switch (internal::GetVerticalPosition(textPos)) {
    case VERTICALPOSITION_TOP:
    default:
        y = 0.0f;
        break;
    case VERTICALPOSITION_CENTER:
        y = half_coord(pSize->height, ceil);
        break;
    case VERTICALPOSITION_BOTTOM:
        y = pSize->height;
        break;
    }
    return VEC2(x, y);
}
}}
