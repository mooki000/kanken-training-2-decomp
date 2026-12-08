/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/lyt/lyt_Layout.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-08: select Layout::DeleteAnimTransform(AnimTransform*). Retail inlines
 * Layout::FreeMemory (same upstream TU; its out-of-line copy is named at 0x00191aec), so
 * DeleteObj<T> and FreeMemory are restated as file-local helpers. DeleteObj keeps the upstream
 * body; upstream FreeMemory is `s_pAllocator->Free(mem)`, which a namespace-scope helper cannot
 * name (protected static), so it reads the same pointer through the public inline accessor
 * Layout::GetAllocator() (lyt_Layout.h). An inline member FreeMemory schedules one move
 * differently (+0x30), and a non-inline member would emit a second FreeMemory. Algorithm unchanged.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/lyt/lyt_Layout.h>
#include <nw/lyt/lyt_Animation.h>

namespace nw {
namespace lyt {
namespace {

void FreeMemory(void* mem)
{
    Layout::GetAllocator()->Free(mem);
}

template<typename T>
inline void DeleteObj(T* pObj)
{
    if (pObj)
    {
        pObj->~T();
        FreeMemory(pObj);
    }
}

}

void Layout::DeleteAnimTransform(AnimTransform *pAnimTransform)
{
    this->GetAnimTransformList().erase(pAnimTransform);
    lyt::DeleteObj(pAnimTransform);
}

}
}
