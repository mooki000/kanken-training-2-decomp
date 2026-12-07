#include "game/animation.h"
#include "game/screen_transition.h"
#include "game/task_runtime.h"

static __inline void stop_handle(struct PlaybackHandle *handle, int frames)
{
    if (handle->object != 0) {
        func_00183f24(handle->object, frames);
    }
}

void func_0017433c(int channel, int duration)
{
    struct RuntimePlaybackChannel *slot;
    int end;
    float rate;
    int frames;

    if (!bss_0029f540.active) {
        return;
    }
    rate = func_0017adb4();
    /* ORIGINAL BUG: caller-supplied channel values other than -1 are not
     * bounds-checked against bss_0029f540.channels[4]. */
    if (-1 != channel) {
        int next = 1 + channel;
        end = next;
    } else {
        channel = 0;
        end = 4;
    }
    slot = bss_0029f540.channels + channel;
    frames = (int)((float)duration / rate);
    for (; channel < end; ++channel, ++slot) {
        if (slot->resource != -1) {
            slot->resource = -1;
            stop_handle(slot->handle, frames);
        }
    }
}
