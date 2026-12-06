#include "game/task_runtime.h"
#include "game/training_screen.h"

int func_00172994(int channel)
{
    const struct RuntimePlaybackChannel *slot;
    if (!bss_0029f540.active)
        return 0;
    slot = bss_0029f540.channels + channel;
    return slot->resource;
}
