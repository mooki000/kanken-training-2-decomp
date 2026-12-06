/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/lyt/lyt_Layout.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/lyt/lyt_Layout.h>

namespace nw {
namespace lyt {

inline void* Layout::AllocMemory(u32 size, u8 alignment)
{
    os::IAllocator* pAlloc = s_pAllocator;
    return pAlloc->Alloc(size, alignment);
}

AnimTransform* Layout::CreateAnimTransform()
{
    void* pMem = AllocMemory(sizeof(AnimTransformBasic));
    AnimTransformBasic* pAnimTrans = (pMem != NULL) ? new (pMem) AnimTransformBasic() : NULL;
    if (pAnimTrans != NULL)
    {
        m_AnimTransList.PushBack(pAnimTrans);
    }
    return pAnimTrans;
}

} // namespace lyt
} // namespace nw
