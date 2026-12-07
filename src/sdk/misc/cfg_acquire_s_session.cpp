#include "ctr/svc.h"
#include "ctr/ipc.h"
#include "game/result.h"
#include "game/service_clients.h"
#include "game/stream_manager.h"
#include "game/service_protocol.h"

namespace {

struct CfgInitSScope {
    StreamMutex *mutex;
    CfgServiceState *state;
    explicit CfgInitSScope(StreamMutex *m) : mutex(m)
    {
        func_00192bd8(mutex);
        state = &data_00243774;
    }
    ~CfgInitSScope()
    {
        func_00195d74(mutex);
    }
};

} // namespace

static inline CtrHandle &cfg_session_ref(void)
{
    return data_00243054;
}

extern "C" Result func_00121610(void)
{
    CfgInitSScope scope(func_0018f734());
    if (scope.state->references == 0) {
        Result result = func_0012e7f8(&data_002438a8.handle, data_00220b64.name);
        if ((int)(result.value & 0x80000000u) >= 0) {
            CtrHandle &dst = cfg_session_ref();
            scope.state->active = 1;
            dst = data_002438a8.handle;
        } else if (result.value == 0xd92103fbu) {
            return result;
        }
    }
    ++scope.state->references;
    return Result(0);
}
