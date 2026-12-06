/* [INFERENCE] Validates a ServiceObject, resolves its mounted ServiceList via
 * func_0018fa44, invokes func_0012da18 with the character-buffer arguments and
 * the +0x54 slice (ServiceList::remainder + 18), and records the resulting
 * ServiceResult. */
#include "game/service_protocol.h"
#include "game/service_result.h"
#include "game/service_state.h"

extern "C" unsigned func_0012da18(char *arg0, const char *arg1, void *metadata);

extern "C" ServiceResult func_00193234(ServiceObject *object, char *arg2, const char *arg3)
{
    char *first = arg2;
    const char *second = arg3;
    ServiceObject *target = object;
    Result check = func_00192ae8(target);
    switch (check.failed()) {
    case 0:
        break;
    default:
        return ServiceResult(check);
    }
    void *memory;
    /* ORIGINAL BUG: target is not null-checked before target->handle, and memory
     * returned by func_0018fa44 is not null-checked before indexing remainder. */
    Result status(func_0018fa44(func_0018fcb4(), &memory, target->handle));
    switch (status.failed()) {
    case 0:
        status = Result(func_0012da18(first, second,
            static_cast<ServiceList *>(memory)->remainder + 18));
        switch (status.failed()) {
        case 0:
            status = Result(0);
            break;
        }
        break;
    }
    ServiceResult sr(status);
    func_00192ab0(target, sr);
    return sr;
}
