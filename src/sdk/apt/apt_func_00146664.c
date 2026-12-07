#include "game/memory_arena.h"

/* [INFERENCE] The caller forwards the block, the shared-memory block handle,
 * the byte size and the other-process permission; this wrapper supplies the
 * own-process permission. */
int func_00146664(struct MappedMemoryBlock *block, CtrHandle handle, unsigned size,
                  CtrMemoryPermission other_permission)
{
    return func_00147f68(block, handle, size, other_permission, 3);
}
