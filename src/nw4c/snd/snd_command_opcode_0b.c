#include "game/stream_manager.h"

struct SoundHandleSource;

struct SoundHandleSourceVTable {
    void *slots[8];
    void *(*get_handle)(struct SoundHandleSource *self);
};

struct SoundHandleSource {
    const struct SoundHandleSourceVTable *vtable;
};

struct SoundFlagEventB {
    struct StreamEvent base;
    unsigned char flag;
    unsigned char reserved15[3];
};

static struct SoundFlagEventB *allocate_command(struct StreamManager *manager, unsigned words)
{
    struct SoundFlagEventB *event = func_0019147c(manager, words);
    event->base.start = manager->write_index;
    return event;
}

void func_001d2b8c(struct SoundHandleSource *source, unsigned char flag)
{
    struct StreamManager *manager = func_001916e8();
    struct SoundFlagEventB *event = allocate_command(manager, 6);
    event->base.opcode = 0x0b;
    event->base.object = source->vtable->get_handle(source);
    event->flag = flag;
    func_00191458(manager, &event->base);
}
