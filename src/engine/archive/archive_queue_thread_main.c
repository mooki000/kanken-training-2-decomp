#include "game/service_state.h"
#include "game/synchronization.h"
#include "ctr/svc.h"

/* [INFERENCE] ArchiveQueue_ThreadMain: worker-thread entry for the archive work
 * queue. Waits on the queue signal, drains Archive_ProcessQueue until idle, and
 * exits when WorkQueue.stop (+0x0c) becomes nonzero. The two __nop() words after
 * svcSleepThread follow the documented qualification in archive_queue_wait_idle.c. */

void func_00110f1c(struct SignalState *argument, void *context)
{
    for (;;) {
        func_00195d94(argument);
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
