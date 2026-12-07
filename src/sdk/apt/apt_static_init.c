#include "ctr/svc.h"
#include "game/reset_reference.h"
#include "game/synchronization.h"
#include "game/wave2_pure_c_decls.h"

struct KernelHandleOwner {
    CtrHandle handle;
};

struct AptThreadStateInit {
    CtrHandle handle;
    unsigned char stopped;
};

extern int __aeabi_atexit(void *object, void (*dtor)(void *), void *dso);
extern void _ZN11OwnedHandleD1Ev(void *object);
extern struct KernelHandleOwner bss_004b35b8[3];
extern struct AptThreadStateInit data_00243014;
extern char __dso_handle;

void func_00214d18(void)
{
    __aeabi_vec_ctor_nocookie_nodtor(bss_004b35b8, func_001c5260, 4, 3);
    /* [INFERENCE] callee identity: __aeabi_atexit (0x00164ebc) is inlined to nop by armlink. */
    __aeabi_atexit(0, func_00156dcc, &__dso_handle);
    data_00243014.handle = 0;
    data_00243014.stopped = 1;
    /* [INFERENCE] callee identity: __aeabi_atexit (0x00164ebc) is inlined to nop by armlink. */
    __aeabi_atexit(&data_00243014, _ZN11OwnedHandleD1Ev, &__dso_handle);
    data_0024301c.state = 0;
    data_0024301c.critical.state = 0;
    /* ARMCC extension (docs/rulings/2026-10-17-armcc-extensions.md): __schedule_barrier. */
    __schedule_barrier();
    /* [INFERENCE] callee identity: __aeabi_atexit (0x00164ebc) is inlined to nop by armlink. */
    __aeabi_atexit(&data_0024301c, func_001c5198, &__dso_handle);
}
