#define NW_RELEASE
#include "game/selection_cleanup.h"
#include "game/resource_runtime.h"
#include "game/command_state.h"

static inline void reset_handle(AssetSlot *handle)
{
    if (handle)
        handle->asset = 0;
}

extern "C" void func_001685c0(AssetSlot **handles)
{
    for (int i = 0; i < 4; ++i) {
        AssetSlot *handle = handles[i];
        if (handle) {
            if (handle->asset)
                func_00183208(handle->asset);
            reset_handle(handles[i]);
        }
    }
    func_0017a938(bss_00290d28, -1, 0);
}
