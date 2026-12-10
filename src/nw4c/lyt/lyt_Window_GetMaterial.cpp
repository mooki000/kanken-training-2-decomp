/* SPDX-License-Identifier: GPL-3.0-only
 * Adapted from NintendoWare4Ctr, sources/libraries/lyt/lyt_Window.cpp.
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-10: isolate the two material virtuals. GetMaterial spells out
 * the bodies of GetContentMaterial and GetFrameMaterial, which upstream calls and
 * the retail override contains inline; the material pointer precedes the frame
 * count in the retail layout (include/nw/lyt/lyt_Window.h, modified 2026-12-07).
 * See src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/lyt/lyt_Window.h>

namespace nw { namespace lyt {

/* [INFERENCE] Window vtable cell 0x0022428c (Pane::GetMaterialNum slot). */
u8 Window::GetMaterialNum() const
{
    return u8(1 + this->m_FrameNum);
}

/* [INFERENCE] Window vtable cell 0x00224290 (Pane::GetMaterial(u32) slot). */
Material* Window::GetMaterial(u32 idx) const
{
    if (idx == 0)
        return m_pMaterial;
    const WindowFrame frameIdx = WindowFrame(idx - 1);
    if (frameIdx >= m_FrameNum)
        return NULL;
    return m_Frames[frameIdx].pMaterial;
}

} }
