#include "game/file_handle.h"
#include "game/runtime.h"

static __forceinline void CheckResult(unsigned result, unsigned address)
{
    if (result)
        func_0019d6c4(result, address);
}

unsigned func_001822d4(struct FileSessionObject *owner)
{
    CheckResult(owner->handle ? 0 : 0xe0a046da, __current_pc());
    return owner->handle;
}
