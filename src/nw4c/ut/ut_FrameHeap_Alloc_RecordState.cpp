/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/ut/ut_FrameHeap.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-10: select FrameHeap::Alloc (upstream line 45), the two private members it
 * and RecordState expand, AllocFromHead (line 70) and AllocFromTail (line 87), defined with the
 * `inline` keyword (see the comment there), and FrameHeap::RecordState (line 140), in upstream
 * order; LockHeap()/UnlockHeap() are the two externalized release-mode hooks of the accepted
 * FreeByState unit (src/models/func_0013f06c); algorithm and statements otherwise unchanged.
 * [INFERENCE] The hooks stand for empty release-mode lock/unlock calls that armlink inlined
 * and removed; their historical identity and address are not proved (see that unit).
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#define NW_RELEASE
#include <nw/ut/ut_FrameHeap.h>
#include <nw/ut/ut_Inlines.h>
#include <new>

#include "game/region_heap.h"

namespace nw {
namespace ut {

void* FrameHeap::Alloc(u32 size, int alignment)
{
    void* memory = NULL;

    if (size == 0)
    {
        size = 1;
    }
    /* ORIGINAL BUG: a size above 0xfffffffc rounds up to 0 here, so the request
     * succeeds with a zero-byte block whenever the heap has its aligned head at
     * or below its tail (head path) or its rounded tail at or above its head
     * (tail path). [INFERENCE] The program's callers are not expected to request
     * such sizes. */
    size = RoundUp( size, MIN_ALIGNMENT );

    frame_heap_release_lock(this);

    if (alignment >= 0)
    {
        memory = this->AllocFromHead(size, alignment);
    }
    else{
        memory = this->AllocFromTail(size, -alignment);
    }

    frame_heap_release_unlock(this);

    return memory;
}

/* Qualification (link-shaping, not code-shaping): the two private members carry the `inline`
 * keyword; upstream defines them at these places without it. Compiled as the upstream text,
 * Alloc and RecordState are byte-identical to this unit (both expand the two members either
 * way), but the object also defines AllocFromHead and AllocFromTail out of line; the image holds
 * no copy of either ([INFERENCE] armlink removed the unreferenced sections), the selected linker
 * model has no rule for that, and the in-place link refuses the unbound definition
 * (`unresolved symbol '_ZN2nw2ut9FrameHeap13AllocFromHeadEji'`). With `inline` no out-of-line
 * copy is emitted. Upstream order is kept (Alloc, AllocFromHead, AllocFromTail, RecordState). */
inline void* FrameHeap::AllocFromHead(u32 size, int alignment)
{
    /* ORIGINAL BUG: neither step is checked for wrap-around. An alignment of 0
     * makes RoundUp return 0, so newBlock is NULL and endAddress is `size`: for a
     * size not above the tail address the test below passes, FillAllocMemory gets
     * the length size - m_HeadAllocator (wrapped when size is below the head),
     * m_HeadAllocator moves to the absolute address `size`, and NULL is returned
     * as if the heap were full. A size that carries newBlock + size past
     * 0xffffffff passes the test whenever the wrapped end address is not above
     * the tail: the block is returned and m_HeadAllocator moves to that wrapped
     * address, below the block. [INFERENCE] The program's callers are not
     * expected to pass such sizes or a zero alignment (RecordState passes 16 and
     * MIN_ALIGNMENT). */
    void* newBlock = RoundUp(m_HeadAllocator, (u32)alignment);
    void* endAddress = AddOffsetToPtr(newBlock, size);

    if (GetIntPtr(endAddress) > GetIntPtr(this->m_TailAllocator))
    {
        return NULL;
    }

    FillAllocMemory(m_HeadAllocator,(u32)GetOffsetFromPtr(this->m_HeadAllocator, endAddress));

    m_HeadAllocator = endAddress;

    return newBlock;
}

inline void* FrameHeap::AllocFromTail( u32 size, int alignment )
{
    /* ORIGINAL BUG: m_TailAllocator - size is not checked for wrap-around. A size
     * above the tail address wraps to a high address that passes the test below:
     * FillAllocMemory gets the wrapped length, m_TailAllocator moves above the
     * heap and that address is returned as the block. [INFERENCE] The program's
     * callers are not expected to request such sizes. */
    void* newBlock = RoundDown(AddOffsetToPtr(this->m_TailAllocator, -static_cast<s32>(size) ), static_cast<u32>(alignment));

    if (GetIntPtr(newBlock) < GetIntPtr(m_HeadAllocator))
    {
        return NULL;
    }

    FillAllocMemory(newBlock,(u32)GetOffsetFromPtr(newBlock, m_TailAllocator));

    m_TailAllocator = newBlock;

    return newBlock;
}

bool FrameHeap::RecordState(u32 tagName)
{
    bool retVal;

    frame_heap_release_lock(this);

    {
        void* oldHeadAllocator = m_HeadAllocator;
        void* stateHeap = AllocFromHead(sizeof(HeapState), MIN_ALIGNMENT);

        if (stateHeap == NULL)
        {
            retVal = false;
        }
        else
        {
            HeapState* pState = new(stateHeap) HeapState;
            if (pState == NULL)
            {
                retVal = false;
            }
            else
            {
                pState->tagName         = tagName;
                pState->headAllocator   = oldHeadAllocator;
                pState->tailAllocator   = m_TailAllocator;
                pState->pPrevState      = m_pState;

                m_pState = pState;
                retVal = true;
            }
        }
    }

    frame_heap_release_unlock(this);

    return retVal;
}

}
}
