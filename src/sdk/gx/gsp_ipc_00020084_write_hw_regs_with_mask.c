#include "ctr/ipc.h"
#include "game/graphics_state.h"
#include "game/wave2_pure_c_decls.h"

int func_0012fad8(struct GraphicsMutex *mutex, unsigned register_address,
                  const void *source, const void *mask, unsigned size)
{
    /* ARMCC extensions (docs/rulings/2026-10-17-armcc-extensions.md):
     * CP15 TLS read via ctrIpcCommandBuffer(), __schedule_barrier(), and __svc(0x32) via svcSendSyncRequest(). */
    unsigned int *command = ctrIpcCommandBuffer();
    CtrResult result;
    unsigned int descriptor = 0;
    int failure;

    command[0] = 0x00020084u;
    command[1] = register_address;
    command[2] = size;
    __schedule_barrier();
    descriptor |= size << 14;
    descriptor |= 2u;
    command[3] = descriptor;
    command[4] = (unsigned int)source;
    command[5] = ctrIpcStaticBufferDescriptor(size, 1);
    command[6] = (unsigned int)mask;
    result = svcSendSyncRequest(mutex->handle);
    failure = ctrIpcTransportFailure(result);
    if (failure >= 0)
        result = (CtrResult)command[1];
    return result;
}
