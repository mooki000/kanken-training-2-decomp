#include "game/stream_manager.h"

struct SoundHandleSource;

struct SoundHandleSourceVTable {
    void *slots[8];
    void *(*get_handle)(struct SoundHandleSource *self);
};

struct SoundHandleSource {
    const struct SoundHandleSourceVTable *vtable;
};

struct SoundFlagEventA {
    struct StreamEvent base;
    unsigned char reserved14;
    unsigned char flag;
    unsigned char reserved16[2];
};

static struct SoundFlagEventA *allocate_command(struct StreamManager *manager, unsigned words)
{
    struct SoundFlagEventA *event = func_0019147c(manager, words);
    event->base.start = manager->write_index;
    return event;
}

void func_001d296c(struct SoundHandleSource *source, unsigned char flag)
{
    struct StreamManager *manager = func_001916e8();
    struct SoundFlagEventA *event = allocate_command(manager, 6);
    event->base.opcode = 0x0a;
    event->base.object = source->vtable->get_handle(source);
    event->flag = flag;
    func_00191458(manager, &event->base);
}
