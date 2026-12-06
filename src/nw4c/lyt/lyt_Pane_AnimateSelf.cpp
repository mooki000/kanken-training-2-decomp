/* SPDX-License-Identifier: GPL-3.0-only
 * Adapted from ctrdecomp/NintendoWare4Ctr sources/libraries/lyt/lyt_Pane.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-06: isolated Pane::AnimateSelf definition using public headers.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/lyt/lyt_Pane.h>
#include <nw/lyt/lyt_Animation.h>
#include <nw/lyt/lyt_Material.h>

namespace nw {
namespace lyt {

void Pane::AnimateSelf(u32 option)
{
    for (AnimationList::ConstIterator it = m_AnimList.GetBeginIter(); it != m_AnimList.GetEndIter(); it++)
    {
        if (it->IsEnable())
        {
            AnimTransform* animTrans = it->GetAnimTransform();
            animTrans->Animate(it->GetIndex(), this);
        }
    }

    if (IsVisible() || !(option & ANIMATEOPT_NOANIMATEINVISIBLE))
    {
        u32 nbMaterial = GetMaterialNum();
        for (u32 idx = 0; idx < nbMaterial; ++idx)
        {
            Material* pMaterial = GetMaterial(idx);
            if (pMaterial)
            {
                pMaterial->Animate();
            }
        }
    }
}

} // namespace lyt
} // namespace nw
