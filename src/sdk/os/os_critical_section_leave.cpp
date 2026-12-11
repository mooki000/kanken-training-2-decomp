#include "game/exclusive_access.h"
#include "game/stream_manager.h"

/* Atomically replaces the counter by its negation and returns the new value.
 * OUTPUT-SHAPING: the free load/store wrappers in a `for (;;)` loop with a
 * named local; under this profile (-O2) an ExclusiveWord object stays in
 * memory (22 rows) and a do/while over the raw __strex status leaves 2 rows. */
static inline int negate_and_read_counter(unsigned *word)
{
    for (;;) {
        int value = -load_exclusive(word);
        if (store_exclusive(word, value))
            return value;
    }
}

/* [INFERENCE] Leaves the lock: the held (negative) count becomes positive
 * again; a result above 1 means waiters remain, and one of them is woken. */
extern "C" void func_00182280(struct StreamCriticalSection *lock)
{
    unsigned *word = &lock->state;
    int after = negate_and_read_counter(word);
    if (after > 1)
        arbitrate(word, 0, 1, 0);
}
