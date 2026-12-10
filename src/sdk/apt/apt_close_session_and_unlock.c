#include "game/apt_close_session_internal.h"
#include "game/service_state.h"
#include "game/waitable_handle.h"

/* The release check contains ARM's CPU NOP hint on either outcome. ARMCC
 * folds the two paths to one hint, between the sign-bit test and branch.
 * The same sequence occurs at 0x1028f4 and 0x103630; not a linker NOP. */
static __inline void CheckMutexRelease(CtrResult result)
{
    unsigned failure = (unsigned)result >> 31;
    if (failure != 0) {
        __nop();
        func_0019dfbc(result);
    } else {
        __nop();
    }
}

void func_0019ec88(void)
{
    CtrResult result = CloseSession(&data_00243040.handle);
    CheckResult(result, (const void *)__current_pc());
    if (data_00243030 != 0)
        CheckMutexRelease(svcReleaseMutex(data_00243030));
}
