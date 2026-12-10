#include "game/font_resource.h"
#include "game/runtime.h"

/* [INFERENCE] This allocation path always selects the first VRAM bank. */
void *func_001177a0(struct VramAllocator *allocator, unsigned size, unsigned alignment)
{
    int slot;
    /* Output-shaping: one bank local feeds both the allocation and the node lookup; a literal
     * 0 in its place changes scheduling (mismatch at +0xd under game and middleware). */
    unsigned bank = 0;
    if (func_0018d280(allocator, size, alignment, bank, &slot, 1) && slot > 0) {
        struct VramNode *nodes = allocator->nodes[bank];
        return nodes[slot].address;
    }
    func_0019f568();
    return 0;
}
