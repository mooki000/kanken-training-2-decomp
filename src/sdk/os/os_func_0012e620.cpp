#include "game/exclusive_access.h"
#include "game/service_runtime.h"
#include "game/stream_manager.h"

/* [INFERENCE] Atomically clears the lock word. */
extern "C" void func_0012e620(struct StreamCriticalSection *lock)
{
    atomic_assign(&lock->state, 0);
}
