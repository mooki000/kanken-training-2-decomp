#include "ctr/ipc.h"

struct Apt0006Command {
    unsigned int header;
    union {
        unsigned int app_id;
        CtrResult result;
    } word1;
    unsigned long long program_id;
    unsigned char media_type;
    unsigned char pad11[3];
    unsigned char registered;
    unsigned char pad15[3];
    unsigned char loaded;
    unsigned char pad19[3];
    unsigned int attributes;
};

CtrResult func_0013effc(unsigned int app_id, unsigned long long *program_id,
                        unsigned char *media_type, unsigned char *registered,
                        unsigned char *loaded, unsigned int *attributes)
{
    unsigned long long *out_pid = program_id;
    unsigned char *out_media = media_type;
    unsigned char *out_reg = registered;
    unsigned char *out_load = loaded;
    unsigned int *out_attr = attributes;
    struct Apt0006Command *cmd = (struct Apt0006Command *)ctrIpcCommandBuffer();
    CtrResult result;
    int failure;

    cmd->header = ctrIpcHeader(6u, 1u, 0u);
    cmd->word1.app_id = app_id;
    result = svcSendSyncRequest(data_00243040.handle);
    failure = ctrIpcTransportFailure(result);
    if (failure < 0)
        return result;
    *out_pid = cmd->program_id;
    *out_media = cmd->media_type;
    *out_reg = cmd->registered;
    *out_load = cmd->loaded;
    *out_attr = cmd->attributes;
    return cmd->word1.result;
}
