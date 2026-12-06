#include "ctr/ipc.h"
#include "game/audio_dsp.h"
#include "game/result.h"
#include "game/service_runtime.h"

extern "C" unsigned func_00183034(void *buffer, unsigned int size)
{
    Result result(0xc8a0a7f8u);
    const CtrHandle *session = data_00242afc.session;
    if (session)
        return func_00142604(session, data_0021abd0.reserved, buffer, size);
    return result.value;
}
