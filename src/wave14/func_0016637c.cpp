/* SPDX-License-Identifier: GPL-3.0-only
 * Adapted from NintendoWare4Ctr sources/libraries/lyt/lyt_Pane.cpp at
 * pinned commit 15ddb5632db5a6f0d2f46e3827fc78df468684bd.
 * Modified 2026-12-12: isolate the vertex origin on the retail Pane;
 * only the low nibble of m_BasePosition selects the alignment.
 * See src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/lyt/lyt_Pane.h>

namespace nw { namespace lyt {

const math::VEC2 Pane::GetVtxPos() const
{
    math::VEC2 base(0.0f, 0.0f);
    const u8 origin = m_BasePosition & 0xf;
    const u8 horizontal = origin % HORIZONTALPOSITION_MAX;
    if (horizontal == HORIZONTALPOSITION_CENTER)
        base.x = m_Size.width * -0.5f;
    else if (horizontal == HORIZONTALPOSITION_RIGHT)
        base.x = -m_Size.width;
    const u8 vertical = origin / HORIZONTALPOSITION_MAX;
    if (vertical == VERTICALPOSITION_CENTER)
        base.y = m_Size.height * 0.5f;
    else if (vertical == VERTICALPOSITION_BOTTOM)
        base.y = m_Size.height;
    return base;
}

} }
