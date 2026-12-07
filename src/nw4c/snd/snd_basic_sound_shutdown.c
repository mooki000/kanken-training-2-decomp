#include "game/sound_runtime.h"
#include "game/stream_manager.h"

struct PlayerStopEvent {
    struct StreamEvent base;
    unsigned char flag;
    unsigned char reserved15[3];
};

static struct PlayerStopEvent *allocate_player_event(struct StreamManager *manager, unsigned words)
{
    struct PlayerStopEvent *event = func_0019147c(manager, words);
    event->base.start = manager->write_index;
    return event;
}

void func_0016a3e0(struct SoundInstance *sound)
{
    struct StreamManager *manager;
    struct PlayerStopEvent *event;

    if (sound->init_state == 0 || sound->init_state >= 2)
        return;
    sound->sound_id = 0xffffffffu;
    if (sound->handle != 0)
        func_0019063c(sound->handle);
    if (sound->secondary_handle != 0)
        func_0019063c(sound->secondary_handle);
    if (sound->vtable->is_attached_temp_special_handle(sound))
        sound->vtable->detach_temp_special_handle(sound);
    if (sound->player != 0)
        func_001d2c44(sound->player, sound);
    if (sound->selection_state != 0)
        func_001d2cf0(sound->selection_state, sound);
    if (sound->arg_allocator != 0) {
        void (*fn)(struct AmbientArgAllocator *, void *, struct SoundInstance *) = sound->arg_allocator->vtable->free_arg;
        fn(sound->arg_allocator, sound->ambient_arg, sound);
        sound->ambient_arg = 0;
    }
    if (sound->start_flag != 0) {
        manager = func_001916e8();
        event = allocate_player_event(manager, 6);
        event->base.opcode = 6;
        event->base.object = sound->vtable->get_player_handle(sound);
        event->flag = sound->fade_out_flag;
        func_00191458(manager, &event->base);
        sound->start_flag = 0;
    }
    sound->player_available = 0;
    sound->player_state = 2;
    manager = func_001916e8();
    event = allocate_player_event(manager, 6);
    event->base.opcode = 4;
    event->base.object = sound->vtable->get_player_handle(sound);
    func_00191458(manager, &event->base);
    if (sound->finalize_callback != 0) {
        sound->finalize_callback();
        sound->finalize_callback = 0;
    }
    sound->fade_out_flag = 0;
    sound->init_state = 2;
}
