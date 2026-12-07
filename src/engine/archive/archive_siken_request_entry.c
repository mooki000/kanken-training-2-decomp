#include "game/selection.h"
#include "game/command_state.h"

/* [INFERENCE] ArchiveSiken_RequestEntry: look up the exam archive entry of
 * (category, index) - the identifier and year func_00168670 matches, a negative
 * index selecting its default year - remember it in the record set and enqueue
 * the load of that entry's archive range (value `enabled`, flags 4).
 * Output-shaping spelling: the resource and index are read into separate locals
 * after the record-set store (passing the entry fields directly, or through an
 * entry pointer, schedules the loads differently). */
void func_00171a34(struct RecordSet *content, int category, int index, int enabled)
{
    int entry = func_00168670(category, index);
    if (entry >= 0) {
        uintptr_t resource;
        int archive_index;
        content->resource_index = entry;
        resource = data_0023fce4[entry].resource;
        archive_index = data_0023fce4[entry].index;
        func_00181a4c(resource, archive_index, archive_index, enabled, 4);
    }
}
