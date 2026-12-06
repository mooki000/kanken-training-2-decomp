#include "game/service_list.h"

static unsigned append_entry(struct ServiceEntry entry)
{
    struct ServiceList *list = &bss_004b47d0;
    if (list->count >= list->capacity)
        return 0xe0613881u;
    list->entries[list->count] = entry;
    list->count += 1;
    return 0;
}

unsigned func_0012dbf0(struct ServiceContext *state, struct ServiceEntry entry,
                      unsigned generation)
{
    unsigned zero = 0;
    unsigned result;
    unsigned cur = state->reset.generation;
    if (generation != cur || generation == zero)
        result = 0xd8a138c1u;
    else
        result = 0;
    switch (result >> 31) {
    case 0:
        result = append_entry(entry);
        if ((int)(result & 0x80000000u) < 0) {
            state->reset.generation = zero;
            return result;
        }
        return 0;
    }
    return result;
}
