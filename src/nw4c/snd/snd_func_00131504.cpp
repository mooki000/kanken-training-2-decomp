#include "game/region_heap.h"

extern "C" void func_00131504(struct HeapStorage *storage)
{
    if (storage->heap) {
        func_001834b8(storage);
        func_00146758(storage->heap, 3);
        storage->heap->Destroy();
        storage->heap = 0;
    }
}
