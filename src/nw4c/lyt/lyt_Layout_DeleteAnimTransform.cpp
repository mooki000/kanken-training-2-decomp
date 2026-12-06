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

inline void Layout::FreeMemory(void* mem)
{
    os::IAllocator* pAlloc = s_pAllocator;
    pAlloc->Free(mem);
}

void Layout::DeleteAnimTransform(AnimTransform* pAnimTransform)
{
    m_AnimTransList.Erase(pAnimTransform);
    DeleteObj(pAnimTransform);
}

} // namespace lyt
} // namespace nw
