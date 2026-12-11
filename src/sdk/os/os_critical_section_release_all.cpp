#include "game/exclusive_access.h"
#include "game/service_lock.h"
#include "game/stream_manager.h"

/* Atomically replaces the counter by its negation.
 * OUTPUT-SHAPING: the negated value is passed straight to the store; holding
 * it in a named local (as func_00182280 must, to test it) puts it in r2
 * instead of r3 (3 rows). */
static inline void negate_counter(unsigned *word)
{
    while (!store_exclusive(word, -load_exclusive(word))) {
    }
}

/* [INFERENCE] Releases the lock word like func_00182280, but wakes every
 * waiter (count -1) and does so whether or not any is counted. */
extern "C" void func_001863b0(struct StreamCriticalSection *lock)
{
    unsigned *word = &lock->state;
    negate_counter(word);
    arbitrate(word, 0, -1, 0);
}
