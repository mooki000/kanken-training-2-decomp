#include "game/audio_voice.h"
#include "game/functions.h"
#include "game/object_manager.h"
#include "game/scene_lifecycle.h"
#include "game/synchronization.h"

struct VoiceAdpcmState { short predictor_scale, sample1, sample2; };
struct VoiceWaveChannel {
    const void *samples;
    struct AdpcmCoefficients coefficients;
    struct VoiceAdpcmState initial, loop;
};
struct VoiceWaveInfo {
    unsigned char format, looping;
    unsigned char reserved02[2];
    int channel_count;
    int sample_rate;
    unsigned loop_start, loop_end, sample_count;
    struct VoiceWaveChannel channels[2];
};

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

extern void func_001d48d4(struct AudioVoiceGroup *group,
                          const struct VoiceWaveInfo *info,
                          unsigned int sample_offset);

static void update_pause_status(struct StrmPlayerState *player)
{
    int paused = 0;
    if (player->pause_flag != 0)
        paused = 1;
    if (player->load_wait_flag != 0)
        paused = 1;
    if (player->pause_status != paused) {
        unsigned int i;
        for (i = 0; i < player->channel_count; ++i) {
            if (player->channels[i].voice != 0)
                func_0016a27c(player->channels[i].voice, paused);
        }
        player->pause_status = (signed char)paused;
    }
}

/* [INFERENCE] StreamSoundPlayer_Start: initializes each active stream track's
 * voices with wave info, syncs channel pause state, registers the player with
 * the sound manager, and marks playback started. */
void func_001d7f5c(struct StrmPlayerState *player)
{
    unsigned int i;

    if (player->started_flag != 0)
        return;

    for (i = 0; i < player->track_count; ++i) {
        struct StreamTrackSlot *track = &player->tracks[i];
        if (track->active != 0) {
            struct VoiceWaveInfo info;
            int ch;

            /* Only format, channel_count, and sample_rate are set before
             * streaming voice initialization via func_001d48d4. */
            info.format = player->encoding;
            info.channel_count = track->channel_count;
            info.sample_rate = player->sample_rate;

            for (ch = 0; ch < track->channel_count; ++ch) {
                struct StreamChannelLink *link = track->channels[ch];
                if (link != 0) {
                    struct AudioVoiceGroup *voice = link->voice;
                    if (voice != 0) {
                        func_001d48d4(voice, &info, 0);
                        func_001d4aac(voice);
                    }
                }
            }
        }
    }

    update_pause_status(player);

    func_0017e640(func_00185d1c(), &player->manager_entry);
    player->started_flag = 1;
}
