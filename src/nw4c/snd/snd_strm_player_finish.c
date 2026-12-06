#include "game/object_manager.h"
#include "game/runtime.h"
#include "game/scene_lifecycle.h"
#include "game/synchronization.h"

struct StreamChannelLink {
    void *buffer;
    struct AudioVoiceGroup *voice;
    unsigned char reserved08[0x3c0];
};

struct StreamTrackSlot {
    unsigned char active;
    unsigned char reserved01[3];
    struct StreamChannelLink *channels[2];
    unsigned char channel_count;
    unsigned char reserved0d[0x17];
};

struct StrmPlayerState {
    struct SynchronizationOwner sync;
    unsigned char active_flag;
    unsigned char started_flag;
    unsigned char pause_flag;
    unsigned char reserved0f[0x35];
    struct RegistryEntry manager_entry;
    unsigned char prepared_flag;
    unsigned char reserved51;
    unsigned char stopping;
    unsigned char reserved53;
    signed char pause_status;
    unsigned char load_wait_flag;
    unsigned char reserved56[0x0e];
    struct BitmapPool *buffer_pool;
    unsigned char reserved68[0x20];
    unsigned char encoding;
    unsigned char reserved89[3];
    int sample_rate;
    unsigned char reserved90[0x190];
    unsigned int channel_count;
    unsigned int track_count;
    struct StreamChannelLink channels[8];
    struct StreamTrackSlot tracks[4];
};

static __forceinline void free_buffers(struct StrmPlayerState *player)
{
    unsigned int i;
    for (i = 0; i < player->channel_count; ++i) {
        if (player->channels[i].buffer != 0) {
            func_0017e5f4(player->buffer_pool, player->channels[i].buffer);
            player->channels[i].buffer = 0;
        }
    }
}

static __forceinline void free_voices(struct StrmPlayerState *player)
{
    unsigned int i;
    for (i = 0; i < player->channel_count; ++i) {
        struct StreamChannelLink *ch = &player->channels[i];
        if (ch->voice != 0) {
            func_00183550(ch->voice);
            ch->voice = 0;
        }
    }
}

void func_001d81ec(struct StrmPlayerState *player)
{
    if (!player->prepared_flag)
        return;

    player->stopping = 1;
    free_buffers(player);
    free_voices(player);
    player->buffer_pool = 0;
    player->active_flag = 0;
    player->prepared_flag = 0;
    func_0019ea64(&player->sync);
}
