#include "ctr/ipc.h"
#include "game/service_protocol.h"
#include "game/sound_track.h"
#include "game/wave2_pure_c_decls.h"

CtrResult func_0018ef04(void)
{
    unsigned char active;
    unsigned char sleep_cam;
    CtrResult result = data_00243044.enabled;
    if (result) {
        result = func_00138370(&active);
        if (ctrIpcTransportFailure(result) < 0)
            return result;
        result = func_001382f8(&sleep_cam);
        if (ctrIpcTransportFailure(result) < 0)
            return result;
        data_00243044.identifier = active | sleep_cam;
        result = func_001383ac(0);
        if ((unsigned int)result == 0xc9405001u)
            result = func_00138334(0);
    }
    return result;
}
