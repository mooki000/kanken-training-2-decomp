#include "game/command_state.h"
#include "game/category_progress.h"
#include "game/resource_runtime.h"
#include "game/property_descriptor.h"



extern "C" void func_001c13f4(L044TrainingFrame *collection)
{
    for (int i = 0; i < 27; ++i) {
        AssetSlot *handle = collection->slots[i];
        if (handle != 0) {
            if (handle->asset != 0)
                func_00183208(handle->asset);
            handle = collection->slots[i];
            if (handle != 0)
                handle->asset = 0;
        }
    }
    func_0017a938(bss_00290f60, -1, 0);
}
