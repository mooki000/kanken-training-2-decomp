/* SPDX-License-Identifier: GPL-3.0-only
 * Uses NintendoWare4Ctr public headers (commit 15ddb5632db5a6f0d2f46e3827fc78df468684bd).
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
/* [INFERENCE] nw::snd::SoundArchivePlayer::Finalize layout view. */
#define NW_RELEASE
#include <nw/ut/ut_LinkList.h>
#include "game/animation.h"
#include "game/functions.h"
#include "game/stream_manager.h"
#include "game/region_heap.h"

struct FourWordState {
    void *first;
    void *second;
    void *third;
    void *fourth;
};

extern "C" {
extern void *func_00185ba0(void *object);
extern void func_001312d4(struct ObjectManager *manager, void *callback);
extern void func_0013144c(struct FourWordState *state);
extern void func_0018371c(struct RegionList *list, void *memory, unsigned size);
}

struct SoundArchivePlayerSoundBase;
struct SoundArchivePlayerSoundVTable {
    const void *(*get_rtti)(const SoundArchivePlayerSoundBase *self);
    void (*dtor)(SoundArchivePlayerSoundBase *self);
};
struct SoundArchivePlayerSoundBase {
    const SoundArchivePlayerSoundVTable *vtable;
};

namespace {

struct SeqSoundElem : public SoundArchivePlayerSoundBase {
    unsigned char body[0x2d8 - 4];
};

struct WaveSoundElem : public SoundArchivePlayerSoundBase {
    unsigned char body[0x1e8 - 4];
};

struct StreamSoundElem : public SoundArchivePlayerSoundBase {
    unsigned char body[0x3298 - 4];
};

struct SeqPlayerElem {
    unsigned char body[0x88];
};

struct WavePlayerElem {
    unsigned char body[0x4c];
};

struct SoundPlayerSlot {
    struct PoolList list;
    unsigned char rest[0x5c - sizeof(struct PoolList)];
};

template <typename Elem>
struct SoundInstanceManagerState {
    Elem *buffer;
    unsigned buffer_size;
    nw::ut::internal::LinkListImpl priority_list;
    nw::ut::internal::LinkListImpl free_list;

    void Destroy() {
        Elem *ptr = buffer;
        unsigned count = buffer_size / sizeof(Elem);
        for (unsigned i = 0; i < count; ++i) {
            SoundArchivePlayerSoundBase *sound = ptr;
            sound->vtable->dtor(sound);
            ++ptr;
        }
        free_list.clear();
        priority_list.clear();
    }
};

template <typename Elem>
struct SoundPlayerPoolState {
    unsigned header[3];
    Elem *buffer;
    unsigned buffer_size;
    nw::ut::internal::LinkListImpl free_list;
    unsigned tail[3];

    void Destroy() {
        Elem *ptr = buffer;
        unsigned count = buffer_size / sizeof(Elem);
        for (unsigned i = 0; i < count; ++i) {
            Elem &elem = *ptr;
            func_00185ba0(&elem);
            ++ptr;
        }
        free_list.clear();
    }
};

struct SoundArchivePlayerFinalizeState {
    const void *vtable;
    unsigned archive;
    unsigned reserved08[4];
    unsigned player_count;
    struct SoundPlayerSlot *players;
    SoundInstanceManagerState<SeqSoundElem> seq_sound_mgr;
    SoundPlayerPoolState<SeqPlayerElem> seq_player_pool;
    SoundInstanceManagerState<WaveSoundElem> wave_sound_mgr;
    SoundPlayerPoolState<WavePlayerElem> wave_player_pool;
    SoundInstanceManagerState<StreamSoundElem> stream_sound_mgr;
    struct FourWordState stream_buffer_pool;
    unsigned reserved_e8[2];
    unsigned data_manager;
    struct RegionList track_pool;
    unsigned reserved_100;
    void *setup_buffer;
    unsigned setup_buffer_size;
};

} // namespace

extern "C" void func_00124b0c(SoundArchivePlayerFinalizeState *self)
{
    self->archive = 0;
    self->data_manager = 0;
    for (unsigned i = 0; i < self->player_count; ++i) {
        func_00130f54(&self->players[i].list, 0);
    }
    struct StreamManager *mgr = func_001916e8();
    unsigned serial = func_001912b0(mgr, 1);
    func_0019124c(mgr, serial);
    self->player_count = 0;
    self->players = 0;
    if (self->setup_buffer != 0) {
        self->seq_sound_mgr.Destroy();
        self->seq_player_pool.Destroy();
        func_001312d4(func_00185d1c(), &self->seq_player_pool);
        func_0018371c(&self->track_pool, self->setup_buffer, self->setup_buffer_size);
        self->wave_sound_mgr.Destroy();
        self->wave_player_pool.Destroy();
        func_001312d4(func_00185d1c(), &self->wave_player_pool);
        func_0013144c(&self->stream_buffer_pool);
        self->stream_sound_mgr.Destroy();
        self->setup_buffer = 0;
        self->setup_buffer_size = 0;
    }
}
