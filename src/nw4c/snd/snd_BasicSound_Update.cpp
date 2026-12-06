/* [INFERENCE] nw::snd::internal::BasicSound::Update layout view. */
#include "game/stream_manager.h"

struct BasicSoundParamView {
    float volume;
    float pitch;
    float pan;
    float span;
    float fx_send;
    float lpf;
    float biquad_value;
    int biquad_type;
    int priority;
    unsigned user_data;

    BasicSoundParamView()
        : volume(1.0f),
          pitch(1.0f),
          pan(0.0f),
          span(0.0f),
          fx_send(0.0f),
          lpf(0.0f),
          biquad_value(0.0f),
          biquad_type(0),
          priority(0),
          user_data(0)
    {
    }
};

struct BasicSoundAmbientParamView {
    float volume;
    float pitch;
    float pan;
    float span;
    float fx_send;
    float lpf;
    float biquad_value;
    int biquad_type;
    int priority;
    unsigned user_data;
};

struct BasicSoundActorParamView {
    float volume;
    float pitch;
    float pan;
    float span;
};

struct BasicSoundActorView {
    unsigned char reserved00[0x48];
    BasicSoundActorParamView param;
};

struct BasicSoundDriverPlayerView {
    unsigned char reserved00[0x0f];
    unsigned char is_finished;
    unsigned char is_invalidated;
};

struct BasicSoundAmbientArgCallback;
struct BasicSoundAmbientArgCallbackVTable {
    void *slots[2];
    void (*update)(BasicSoundAmbientArgCallback *self, void *arg, void *sound);
};
struct BasicSoundAmbientArgCallback {
    const BasicSoundAmbientArgCallbackVTable *vtable;
};

struct BasicSoundAmbientParamCallback;
struct BasicSoundAmbientParamCallbackVTable {
    void *slots[2];
    void (*update)(BasicSoundAmbientParamCallback *self, void *arg, unsigned sound_id, BasicSoundParamView *param);
};
struct BasicSoundAmbientParamCallback {
    const BasicSoundAmbientParamCallbackVTable *vtable;
    void Update(void *arg, unsigned sound_id, BasicSoundParamView *param) { vtable->update(this, arg, sound_id, param); }
};

struct BasicSoundUpdateState;
struct BasicSoundUpdateStateVTable {
    void *slots0[4];
    void (*shutdown)(BasicSoundUpdateState *self);
    bool (*is_prepared)(BasicSoundUpdateState *self);
    void *slots1[2];
    BasicSoundDriverPlayerView *(*get_basic_sound_player)(BasicSoundUpdateState *self);
    void *slot24;
    void (*update_move_value)(BasicSoundUpdateState *self);
    void *slot2c;
    void (*update_player)(BasicSoundUpdateState *self);
};
struct BasicSoundUpdateState {
    const BasicSoundUpdateStateVTable *vtable;
    void Shutdown() { vtable->shutdown(this); }
    bool IsPrepared() { return vtable->is_prepared(this); }
    BasicSoundDriverPlayerView *GetBasicSoundPlayer() { return vtable->get_basic_sound_player(this); }
    void UpdateMoveValue() { vtable->update_move_value(this); }
    void UpdatePlayer() { vtable->update_player(this); }

    unsigned reserved04[4];
    BasicSoundActorView *actor;
    unsigned reserved18;
    BasicSoundAmbientParamCallback *param_cb;
    BasicSoundAmbientArgCallback *arg_cb;
    unsigned reserved24;
    void *ambient_arg;
    unsigned reserved2c;
    BasicSoundAmbientParamView ambient_param;
    BasicSoundActorParamView actor_param;
    unsigned reserved68[2];
    int fade_total;
    int fade_count;
    unsigned reserved78[2];
    int pause_fade_total;
    int pause_fade_count;
    unsigned reserved88[2];
    int mute_fade_total;
    int mute_fade_count;
    unsigned char start_req;
    unsigned char started;
    unsigned char auto_stop;
    unsigned char fade_stop;
    unsigned char playing_flag;
    unsigned char reserved9d[3];
    unsigned char player_state;
    unsigned char pause_state;
    unsigned char mute_state;
    unsigned char unpause_req;
    unsigned auto_stop_counter;
    unsigned total_frames;
    unsigned play_frames;
    unsigned sound_id;
};

namespace {

struct DriverCommandBase : StreamEvent {
};

struct DriverPauseEvent : DriverCommandBase {
    unsigned char flag;
    unsigned char reserved15[3];
};

template <typename T>
static inline T *alloc_cmd(struct StreamManager *mgr, unsigned words)
{
    /* ORIGINAL BUG: func_0019147c allocator return value is dereferenced without a null check. */
    T *ev = static_cast<T *>(func_0019147c(mgr, words));
    ev->start = mgr->write_index;
    return ev;
}

} // namespace

extern "C" void func_00124dc8(BasicSoundUpdateState *self)
{
    /* ORIGINAL BUG: GetBasicSoundPlayer() result is dereferenced without a null check. */
    BasicSoundDriverPlayerView *player = self->GetBasicSoundPlayer();
    if (self->playing_flag && self->GetBasicSoundPlayer()->is_finished) {
        self->Shutdown();
        return;
    }
    if (player->is_invalidated) {
        struct StreamManager *mgr = func_001916e8();
        DriverCommandBase *ev = alloc_cmd<DriverCommandBase>(mgr, 5);
        ev->opcode = 0x0c;
        ev->object = self->GetBasicSoundPlayer();
        func_00191458(mgr, ev);
        self->Shutdown();
        return;
    }
    if (!self->IsPrepared()) {
        return;
    }
    if (self->auto_stop) {
        if (self->auto_stop_counter == 0) {
            if (self->pause_state == 0 || self->pause_state == 3) {
                BasicSoundUpdateState &ref = *self;
                ref.Shutdown();
                return;
            }
        } else {
            self->auto_stop_counter--;
        }
    }
    bool start_now = false;
    if (!self->started) {
        if (!self->start_req) {
            return;
        }
        if (!self->IsPrepared()) {
            return;
        }
        self->player_state = 1;
        start_now = true;
    }
    if (self->player_state == 1) {
        if (self->total_frames != 0xffffffffu) {
            self->total_frames++;
        }
        if (self->pause_state != 2 && self->play_frames != 0xffffffffu) {
            self->play_frames++;
        }
    }
    switch (self->pause_state) {
    case 1:
        if (self->pause_fade_count < self->pause_fade_total) {
            self->pause_fade_count++;
        }
        break;
    case 3:
        if (self->pause_fade_count < self->pause_fade_total) {
            self->pause_fade_count++;
        }
        /* fall through */
    case 0:
        self->UpdateMoveValue();
        break;
    default:
        break;
    }
    if (self->arg_cb != 0) {
        self->arg_cb->vtable->update(self->arg_cb, self->ambient_arg, self);
    }
    if (self->param_cb != 0) {
        BasicSoundParamView param;
        if (self->total_frames != 0) {
            param.volume = self->ambient_param.volume;
            param.pitch = self->ambient_param.pitch;
            param.pan = self->ambient_param.pan;
            param.span = self->ambient_param.span;
            param.fx_send = self->ambient_param.fx_send;
            param.lpf = self->ambient_param.lpf;
            param.biquad_value = self->ambient_param.biquad_value;
            param.biquad_type = self->ambient_param.biquad_type;
            param.priority = self->ambient_param.priority;
            param.user_data = self->ambient_param.user_data;
        }
        self->param_cb->Update(self->ambient_arg, self->sound_id, &param);
        self->ambient_param.volume = param.volume;
        self->ambient_param.pitch = param.pitch;
        self->ambient_param.pan = param.pan;
        self->ambient_param.span = param.span;
        self->ambient_param.fx_send = param.fx_send;
        self->ambient_param.lpf = param.lpf;
        self->ambient_param.biquad_value = param.biquad_value;
        self->ambient_param.biquad_type = param.biquad_type;
        self->ambient_param.priority = param.priority;
        self->ambient_param.user_data = param.user_data;
    }
    if (self->actor != 0) {
        self->actor_param = self->actor->param;
    }
    self->UpdatePlayer();
    if (self->fade_stop) {
        if (self->fade_total <= self->fade_count) {
            self->fade_stop = 0;
            self->Shutdown();
            return;
        }
    }
    struct StreamManager *mgr = func_001916e8();
    if (start_now) {
        DriverCommandBase *ev = alloc_cmd<DriverCommandBase>(mgr, 6);
        ev->opcode = 5;
        ev->object = self->GetBasicSoundPlayer();
        func_00191458(mgr, ev);
        self->started = 1;
        self->start_req = 0;
    }
    if (self->pause_state == 1) {
        if (self->pause_fade_count >= self->pause_fade_total) {
            DriverPauseEvent *ev = alloc_cmd<DriverPauseEvent>(mgr, 6);
            ev->opcode = 7;
            ev->object = self->GetBasicSoundPlayer();
            ev->flag = 1;
            func_00191458(mgr, ev);
            self->pause_state = 2;
        }
    } else if (self->pause_state == 3) {
        if (self->pause_fade_count >= self->pause_fade_total) {
            self->pause_state = 0;
        }
    }
    if (self->unpause_req) {
        DriverPauseEvent *ev = alloc_cmd<DriverPauseEvent>(mgr, 6);
        ev->opcode = 7;
        ev->object = self->GetBasicSoundPlayer();
        ev->flag = 0;
        func_00191458(mgr, ev);
        self->unpause_req = 0;
    }
    switch (self->mute_state) {
    case 1:
        if (self->mute_fade_count >= self->mute_fade_total) {
            self->mute_state = 2;
        }
        break;
    case 3:
        if (self->mute_fade_count >= self->mute_fade_total) {
            self->mute_state = 0;
        }
        break;
    default:
        break;
    }
}
