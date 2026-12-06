#include "game/sound_runtime.h"
#include "game/stream_manager.h"

struct WavePrepareEvent {
    struct StreamEvent base;
    unsigned arg1;
    unsigned arg2;
    unsigned arg3;
    unsigned char arg4;
    signed char arg5;
    unsigned char reserved22[2];
    unsigned arg6;
    unsigned arg7;
};

static struct WavePrepareEvent *allocate_command(struct StreamManager *manager, unsigned words)
{
    struct WavePrepareEvent *event = func_0019147c(manager, words);
    event->base.start = manager->write_index;
    return event;
}

static __inline void init_event(struct WavePrepareEvent *event, struct SoundPlaybackState *playback,
                                unsigned arg1, unsigned arg2, unsigned arg3,
                                unsigned char arg4, signed char arg5,
                                unsigned arg6, unsigned arg7)
{
    event->base.opcode = 0x0d;
    event->base.object = playback;
    event->arg1 = arg1;
    event->arg2 = arg2;
    event->arg3 = arg3;
    event->arg4 = arg4;
    event->arg5 = arg5;
    event->arg6 = arg6;
    event->arg7 = arg7;
}

void func_001d3a20(struct WaveSound *sound, unsigned arg1, unsigned arg2,
                   unsigned arg3, unsigned char arg4, signed char arg5,
                   unsigned arg6, unsigned arg7)
{
    struct StreamManager *manager = func_001916e8();
    struct WavePrepareEvent *event = allocate_command(manager, 11);
    init_event(event, &sound->playback, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    func_00191458(manager, &event->base);
}
