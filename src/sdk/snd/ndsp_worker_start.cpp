#include "game/result.h"
#include "game/service_runtime.h"

struct WorkerStartParams {
    unsigned int stack_size;
    unsigned int core_mask;
    unsigned int priority;
};

struct WorkerAuxConfig {
    unsigned int arg0;
    unsigned int arg1;
    unsigned int arg2;
};

extern "C" Result func_0014c9b0(struct ServiceWorker *worker, unsigned int a5,
                                unsigned int a6, unsigned int stack_size,
                                unsigned int core_mask, unsigned int priority,
                                unsigned int a7);
extern "C" Result func_0014cafc(struct ServiceWorker *worker, unsigned int arg0,
                                unsigned int arg1, unsigned int arg2);

extern "C" Result func_0014b17c(struct ServiceWorker *worker,
                                const struct WorkerStartParams *params,
                                void (*callback)(void *), void *context,
                                const struct WorkerAuxConfig *aux_config,
                                unsigned int a5, unsigned int a6, unsigned int a7)
{
    Result res = func_0014c9b0(worker, a5, a6, params->stack_size,
                               params->core_mask, params->priority, a7);
    if (res.failed())
        return res;
    worker->update = callback;
    worker->update_context = context;
    if (aux_config != 0) {
        res = func_0014cafc(worker, aux_config->arg0, aux_config->arg1,
                           aux_config->arg2);
        if ((int)(res.value & 0x80000000u) < 0) {
            func_00148220(worker);
            return res;
        }
    }
    Result ok;
    ok.value = 0;
    return ok;
}
