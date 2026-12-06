#include "game/resource_tables.h"
#include "game/scheduler.h"

static struct Entry *find_toc_entry(int id)
{
    struct Entry *entry = data_0024225c.entries;
    int i;
    for (i = 0; i < data_0024225c.count; ++i, ++entry) {
        if (entry->id == id)
            return entry;
    }
    return 0;
}

void func_001951dc(unsigned int handle)
{
    struct Entry *entry;
    if (handle < 100) {
        entry = find_toc_entry((int)handle);
        if (!entry)
            return;
    } else {
        entry = (struct Entry *)handle;
    }
    if (entry->id != -1) {
        func_0019cf20(entry->resource);
        {
            int invalid_id = -1;
            entry->id = invalid_id;
            entry->resource = 0;
        }
    }
}
