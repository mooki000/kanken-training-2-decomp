/* [INFERENCE] Reads a bounded slice of ServiceEntry records starting at offset
 * from the mounted ServiceList into dst and stores the copied count in *out_count.
 * Reproduces under the frozen sdk profile (ARMCC 4.1 b791 -O2 -Otime). */
#include "game/runtime.h"
#include "game/service_protocol.h"

static void copy_mount_entries(struct MountEntryRecord *dst,
                               const struct ServiceEntry *src,
                               unsigned int count)
{
    func_00192720(dst, src, count * sizeof(struct ServiceEntry));
}

struct Result func_00138e78(const struct ServiceResetState *object,
                            register unsigned int *out_count,
                            struct MountEntryRecord *dst,
                            unsigned int max_count,
                            unsigned int offset)
{
    void *memory;
    struct Result out;
    /* ORIGINAL BUG: object, out_count, and memory returned by func_0018fa44 are
     * not null-checked; list->count - offset wraps unsigned if offset > list->count,
     * reading past list->entries. */
    unsigned int result = func_0018fa44(func_0018fcb4(), &memory, object->generation);
    switch (result >> 31) {
    case 0: {
        const struct ServiceList *list = (const struct ServiceList *)memory;
        unsigned int remaining = list->count - offset;
        if (remaining <= max_count)
            max_count = remaining;
        copy_mount_entries(dst, &list->entries[offset], max_count);
        *out_count = max_count;
        out.value = 0;
        return out;
    }
    default:
        out.value = result;
        return out;
    }
}
