#include "game/sound_runtime.h"
#include "game/stream_manager.h"

struct SequenceAuxiliaryEvent {
    struct StreamEvent base;
    struct SequenceStartOptions options;
    const void *data;
};

static struct SequenceAuxiliaryEvent *allocate_command(struct StreamManager *manager, unsigned words)
{
    struct SequenceAuxiliaryEvent *event = func_0019147c(manager, words);
    event->base.start = manager->write_index;
    return event;
}

void func_001d2f90(struct SequenceSound *sound, const void *data, const struct SequenceStartOptions *options)
{
    struct StreamManager *manager = func_001916e8();
    struct SequenceAuxiliaryEvent *event = allocate_command(manager, 10);
    event->base.opcode = 0x29;
    event->data = data;
    event->base.object = &sound->playback;
    event->options = *options;
    func_00191458(manager, &event->base);
}
