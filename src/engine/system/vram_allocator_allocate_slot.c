#include <stdint.h>
#include "game/font_resource.h"

/* [INFERENCE] VramAllocator_AllocateSlot: searches the sorted allocation list
 * of VRAM bank 0 or 1 for a free gap of `size` bytes aligned to `alignment`,
 * optionally inserting a new VramNode when `commit` is non-zero. */
int func_0018d280(struct VramAllocator *allocator, unsigned size,
                  unsigned alignment, unsigned bank, int *slot, int commit)
{
    unsigned char *addr;
    unsigned bank_size;
    unsigned char *end;
    struct VramNode *nodes;
    unsigned *count_ptr;
    struct VramNode *prev;
    struct VramNode *curr;
    unsigned i;

    if (bank == 0) {
        addr = allocator->begin[0];
        bank_size = allocator->size[0];
        nodes = allocator->nodes[0];
        count_ptr = &allocator->count[0];
    } else if (bank == 1) {
        addr = allocator->begin[1];
        bank_size = allocator->size[1];
        count_ptr = &allocator->count[1];
        nodes = allocator->nodes[1];
    } else {
        *slot = -1;
        return 0;
    }

    end = addr + bank_size;
    prev = nodes;
    curr = nodes->next;
    /* ORIGINAL BUG: `(unsigned)(curr->address - addr) < size` subtracts `addr`
     * from `curr->address` after alignment can advance `addr` past `curr->address`;
     * the negative difference wraps to a large unsigned value, ending the loop
     * early and inserting an unsorted node that overlaps an existing allocation
     * (e.g. requests (3,1), (3,8), (1,16), (10,1) on one 16-byte-aligned bank).
     * [INFERENCE] Whether gameplay ever triggers this sequence is unproved. */
    while (curr != 0 && addr + size <= end &&
           (unsigned)(curr->address - addr) < size) {
        prev = curr;
        curr = curr->next;
        addr = prev->address + prev->size;
        addr = (unsigned char *)(((uintptr_t)addr + (uintptr_t)(alignment - 1)) & ~(uintptr_t)(alignment - 1));
    }

    if (addr + size > end) {
        *slot = -2;
        return 0;
    }

    if (*count_ptr == 65) {
        *slot = -3;
        return 0;
    }

    for (i = 1; i < 65; ++i) {
        if (nodes[i].address == 0) {
            *slot = (int)i;
            if (commit != 0) {
                nodes[i].address = addr;
                nodes[i].size = size;
                nodes[i].next = curr;
                prev->next = &nodes[i];
                (*count_ptr)++;
            }
            return 1;
        }
    }

    *slot = -4;
    return 0;
}
