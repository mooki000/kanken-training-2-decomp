/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/lyt/lyt_Layout.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: select Layout::CreateAnimTransform(const AnimResource&, ResourceAccessor*)
 * only; algorithm unchanged.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/lyt/lyt_Layout.h>
#include <nw/lyt/lyt_ResourceAccessor.h>

namespace nw {
namespace lyt {

AnimTransform*
Layout::CreateAnimTransform(
    const AnimResource& animRes,
    ResourceAccessor* pResAcsr
)
{
    const res::AnimationBlock *const pRes = animRes.GetResourceBlock();
    if (! pRes)
    {
        return NULL;
    }

    AnimTransform *const pAnimTrans = CreateAnimTransform();
    if (pAnimTrans)
    {
        pAnimTrans->SetResource(pRes, pResAcsr);
    }

    return pAnimTrans;
}

}
}
