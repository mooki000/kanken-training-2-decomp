#include "ctr/ipc.h"
#include "game/service_state.h"
#include "game/sound_controller.h"

/* [INFERENCE] AC 0x24 reads one 512-byte configuration and writes the updated
 * configuration through the thread's static output buffer. They may alias:
 * the connection setup caller passes the same configuration for both. */
CtrResult func_0013e2b8(const struct X03PendingCommand *input,
                        struct X03PendingCommand *output, unsigned ap_type)
{
    CtrIpcWord *command = (CtrIpcWord *)ctrIpcCommandBuffer();
    CtrIpcStaticBuffer *slot;
    unsigned long long previous;
    CtrResult result;
    int failure;

    command[0].word = ctrIpcHeader(0x24, 1, 2);
    command[1].word = ap_type;
    command[2].word = ctrIpcStaticBufferDescriptor(sizeof(*input), 0);
    command[3].word = (unsigned)input;

    /* Output-shaping: the request words are written before the static-buffer slot is saved and
     * installed; installing the slot first compiles to 0x5c bytes against 0x60. */
    slot = (CtrIpcStaticBuffer *)ctrIpcStaticBufferWords();
    memcpy(&previous, slot, sizeof(previous));
    slot->descriptor = ctrIpcStaticBufferDescriptor(sizeof(*output), 0);
    slot->buffer = output;
    result = svcSendSyncRequest(data_00242ff8);
    failure = ctrIpcTransportFailure(result);
    /* ARMCC scheduling boundary: determine transport failure before restoring TLS. */
    __schedule_barrier();
    memcpy(slot, &previous, sizeof(previous));
    if (failure >= 0)
        result = command[1].result;
    return result;
}
