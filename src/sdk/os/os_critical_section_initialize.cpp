#include "game/exclusive_access.h"
#include "game/sound_controller.h"
#include "game/stream_manager.h"

/* Resets the lock counter to 1: free, no waiters. Same code as func_00136714. */
extern "C" void func_0012e560(struct StreamCriticalSection *critical)
{
    atomic_assign(&critical->state, 1);
}
