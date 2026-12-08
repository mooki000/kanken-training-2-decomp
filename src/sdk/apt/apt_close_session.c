#include "game/apt_close_session_internal.h"

CtrResult func_0011516c(void)
{
    CtrResult result = CloseSession(&data_00243040.handle);
    CheckResult(result, (const void *)__current_pc());
    return result;
}
