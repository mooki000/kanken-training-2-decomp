#include "game/runtime.h"
#include "game/service_lock.h"
#include "game/service_protocol.h"
#include "game/service_runtime.h"
#include "game/service_state.h"

struct DspTimeSpan { long long nanoseconds; };
static struct DspTimeSpan dsp_milliseconds(int milliseconds)
{
    struct DspTimeSpan value;
    value.nanoseconds = (long long)milliseconds * 1000000;
    return value;
}

CtrResult func_00185050(const void *buffer, unsigned int size,
                        unsigned short prog_mask, unsigned short data_mask)
{
    struct ResourceServiceState *state = &data_00242afc;
    CtrResult result;
    if (state->session == 0 || state->published != 0)
        return 0xc8a0a7fc;
    while (!func_00186424(&data_00242b0c))
        func_0011ef54(dsp_milliseconds(1).nanoseconds);
    result = func_0013e770(state->session, (void *)buffer, size,
                           prog_mask, data_mask,
                           (unsigned char *)&data_00242afc.published);
    func_001863b0(&data_00242b0c);
    return result;
}
