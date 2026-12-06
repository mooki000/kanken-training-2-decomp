#include "game/result.h"
#include "game/service_protocol.h"

extern "C" Result func_0012d7cc(const struct ServiceResetState *object, unsigned index, unsigned short expected)
{
    unsigned count;
    Result result = func_00138d7c(object, &count);
    switch (result.failed()) {
    case 0: break;
    default: return result;
    }
    /* Note: the original loop queries `index` unchanged on each of the `count`
     * iterations (preserving the exact binary behavior; whether repeated queries
     * or an index bug was intended is unrecovered). */
    for (unsigned i = 0; i < count; ++i) {
        MountEntryRecord entry;
        Result r = func_00138db4(object, &entry, index, 1u);
        switch (r.failed()) {
        case 0: break;
        default: return r;
        }
        if (entry.expected != expected)
            return Result(0xc94138c0u);
    }
    return Result(0u);
}
