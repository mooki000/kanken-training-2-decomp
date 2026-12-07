#include "game/memory_arena.h"

/* [INFERENCE] The caller forwards the block, backing address, byte size and
 * access flags; this wrapper supplies the final permission value. */
int func_00146664(struct MappedMemoryBlock *block, void *address,
                  unsigned size, unsigned access)
{
    return func_00147f68(block, address, size, access, 3);
}
