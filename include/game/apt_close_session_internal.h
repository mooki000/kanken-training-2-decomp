#ifndef SDK_APT_CLOSE_SESSION_INTERNAL_H
#define SDK_APT_CLOSE_SESSION_INTERNAL_H

#include "ctr/ipc.h"
#include "game/applet.h"

extern const CtrHandle data_0021c5cc;

static __forceinline CtrResult CloseSession(CtrHandle *session)
{
    CtrResult result;
    if (*session == 0)
        return (CtrResult)0xe0a0cff8u;
    result = svcCloseHandle(*session);
    *session = data_0021c5cc;
    return result;
}

static __forceinline void CheckResult(CtrResult result, const void *location)
{
    unsigned int failure = (unsigned int)result >> 31;
    if (failure != 0)
        func_00192afc(result, location);
}

#endif
