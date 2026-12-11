#include "game/audio_voice.h"
#include "game/exclusive_access.h"
#include "game/stream_manager.h"

/* Moves the counter one step toward zero from either side. */
struct StepUpdater {
    bool operator()(int &x)
    {
        if (x >= 0)
            --x;
        else
            ++x;
        return true;
    }
};

/* [INFERENCE] Releases one count; when the word then reads -1 every waiter is
 * woken (count -1).
 * OUTPUT-SHAPING: the ExclusiveWord is built in the atomic_update call; with a
 * named local the store status moves to r3 (2 rows). */
extern "C" void func_00145da8(struct StreamCriticalSection *critical)
{
    StepUpdater updater;
    atomic_update(ExclusiveWord(&critical->state), updater);
    if ((int)critical->state == -1)
        arbitrate(&critical->state, 0, -1, ArbitrationTimeout(0));
}
