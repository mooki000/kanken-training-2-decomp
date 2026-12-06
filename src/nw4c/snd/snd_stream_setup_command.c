#include "game/sound_runtime.h"
#include "game/stream_manager.h"

struct StreamStartOptions {
    unsigned fields[3];
};

struct StreamPair {
    unsigned first;
    unsigned second;
};

struct StreamSetupParams {
    unsigned field00;
    unsigned field04;
    const struct StreamPair *pair;
    unsigned field0c;
};

struct StreamSetupEvent {
    struct StreamEvent base;
    struct StreamStartOptions options;
    unsigned field20;
    unsigned field24;
    unsigned field28;
    struct StreamPair pair;
    unsigned field34;
};

static struct StreamSetupEvent *allocate_command(struct StreamManager *manager, unsigned words)
{
    struct StreamSetupEvent *event = func_0019147c(manager, words);
    event->base.start = manager->write_index;
    return event;
}

void func_001d9a34(struct StreamSound *sound, const struct StreamSetupParams *params,
                   const struct StreamStartOptions *options)
{
    struct StreamManager *manager = func_001916e8();
    struct StreamSetupEvent *event = allocate_command(manager, 14);
    event->base.opcode = 0x23;
    event->base.object = &sound->playback;
    event->options = *options;
    event->field24 = params->field04;
    event->field20 = params->field00;
    event->field28 = params->field0c;
    event->pair = *params->pair;
    event->field34 = options->fields[0];
    func_00191458(manager, &event->base);
}
