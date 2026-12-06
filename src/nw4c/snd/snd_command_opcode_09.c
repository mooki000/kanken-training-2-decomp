#include "game/stream_manager.h"

struct SoundHandleSource;

struct SoundHandleSourceVTable {
    void *slots[8];
    void *(*get_handle)(struct SoundHandleSource *self);
};

struct SoundHandleSource {
    const struct SoundHandleSourceVTable *vtable;
};

struct SoundFlagEvent {
    struct StreamEvent base;
    unsigned char flag;
    unsigned char reserved15[3];
};

static struct SoundFlagEvent *allocate_command(struct StreamManager *manager, unsigned words)
{
    struct SoundFlagEvent *event = func_0019147c(manager, words);
    event->base.start = manager->write_index;
    return event;
}

void func_001913fc(struct SoundHandleSource *source, unsigned char flag)
{
    struct StreamManager *manager = func_001916e8();
    struct SoundFlagEvent *event = allocate_command(manager, 6);
    event->base.opcode = 9;
    event->base.object = source->vtable->get_handle(source);
    event->flag = flag;
    func_00191458(manager, &event->base);
}
