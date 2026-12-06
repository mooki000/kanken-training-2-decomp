/* SPDX-License-Identifier: GPL-3.0-only
 * Adapted from ctrdecomp/NintendoWare4Ctr sources/libraries/lyt/lyt_Layout.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-06: isolated Layout::CreateAnimTransform(const AnimResource&, ResourceAccessor*)
 * definition using public headers.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/lyt/lyt_Layout.h>
#include <nw/lyt/lyt_ResourceAccessor.h>

namespace nw {
namespace lyt {

AnimTransform* Layout::CreateAnimTransform(const AnimResource& animRes, ResourceAccessor* pResAcsr)
{
    const res::AnimationBlock* pRes = animRes.GetResourceBlock();
    if (pRes == NULL)
    {
        return NULL;
    }
    AnimTransform* pAnimTrans = CreateAnimTransform();
    if (pAnimTrans != NULL)
    {
        pAnimTrans->SetResource(pRes, pResAcsr);
    }
    return pAnimTrans;
}

} // namespace lyt
} // namespace nw
