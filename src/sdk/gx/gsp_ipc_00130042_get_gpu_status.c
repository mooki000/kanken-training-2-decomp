#include "ctr/ipc.h"
CtrResult func_00137c84(const CtrHandle *session, unsigned int arg1,
                        unsigned int arg2, unsigned int *out_word4,
                        unsigned int *out_word2)
{
    unsigned int *out2 = out_word2;
    unsigned int *out4 = out_word4;
    unsigned int *cmd = ctrIpcCommandBuffer();
    CtrResult result;
    int failure;

    cmd[0] = ctrIpcHeader(0x13u, 1u, 2u);
    cmd[1] = arg2;
    cmd[2] = 0;
    cmd[3] = arg1;
    result = svcSendSyncRequest(*session);
    failure = ctrIpcTransportFailure(result);
    if (failure < 0)
        return result;
    *out2 = cmd[2];
    *out4 = cmd[4];
    return (CtrResult)cmd[1];
}
