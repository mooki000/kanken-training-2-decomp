/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/lyt/lyt_Pane.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: select Pane::SetAnimationEnable; the self animation-link
 * update is written through a file-local inline helper (retail register
 * allocation, [INFERENCE] of the shipped revision); normalize relative
 * includes/encoding; algorithm unchanged. GNU GPL version 3; see LICENSE.txt.
 */
#include <preinclude.h>
// Filename: lyt_Pane.cpp
//
// Project: NintendoWare4Ctr

#include <nw/lyt/lyt_Pane.h>
#include <nw/lyt/lyt_Material.h>
#include <nw/lyt/lyt_Animation.h>

namespace nw {
namespace lyt {

static inline void EnableLink(AnimationLink* pLink, bool bEnable)
{
    if (pLink != NULL)
    {
        pLink->SetEnable(bEnable);
    }
}

void Pane::SetAnimationEnable(AnimTransform* pAnimTrans, bool enable, bool recursive)
{
    EnableLink(FindAnimationLinkSelf(pAnimTrans), enable);

    const u32 materialNum = GetMaterialNum();
    for (u32 i = 0; i < materialNum; ++i)
    {
        GetMaterial(i)->SetAnimationEnable(pAnimTrans, enable);
    }

    if (recursive)
    {
        for (PaneList::Iterator it = m_ChildList.GetBeginIter(); it != m_ChildList.GetEndIter(); ++it)
        {
            it->SetAnimationEnable(pAnimTrans, enable, recursive);
        }
    }
}

} // namespace lyt
} // namespace nw
