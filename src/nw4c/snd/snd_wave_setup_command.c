#include "game/sound_runtime.h"
#include "game/stream_manager.h"

struct WaveStartOptions {
    unsigned fields[3];
};

struct WavePair {
    unsigned first;
    unsigned second;
};

struct WaveSetupParams {
    unsigned field00;
    unsigned field04;
    const struct WavePair *pairs[5];
    unsigned field1c;
};

struct WaveSetupEvent {
    struct StreamEvent base;
    struct WaveStartOptions options;
    unsigned field20;
    unsigned field24;
    unsigned field28;
    struct WavePair pairs[5];
};

static struct WaveSetupEvent *allocate_command(struct StreamManager *manager, unsigned words)
{
    struct WaveSetupEvent *event = func_0019147c(manager, words);
    event->base.start = manager->write_index;
    return event;
}

void func_001d38d4(struct WaveSound *sound, const struct WaveSetupParams *params,
                   const struct WaveStartOptions *options)
{
    struct StreamManager *manager = func_001916e8();
    struct WaveSetupEvent *event = allocate_command(manager, 21);
    event->base.opcode = 0x0e;
    event->base.object = &sound->playback;
    event->options = *options;
    event->field20 = params->field00;
    event->field24 = params->field04;
    event->field28 = params->field1c;
    event->pairs[0] = *params->pairs[0];
    event->pairs[1] = *params->pairs[1];
    event->pairs[2] = *params->pairs[2];
    event->pairs[3] = *params->pairs[3];
    event->pairs[4] = *params->pairs[4];
    func_00191458(manager, &event->base);
}
