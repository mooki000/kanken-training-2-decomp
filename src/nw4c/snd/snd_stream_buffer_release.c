#include "game/cleanup_registry.h"
#include "game/stream_manager.h"

struct BufferReleaseEvent {
    struct StreamEvent base;
    unsigned size;
};

static struct BufferReleaseEvent *reserve_event(struct StreamManager *manager, unsigned words)
{
    struct BufferReleaseEvent *event = func_0019147c(manager, words);
    event->base.start = manager->write_index;
    return event;
}

static void initialize_event(struct StreamEvent *event, unsigned char opcode, void *object)
{
    event->opcode = opcode;
    event->object = object;
}

void func_001d9ca0(void *buffer, unsigned size, void *context)
{
    struct StreamManager *manager = func_001916e8();
    struct BufferReleaseEvent *event = reserve_event(manager, 6);
    initialize_event(&event->base, 0x31, buffer);
    event->size = size;
    func_00191458(manager, &event->base);
}
