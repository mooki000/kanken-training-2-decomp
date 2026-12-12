#include "game/functions.h"
#include "game/resource_tables.h"
#include "game/service_state.h"

extern struct ResourceHandle *func_001974c0(const unsigned short *path, int heap_kind,
                                            int alignment, int size, int offset);
extern int func_001973e8(struct ResourceHandle *job);
extern const unsigned short *data_0023fd84[];

/* [INFERENCE] Storage mode is in 0..2. Archive_InitStorageMode selects 2;
 * 0 and 1 do no work. The retail switches have no other result path. */
static __inline struct ResourceHandle *archive_read(const unsigned short *path, int heap_kind,
                                                    int alignment, int size, int offset)
{
    struct ResourceHandle *job;
    /* ORIGINAL BUG: [INFERENCE] an invalid mode would leave job unset. */
    switch (data_0024223c) {
    case 0:
    case 1:
        job = 0;
        break;
    case 2:
        job = func_001974c0(path, heap_kind, alignment, size, offset);
        break;
    }
    return job;
}

static __inline int archive_wait(struct ResourceHandle *job)
{
    int busy;
    /* ORIGINAL BUG: [INFERENCE] an invalid mode would leave busy unset. */
    switch (data_0024223c) {
    case 0:
    case 1:
        busy = 0;
        break;
    case 2:
        busy = func_001973e8(job);
        break;
    }
    return busy;
}

static __inline struct Entry *toc_find(int id)
{
    struct Entry *entry = data_0024225c.entries;
    int i;
    for (i = 0; i < data_0024225c.count; ++i, ++entry) {
        if (entry->id == id)
            return entry;
    }
    return 0;
}

/* A free TOC slot has id -1. Publish its archive id only after submission;
 * Archive_GetEntryData reads the resulting allocation as unsigned offsets. */
static __inline struct Entry *take_toc_slot(int id, int count)
{
    struct Entry *entry = toc_find(-1);
    if (entry) {
        unsigned size = count * sizeof(unsigned);
        struct ResourceHandle *job = archive_read(data_0023fd84[id], 2, 4, size, 0);
        entry->resource = job;
        if (job) {
            entry->id = id;
            return entry;
        }
    }
    return 0;
}

static __inline void publish_command(struct WorkCommand *command, uintptr_t result)
{
    command->flags = 1;
    command->result = result;
}

static __inline struct DetailEntry *resolve_detail(uintptr_t handle, int index)
{
    if (handle < 100)
        return func_001851f0((int)handle, index);
    return (struct DetailEntry *)handle;
}

static __inline int range_pending(uintptr_t handle, int index)
{
    struct DetailEntry *detail = resolve_detail(handle, index);
    return detail && detail->length == 1 && archive_wait(detail->resource);
}

int func_001900ac(void)
{
    struct WorkCommand *command;
    struct Entry *entry;
    struct DetailEntry *detail;
    struct ResourceHandle *job;
    uintptr_t archive; /* archive id at issue; tagged handle when polling a TOC */

    if (bss_004990d0.writeIndex == bss_004990d0.readIndex)
        return 0;
    command = &bss_004990d0.commands[bss_004990d0.readIndex];

    /* [INFERENCE] A submitted command skips issue but still polls its handle. */
    if (command->flags == 0) {
        uintptr_t result = 0;
        if (command->operation == 1) {
            result = (uintptr_t)archive_read((const unsigned short *)command->first,
                                             command->second, command->third,
                                             command->fifth, command->fourth);
        } else if (command->operation == 2) {
            archive = command->first;
            entry = take_toc_slot((int)archive, command->second);
            if (entry)
                publish_command(command, (uintptr_t)entry);
        } else if (command->operation != 3) {
            if (command->operation == 4)
                command->flags = 1;
        } else {
            int first_index, last_index, heap_kind, alignment;
            archive = command->third;
            first_index = command->fourth;
            last_index = command->fifth;
            heap_kind = command->first;
            alignment = command->second;
            {
                struct DetailEntry *cached = func_001851f0((int)archive, first_index);
                if (cached) {
                    cached->length += 1u;
                    result = (uintptr_t)cached;
                } else {
                    detail = func_001851f0(-1, 0);
                    if (detail) {
                        unsigned start = func_0018269c((int)archive, first_index);
                        unsigned end = func_0018269c((int)archive, last_index + 1u);
                        const unsigned short *path = data_0023fd84[archive];
                        int size = (int)(end - start);
                        job = archive_read(path, heap_kind, alignment, size, start);
                        detail->resource = job;
                        if (job) {
                            detail->id = (int)archive;
                            detail->value = first_index;
                            detail->length = 1;
                            detail->flags = last_index;
                            result = (uintptr_t)detail;
                        }
                    }
                }
            }
        }
        if (result)
            publish_command(command, result);
    }

    /* ORIGINAL BUG: [INFERENCE] Issue can fail without publishing a result,
     * but polling below does not test the submitted flag. In particular, a
     * full TOC or null job leaves operation 2 reading the old result: neither
     * retirement nor func_001865ec clears it. After ring reuse this can poll
     * a previous entry even in a valid storage mode; a zero selects id 0. */
    /* As in the release paths, small handles name archives, others are slots. */
    switch (command->operation) {
    case 0:
        break;
    case 1:
        if (!archive_wait((struct ResourceHandle *)command->result))
            break;
        goto pending;
    case 2:
        archive = command->result;
        if (archive >= 100)
            entry = (struct Entry *)archive;
        else
            entry = toc_find((int)archive);
        if (entry && archive_wait(entry->resource))
            goto pending;
        break;
    case 3:
        if (range_pending(command->result, 0))
            goto pending;
        break;
    /* Keep operation 4 distinct from unrecognized operations, as in issue.
     * Combining these labels changes the dispatch generated by ARMCC. */
    case 4:
        goto pending;
    default:
        goto pending;
    }

    bss_004990d0.readIndex = (bss_004990d0.readIndex + 1) % 256;
    command->operation = 0;
    if (bss_004990d0.paused != 0 || bss_004990d0.writeIndex == bss_004990d0.readIndex)
        return 0;

pending:
    return 1;
}
