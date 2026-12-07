#include "game/task_runtime.h"
#include "game/screen.h"
#include "game/sound_task.h"
#include "game/thread_start.h"

/* [INFERENCE] AudioManager_StartLoaderThread: clears the 64-entry tag stack,
 * the worker flags and the 48-entry load queue, initializes the loader
 * SignalState, starts AudioManager_LoaderThread (func_0010a704) with that
 * signal at priority 17, sleeps 1 ms and marks the loader ready. */
extern "C" void func_00103674(void)
{
    bss_0029f540.tag_count = 0;
    func_0019cecc(bss_0029f540.tags, sizeof bss_0029f540.tags);
    bss_0029f540.worker0_pending = 0;
    bss_0029f540.worker0_ready = 0;
    bss_0029f540.worker0_exiting = 0;
    bss_0029f540.init_pending = 0;
    bss_0029f540.init_ready = 0;
    bss_0029f540.init_exiting = 0;
    bss_0029f540.pending = 0;
    bss_0029f540.ready = 0;
    bss_0029f540.exiting = 0;
    func_0019cecc(bss_0029f540.values, sizeof bss_0029f540.values);
    bss_0029f540.write_index = 0;
    bss_0029f540.read_index = 0;
    bss_0029f540.release_marker = -1;
    func_0019df28(&bss_0029f540.signal, 0);
    thread_start_or_fatal(&bss_0029f540.loader_thread, func_0010a704, &bss_0029f540.signal,
                          bss_0029f540.loader_stack, 17);
    func_0011ef54(1000000LL);
    bss_0029f540.ready = 1;
    bss_0029f540.pending = 0;
    bss_0029f540.exiting = 0;
}
