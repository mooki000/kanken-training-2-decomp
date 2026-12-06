/* [INFERENCE] Stops a running WorkerThread, cancels the shared audio task
 * manager via func_001838ec(func_00185de4()), waits on the CTR thread handle
 * via svcWaitSynchronization1, closes the handle, resets lock.depth to -1,
 * and clears the running flag.
 * Qualifications (docs/rulings/2026-10-17-armcc-extensions.md):
 * - __svc declarations via shared include/ctr/svc.h (svcWaitSynchronization1,
 *   svcCloseHandle)
 * - __schedule_barrier() intrinsic preserving store ordering between lock.depth
 *   and running
 * - C89 register storage-class hint on zero. */
#include "ctr/svc.h"
#include "game/audio_tasks.h"
#include "game/waitable_handle.h"

void func_00185d74(struct WorkerThread *worker)
{
    /* ORIGINAL BUG: worker is not checked for null, and the CtrResult returned
     * by svcCloseHandle is discarded. Preserved verbatim for byte match. */
    if (!worker->running)
        return;
    worker->stop_requested = 1;
    func_001838ec(func_00185de4());
    {
        register unsigned char zero = 0;
        CtrResult result = svcWaitSynchronization1(worker->thread.handle, -1LL);
        switch ((unsigned)result >> 31) {
        case 0:
            break;
        default:
            func_0019dfbc(result);
            break;
        }
        worker->thread.waited = 1;
        func_0019df84(&worker->thread);
        if (worker->thread.handle != 0) {
            svcCloseHandle(worker->thread.handle);
            worker->thread.handle = zero;
        }
        worker->lock.depth = 0xffffffffu;
        __schedule_barrier();
        worker->running = zero;
    }
}
