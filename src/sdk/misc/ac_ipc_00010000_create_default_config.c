#include "ctr/ipc.h"
#include "game/service_state.h"
#include "game/sound_controller.h"

unsigned func_001362f0(struct X03PendingCommand *command)
{
    unsigned int *cmd = ctrIpcCommandBuffer();
    CtrIpcWideValue *sb;
    unsigned long long saved;
    unsigned int *sbp;
    CtrResult result;
    int failure;

    cmd[0] = ctrIpcHeader(1u, 0u, 0u);
    sb = (CtrIpcWideValue *)ctrIpcStaticBufferWords();
    {
        unsigned int h = ctrIpcStaticBufferDescriptor(0x200u, 0u);
        saved = sb->value;
        __schedule_barrier();
        sbp = sb->words;
        sbp[1] = (unsigned int)command;
        sbp[0] = h;
    }
    result = svcSendSyncRequest(data_00242ff8);
    failure = ctrIpcTransportFailure(result);
    __schedule_barrier();
    sb->value = saved;
    if (failure >= 0)
        result = (CtrResult)cmd[1];
    return (unsigned)result;
}
