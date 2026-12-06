#include "game/service_state.h"
#include "game/synchronization.h"
#include "ctr/svc.h"

/* [INFERENCE] ArchiveQueue_ThreadMain: worker-thread entry matching the
 * ThreadStartContext.entry callback contract void(void *, void *). Waits on
 * the queue SignalState*, drains Archive_ProcessQueue until idle, and exits
 * when WorkQueue.stop (+0x0c) becomes nonzero. The second parameter matches
 * the thread-trampoline callback signature ([INFERENCE], unread in body).
 * The two __nop() words after svcSleepThread follow the documented
 * qualification in archive_queue_wait_idle.c. */

void func_00110f1c(void *argument, void *context)
{
    (void)context;
    for (;;) {
        func_00195d94((struct SignalState *)argument);
        if (bss_004990d0.stop != 0)
            return;
        while (func_001900ac()) {
            {
                unsigned int low = 0;
                int high = 0;
                svcSleepThread(low, high);
            }
            __nop();
            __nop();
        }
        bss_004990d0.active = 0;
    }
}
