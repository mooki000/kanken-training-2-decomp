/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/lyt/lyt_Material.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-08: select Material::SetAnimationEnable(AnimTransform*, bool); algorithm
 * unchanged.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/lyt/lyt_Material.h>
#include <nw/lyt/lyt_Animation.h>

namespace nw {
namespace lyt {

void Material::SetAnimationEnable(AnimTransform* pAnimTrans,bool bEnable)
{
    if (AnimationLink* pAnimLink= this->FindAnimationLink(pAnimTrans))
    {
        pAnimLink->SetEnable(bEnable);
    }
}

}
}
