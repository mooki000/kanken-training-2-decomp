#include "game/controller_transitions.h"
#include "game/screen.h"
#include "game/resource_tables.h"
#include "game/selection_components.h"
#include "game/packed_records.h"

void func_001dcf4c(struct PackedRecordSet *list)
{
    if (list->state) {
        if (list->state == -1) {
            list->state = 0;
        } else if (list->state == 1 && !func_0019efd0()) {
            struct PackedRecord *entry;
            int count;
            list->records = (struct PackedRecord *)func_001971a0(15, 1);
            count = 0;
            for (entry = list->records; entry->text_offset; ++entry)
                ++count;
            list->count = count;
            list->state = 2;
        }
    }
}
