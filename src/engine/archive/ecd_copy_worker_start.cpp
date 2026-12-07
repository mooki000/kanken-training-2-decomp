#include "game/runtime.h"
#include "game/sound_task.h"
#include "game/thread_start.h"

/* [INFERENCE] EcdCopyWorker_Start: resets the 256-slot ECD copy ring and the
 * decode-buffer state, initializes the worker SignalState, starts
 * EcdCopyWorker_ThreadMain (func_0010aa28) with that signal at priority 18,
 * sleeps 1 ms and marks the worker started. */
extern "C" void func_00104e9c(void)
{
    int i;
    bss_002d4270.write = 0;
    bss_002d4270.read = 0;
    for (i = 0; i < 256; ++i) {
        bss_002d4270.requests[i].destination = 0;
        bss_002d4270.requests[i].source = 0;
        bss_002d4270.requests[i].count = 0;
    }
    bss_002d4270.buffer = 0;
    bss_002d4270.count = 0;
    bss_002d4270.owned = 0;
    func_0019df28(&bss_002d4270.signal, 0);
    thread_start_or_fatal(&bss_002d4270.thread, func_0010aa28, &bss_002d4270.signal,
                          bss_002d4270.stack + sizeof bss_002d4270.stack, 18);
    func_0011ef54(1000000LL);
    bss_002d4270.state = 1;
    bss_002d4270.active = 0;
    bss_002d4270.stop = 0;
}
