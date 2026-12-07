#include "game/memory_arena.h"

namespace {
/* [INFERENCE] Scoped arena lock: locks through the constructor argument and
 * unlocks the stored mutex on scope exit. */
struct ScopedLock {
    StreamMutex *m;
    explicit ScopedLock(StreamMutex *mutex) { m = mutex; func_00192bd8(mutex); }
    ~ScopedLock() { func_00195d74(m); }
};
}

/* [INFERENCE] Unlinks a mapped block from the arena's circular block list and
 * clears the record (the map/unmap paths share the record). */
extern "C" void func_0014ae4c(struct MemoryArena *arena, struct MappedMemoryBlock *block)
{
    ScopedLock lock(&arena->mutex);
    if (block->next == block) {
        arena->current = 0;
    } else {
        if (arena->current == block)
            arena->current = arena->current->previous;
        block->previous->next = block->next;
        block->next->previous = block->previous;
    }
    block->previous = 0;
    block->next = 0;
    block->address = 0;
    block->size = 0;
}
