#define NW_RELEASE
#include "game/selection_cleanup.h"
#include "game/resource_runtime.h"
#include "game/command_state.h"
#include "game/pane_descriptors.h"

static inline void reset_handle(AssetSlot *handle)
{
    if (handle)
        handle->asset = 0;
}

extern "C" void func_00168618(AssetSlot **handles)
{
    for (int i = 0; i < 6; ++i) {
        AssetSlot *handle = handles[i];
        if (handle) {
            if (handle->asset)
                func_00183208(handle->asset);
            reset_handle(handles[i]);
        }
    }
    func_0017a938(bss_00290d54, -1, 0);
}
