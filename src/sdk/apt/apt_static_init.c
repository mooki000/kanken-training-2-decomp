#include <stddef.h>
#include "ctr/svc.h"
#include "game/functions.h"
#include "game/reset_reference.h"
#include "game/synchronization.h"
#include "game/waitable_handle.h"
#include "game/wave2_pure_c_decls.h"

struct KernelHandleOwner {
    CtrHandle handle;
};

extern struct KernelHandleOwner bss_004b35b8[3];
/* [INFERENCE] APT worker thread object: a not-yet-started handle marked as
 * already waited, so its destructor func_001c52bc skips the join. */
extern struct WaitableHandle data_00243014;

/* [INFERENCE] APT static initializer: constructs the three APT kernel-handle
 * owners, the APT thread object and the sleep signal, registering one exit
 * destructor for each (__aeabi_atexit at 0x00164ebc, with __dso_handle at the
 * image base func_00100000). */
void func_00214d18(void)
{
    __aeabi_vec_ctor_nocookie_nodtor(bss_004b35b8, func_001c5260,
                                     sizeof(struct KernelHandleOwner), 3);
    /* The return-only registration call is inlined to a NOP by armlink. */
    func_00164ebc(0, func_00156dcc, func_00100000);
    data_00243014.handle = 0;
    data_00243014.waited = 1;
    register_waitable_handle_cleanup(&data_00243014, func_001c52bc, func_00100000);
    data_0024301c.state = 0;
    data_0024301c.critical.state = 0;
    /* ARMCC extension (docs/rulings/2026-10-17-armcc-extensions.md):
     * __schedule_barrier() keeps the signal's construction stores ahead of the
     * final registration's argument loads, as in the original. */
    __schedule_barrier();
    func_00164ebc(&data_0024301c, func_001c5198, func_00100000);
}
