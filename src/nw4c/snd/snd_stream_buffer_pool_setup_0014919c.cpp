/* SPDX-License-Identifier: GPL-3.0-only
 * Uses NintendoWare4Ctr public header nw/ut/ut_LinkList.h at pinned commit
 * 15ddb5632db5a6f0d2f46e3827fc78df468684bd (see src/nw4c/LICENSE.txt and THIRD_PARTY.md).
 * Clean-room implementation of func_0014919c using inline LinkList iteration.
 */
#define NW_RELEASE 1
#include <stdint.h>
#include "nw/ut/ut_LinkList.h"

/* [INFERENCE] Stream buffer block slice (buffer + size at +0x00/+0x04, link at +0x0c)
 * and three-list buffer pool (+0x34, +0x80, +0xcc, stride at +0x10c).
 * Uses only inline nw::ut::LinkList iteration (zero external LinkListImpl calls). */
struct BufferRegion_0014919c {
    void *buffer;
    unsigned int size;
};

struct BufferBlock_0014919c {
    BufferRegion_0014919c region;
    unsigned int reserved08;
    nw::ut::LinkListNode link;
};

typedef nw::ut::LinkList<BufferBlock_0014919c, 0x0c> BlockList_0014919c;

struct BufferPool_0014919c {
    unsigned char pad00[0x34];
    BlockList_0014919c listA;
    unsigned char pad40[0x40];
    BlockList_0014919c listB;
    unsigned char pad8c[0x40];
    BlockList_0014919c listC;
    unsigned char padD8[0x34];
    unsigned int blockSize;
};

extern "C" bool func_0014919c(BufferPool_0014919c *pool,
                              unsigned char *const *start_ptr,
                              unsigned char *end_ptr,
                              unsigned int block_size)
{
    /* ORIGINAL BUG: pool and start_ptr are not null-checked; (block_size + 3u)
     * wraps unsigned if block_size > 0xfffffffcu; and the end-of-range test
     * treats (ptr - end_ptr) as a signed difference after already mutating
     * every block descriptor in all three lists. [INFERENCE] If end_ptr marks
     * the end of the backing array and the block descriptors request more space
     * than available, ptr += stride can also advance beyond one-past-the-end of
     * the array before the final bounds check, limiting standard-C++ failure-
     * path pointer-arithmetic semantics. */
    unsigned char *ptr = *start_ptr;
    if ((static_cast<unsigned int>((uintptr_t)ptr) & 0x1fu) != 0)
        return false;
    unsigned int stride = (block_size + 3u) & ~3u;
    {
        BlockList_0014919c *list = &pool->listB;
        for (BlockList_0014919c::Iterator it = list->GetBeginIter(); it != list->GetEndIter(); ++it) {
            /* [INFERENCE] register hint preserves r4/r6 assignment for the 2-word slice store. */
            register BufferBlock_0014919c *blk = &*it;
            BufferRegion_0014919c reg = { ptr, stride };
            blk->region = reg;
            ptr += stride;
        }
    }
    {
        BlockList_0014919c *list = &pool->listA;
        for (BlockList_0014919c::Iterator it = list->GetBeginIter(); it != list->GetEndIter(); ++it) {
            /* [INFERENCE] register hint preserves r4/r6 assignment for the 2-word slice store. */
            register BufferBlock_0014919c *blk = &*it;
            BufferRegion_0014919c reg = { ptr, stride };
            blk->region = reg;
            ptr += stride;
        }
    }
    {
        BlockList_0014919c *list = &pool->listC;
        for (BlockList_0014919c::Iterator it = list->GetBeginIter(); it != list->GetEndIter(); ++it) {
            /* [INFERENCE] register hint preserves r4/r6 assignment for the 2-word slice store. */
            register BufferBlock_0014919c *blk = &*it;
            BufferRegion_0014919c reg = { ptr, stride };
            blk->region = reg;
            ptr += stride;
        }
    }
    pool->blockSize = stride;
    return (intptr_t)((uintptr_t)ptr - (uintptr_t)end_ptr) <= 0;
}
