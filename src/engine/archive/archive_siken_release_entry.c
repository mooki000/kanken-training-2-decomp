#include "game/functions.h"
#include "game/selection.h"

void func_00172e60(struct RecordSet *state)
{
    if (state->resource_index != -1) {
        struct MetadataEntry entry = data_0023fce4[state->resource_index];
        func_0019d95c(entry.resource, entry.index, 0);
    }
    state->resource_index = -1;
    state->records = 0;
}
