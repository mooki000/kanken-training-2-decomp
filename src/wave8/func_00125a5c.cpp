#include "game/region_heap.h"

extern "C" int func_00125a5c(struct HeapStorage *context)
{
    if (!context->heap->RecordState(context->pending.count))
        return -1;
    if (func_001856d8(context))
        return context->pending.count - 1;
    context->heap->FreeByState(0);
    return -1;
}
