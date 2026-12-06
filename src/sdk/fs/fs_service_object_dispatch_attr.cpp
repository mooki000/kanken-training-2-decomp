/* [INFERENCE] Validates a ServiceObject, resolves its mounted
 * ServiceConfiguration via func_0018fa44, invokes func_0012da18 on the +0x54
 * metadata buffer, and records the resulting ServiceResult. */
#include "game/service_protocol.h"
#include "game/service_result.h"
#include "game/service_state.h"

extern "C" unsigned func_0012da18(unsigned arg0, unsigned arg1, void *metadata);

extern "C" ServiceResult func_00193234(ServiceObject *object, unsigned arg2, unsigned arg3)
{
    unsigned first = arg2;
    unsigned second = arg3;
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
     * returned by func_0018fa44 is not null-checked before accessing metadata. */
    Result status(func_0018fa44(func_0018fcb4(), &memory, target->handle));
    switch (status.failed()) {
    case 0:
        status = Result(func_0012da18(first, second,
            static_cast<ServiceConfiguration *>(memory)->metadata));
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
