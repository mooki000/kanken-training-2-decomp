/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/lyt/lyt_Pane.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-11: select Pane::UnbindAnimationSelf (upstream line 268), body unchanged;
 *   normalize relative includes. The final call (a tail call to the directly following
 *   internal::UnbindAnimationLink, 0x0016b5fc) is turned into a NOP by armlink (linker model:
 *   1 branchnop).
 * GNU GPL version 3; see LICENSE.txt.
 */
#include <preinclude.h>
// Filename: lyt_Pane.cpp
//
// Project: NintendoWare4Ctr

#include <nw/lyt/lyt_Pane.h>
#include <nw/lyt/lyt_Common.h>
#include <nw/lyt/lyt_DrawInfo.h>
#include <nw/lyt/lyt_GraphicsResource.h>
#include <nw/lyt/lyt_Layout.h>
#include <nw/lyt/lyt_Animation.h>
#include <nw/lyt/lyt_Material.h>

namespace nw {
namespace lyt {

void Pane::UnbindAnimationSelf(AnimTransform* pAnimTrans)
{
    u32 nbMaterial = GetMaterialNum();
    for (u32 idx = 0; idx < nbMaterial; ++idx)
    {
        Material* pMaterial = GetMaterial(idx);
        if (pMaterial)
        {
            pMaterial->UnbindAnimation(pAnimTrans);
        }
    }

    internal::UnbindAnimationLink(&m_AnimList, pAnimTrans);
}

} // namespace lyt
} // namespace nw
