#include "game/task_runtime.h"
#include "game/training_screen.h"

int func_00172994(int channel)
{
    const struct RuntimePlaybackChannel *slot;
    if (!bss_0029f540.active)
        return 0;
    /* ORIGINAL BUG: signed channel is not bounds-checked against channels[4]
     * ([INFERENCE] gameplay reachability of out-of-range channel values is unproved). */
    slot = bss_0029f540.channels + channel;
    return slot->resource;
}
