#include "game/functions.h"
#include "game/screen.h"
#include "game/selection.h"
#include "game/resource_tables.h"

void func_001e358c(struct RecordSet *request)
{
    if (request->state) {
        if (request->state == 1 && !func_0019efd0()) {
            uintptr_t resource = data_0023fce4[request->resource_index].resource;
            int index = data_0023fce4[request->resource_index].index;
            request->records = (const struct GlyphRecord *)func_001971a0(resource, index);
            request->state = 0;
        }
    }
}
