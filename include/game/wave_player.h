#ifndef GAME_WAVE_PLAYER_H
#define GAME_WAVE_PLAYER_H

struct W15iWavePlayer;
struct W15iWaveSound;
struct W15iSoundPool;
struct PendingTask68;
struct SoundPoolStorage;

#include <stddef.h>
#include "game/sound_runtime.h"
#include "game/sound_base_state.h"

#ifdef __cplusplus
#include <nw/snd/snd_Channel.h>
#include <nw/snd/snd_WaveSoundFileReader.h>

/* [INFERENCE] Descriptive types and callback roles follow the matching consumers. */

/* Shared pool/list prefix follows the natural pending-task cleanup. */
struct W15iSoundPool {
    unsigned char reserved00[0x14];
    PoolList playing;
    PoolList available;
};
/* Address-only player model (001d603c), not a second callable table. 00148bd0 allocates
 * 0x1e8 bytes per sound; 0014bd78 places the 0xc4-byte player at +0x124. The three
 * address points at +0/+0x44/+0x50, their list nodes and the event stay intact.
 * [INFERENCE] Retail fields from 001d57e4, 001d5864, 001d5ca0 and 001d5f1c. */
struct W15iWavePlayer {
    enum StartOffsetType { START_OFFSET_TYPE_SAMPLE, START_OFFSET_TYPE_MILLISEC };

    BaseState base;
    RegistryEntry entry;
    RegistryEntry managed_entry;
    bool wave_play;
    bool release_priority_fix;
    unsigned char priority;
    signed char wave_type;
    float pan_range;
    const void *wave_sound_data;
    const void *wave_file;
    int index;
    StartOffsetType start_offset_type;
    int start_offset;
    nw::snd::internal::CurveLfoParam lfo;
    nw::snd::internal::WaveSoundInfo info;
    nw::snd::internal::driver::Channel *channel;  // +0x9c: installed by 001d5864, cleared by 001d5bf4
    unsigned char resource_state;
    bool event_active;
    bool managed;
    signed char loop_mode;                         // +0xa3: input to 001d911c
    W15iSoundPool *pool;
    PendingTask68 *item;
    unsigned char load_info[0x18];                 // argument block copied by 001d5ca0
};

struct W15iWaveSound : SoundPlaybackState {
    unsigned char reserved118[4];
    SoundPoolStorage *owner;
    unsigned char flags120[2];
    unsigned char reserved122[2];
    W15iWavePlayer player;

    static W15iWaveSound *FromPlayer(W15iWavePlayer *member)
    {
        // Both player lifetime functions return the embedded player; recover the
        // container by target address, not by indexing outside the subobject.
        return static_cast<W15iWaveSound *>(nw::ut::AddOffsetToPtr(member, -offsetof(W15iWaveSound, player)));
    }
};

struct W15iAddressCache {
    unsigned address;
    unsigned length;
    unsigned char active;
};
struct W15iRecordCache {
    unsigned words[3];
    unsigned char active;
};
struct W15iStreamVoice {
    unsigned char reserved00[0x1c];
    unsigned address;
};
struct W15iStreamItem;
struct W15iStreamSound;
struct W15iStreamVtable {
    unsigned char reserved00[0x0c];
    void (*stop)(W15iStreamSound *sound);
};
/* [INFERENCE] Registry-containing stream owner, distinct from decoder state.
 * Its entry is a genuine embedded subobject used by the invalidation callback. */
struct W15iStreamSound {
    const W15iStreamVtable *vtable;
    unsigned char reserved04[8];
    unsigned char registered;
    unsigned char flag0d;
    unsigned char flag0e;
    unsigned char stopping;
    unsigned char reserved10[0x34];
    RegistryEntry entry;
    unsigned char reserved50[0x40];
    W15iStreamVoice *voices[16];
    unsigned char reservedd0[0x24];
    W15iRecordCache records[4];
    W15iAddressCache caches[4];
    unsigned char reserved164;
    unsigned char event_active;
    unsigned char reserved166[0x0e];
    W15iSoundPool *pool;
    W15iStreamItem *item;
};

/* [INFERENCE] The three installed address points share this contiguous group. */
struct WavePlayerType {
    unsigned primary[12];
    unsigned registry[5];
    unsigned manager[7];
};

extern "C" {


extern const unsigned data_00224aac[];
extern const WavePlayerType data_002248e0;
extern const unsigned data_00224940[];
extern W15iWavePlayer *func_0014d544(W15iWavePlayer *player);
extern W15iWaveSound *func_0014bd78(W15iWaveSound *sound, SoundPoolStorage *owner);
extern void func_001d57e4(W15iWavePlayer *player);
extern void func_001d5bf4(nw::snd::internal::driver::Channel *channel,
                           nw::snd::internal::driver::Channel::ChannelCallbackStatus status, u32 userData);
extern void func_001d5c50(W15iWavePlayer *player, bool paused);
extern W15iWavePlayer *func_001d603c(W15iWavePlayer *player);
extern void func_001d5f1c(W15iWavePlayer *player);
/* [INFERENCE] UpdateChannel; finalization updates the active channel before releasing it. */
extern void func_001d59c0(W15iWavePlayer *player);
extern void func_001d3c58(W15iAddressCache *cache);
extern void func_001f4eb4(RegistryEntry *entry, unsigned begin, unsigned end);
}
#endif

#endif
