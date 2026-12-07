#include "ctr/cp15.h"
#include "game/audio_tasks.h"
#include "game/audio_voice.h"
#include "game/runtime.h"
#include "game/stream_manager.h"

struct StreamTimeSpan {
    long long nanoseconds;
};

static struct StreamTimeSpan milliseconds(int value)
{
    struct StreamTimeSpan duration;
    duration.nanoseconds = (long long)value * 1000000;
    return duration;
}

/* ARMCC extension (docs/rulings/2026-10-17-armcc-extensions.md): __forceinline. */
static __forceinline void drain_completions(struct StreamManager *manager)
{
    struct StreamEvent *event;
    while (func_001837c8(&manager->completions, &event)) {
        struct StreamEvent *command = event;
        struct StreamEvent *next;
        /* ORIGINAL BUG: command->serial is dereferenced before checking if (command). */
        manager->completed_serial = command->serial;
        if (command) {
            do {
                next = command->next;
                if (next)
                    command = next;
            } while (next);
            manager->read_index = command->start;
            manager->full = 0;
            if (manager->write_index == manager->read_index) {
                manager->read_index = 0;
                manager->write_index = 0;
            }
        }
    }
}

unsigned func_001912b0(struct StreamManager *manager, int wait)
{
    unsigned int serial;
    struct StreamEvent *head;

    if (!manager->pending_head)
        goto alloc_event;

submit:
    head = manager->pending_head;
    serial = manager->serial;
    /* ARMCC extension (docs/rulings/2026-10-17-armcc-extensions.md): CP15 DMB + __schedule_barrier via ctr/cp15.h. */
    ctrDataMemoryBarrier();
    if (!wait)
        goto try_send;
    func_00183900(&manager->requests, head);
    goto finish;

alloc_event:
    if (!wait)
        return 0;
    {
        struct StreamEvent *event = func_00183854(manager, 4u);
        while (!event) {
            func_0011ef54(milliseconds(1).nanoseconds);
            drain_completions(manager);
            event = func_00183854(manager, 4u);
        }
        event->start = manager->write_index;
        event->opcode = 0;
        if (!manager->pending_tail)
            manager->pending_head = event;
        else
            manager->pending_tail->next = event;
        manager->pending_tail = event;
        event->next = 0;
    }
    goto submit;

try_send:
    if (!func_0014a7e0(&manager->requests, head))
        return 0;

finish:
    manager->pending_head->serial = serial;
    manager->serial = manager->serial + 1;
    manager->pending_head = 0;
    manager->pending_tail = 0;
    return serial;
}
