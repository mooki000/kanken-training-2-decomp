#include "ctr/ipc.h"
#include "game/archive_ipc.h"

/* [INFERENCE] AM IPC 0x1007 (am:app ListDLCTicketInfos): four normal words,
 * then one writable mapped buffer holding count 24-byte ticket records. */
struct DlcTicketInfoCommand {
    unsigned int header;
    unsigned int count;
    unsigned int id_low;
    unsigned int id_high;
    unsigned int offset;
    unsigned int descriptor;
    void *records;
};

/* [INFERENCE] On transport success the reply carries the result in word 1
 * and the number of records written in word 2. */
CtrResult func_0012d680(unsigned *out, void *records, unsigned count,
                        unsigned long long identifier, unsigned offset)
{
    struct DlcTicketInfoCommand *command =
        (struct DlcTicketInfoCommand *)(ctrGetThreadLocalStorage() + 0x80);
    CtrResult result;

    command->header = (0x1007u << 16) | (4u << 6) | 2u;
    command->count = count;
    command->id_low = (unsigned int)identifier;
    command->id_high = (unsigned int)(identifier >> 32);
    command->offset = offset;
    command->descriptor = ctrIpcMappedBufferDescriptor(count * 24u, 4u);
    command->records = records;
    result = svcSendSyncRequest(data_0024377c);
    if (ctrIpcTransportFailure(result) < 0)
        return result;
    *out = command->id_low;
    return (CtrResult)command->count;
}
