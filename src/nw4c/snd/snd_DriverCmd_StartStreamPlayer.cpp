#include "game/sound_runtime.h"
#include "game/stream_manager.h"

struct StreamStartPayload {
    unsigned a, b, c;
};

struct StreamStartEvent : StreamEvent {
    StreamStartPayload payload;
    unsigned arg1;
    unsigned arg2;
    unsigned char flag;
    unsigned char pad[3];

    StreamEvent *initialize(SoundPlaybackState *obj, const StreamStartPayload &p,
                            unsigned a1, unsigned a2, unsigned char f) {
        opcode = 0x22;
        object = obj;
        payload = p;
        arg1 = a1;
        arg2 = a2;
        flag = f;
        return this;
    }
};

/* [INFERENCE] Matches StreamSound in include/game/sound_runtime.h (+0x124
 * SoundPlaybackState playback), exposing the +0x121 active byte left opaque
 * in reserved00[0x124] without modifying headers. */
struct StreamStartSound {
    unsigned char reserved00[0x121];
    unsigned char active;
    unsigned char reserved122[2];
    SoundPlaybackState playback;
};

template <class Command>
static Command *allocate_command(StreamManager *manager)
{
    Command *command = static_cast<Command *>(func_0019147c(manager, (sizeof(Command) + 3) / 4));
    command->start = manager->write_index;
    return command;
}

extern "C" void func_001d9bac(StreamStartSound *player, unsigned a1, unsigned a2,
                              const StreamStartPayload *p, unsigned char f)
{
    StreamManager *manager = func_001916e8();
    StreamStartEvent *event = allocate_command<StreamStartEvent>(manager);
    func_00191458(manager, event->initialize(&player->playback, *p, a1, a2, f));
    player->active = 1;
}
