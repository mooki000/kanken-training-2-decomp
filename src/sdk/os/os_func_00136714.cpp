#include "game/exclusive_access.h"
#include "game/stream_manager.h"

/* [INFERENCE] Same code as func_0012e560: atomically sets the lock word to 1.
 * No include/ prototype and no accepted caller declares it; the parameter type
 * is [INFERENCE] from that identical code. */
extern "C" void func_00136714(struct StreamCriticalSection *lock)
{
    atomic_assign(&lock->state, 1);
}
