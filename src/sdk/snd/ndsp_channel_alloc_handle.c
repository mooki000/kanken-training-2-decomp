#include "game/service_runtime.h"

extern AudioChannel *func_00154838(struct HandleManager *pool, int priority,
                                  AudioChannelDropCallback callback, unsigned int userArg);

AudioChannel *func_00153fec(int priority, AudioChannelDropCallback callback, unsigned int userArg)
{
    return func_00154838(&bss_004b6888, priority, callback, userArg);
}
