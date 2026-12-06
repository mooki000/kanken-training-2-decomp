#include "ctr/svc.h"
#include "ctr/ipc.h"
#include "game/result.h"
#include "game/stream_manager.h"
#include "game/service_clients.h"
#include "game/service_protocol.h"

struct CfgInitIScope {
    StreamMutex *mutex;
    int *references;
    explicit CfgInitIScope(StreamMutex *m) : mutex(m)
    {
        func_00192bd8(mutex);
        references = &data_00243770;
    }
    ~CfgInitIScope()
    {
        func_00195d74(mutex);
    }
};

extern "C" Result func_001216b8(void)
{
    CfgInitIScope scope(func_0018f734());
    if (*scope.references == 0) {
        Result result = func_0012e7f8(&data_002438a4, (const char *)data_00220b5c[1]);
        if ((int)(result.value & 0x80000000u) >= 0) {
            CtrHandle handle = data_002438a4;
            data_002438a8.handle = handle;
            data_00243054 = handle;
        } else if (result.value == 0xd92103fbu) {
            return result;
        }
    }
    ++*scope.references;
    return Result(0);
}
