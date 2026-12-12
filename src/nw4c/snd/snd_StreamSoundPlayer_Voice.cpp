/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_StreamSoundPlayer.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-12: stream start and finalization using the shared retail
 * player prefix. Keep the address names until the full player is recovered.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include "game/prefetch_stream.h"
#include "game/object_manager.h"
#include "game/runtime.h"

using nw::snd::internal::driver::StreamChannel;
using nw::snd::internal::driver::Voice;

static void update_pause_status(StreamPlayer* player)
{
    bool paused = false;
    if (player->pause_flag)
        paused = true;
    if (player->load_wait_flag)
        paused = true;

    if (player->pause_status != paused)
    {
        for (unsigned i = 0; i < player->channel_count; ++i)
        {
            Voice* voice = player->channels[i].m_pVoice;
            if (voice != NULL)
                voice->Pause(paused);
        }
        player->pause_status = paused;
    }
}

extern "C" void func_001d7f5c(StreamPlayer* player)
{
    if (player->started_flag)
        return;

    for (unsigned i = 0; i < player->track_count; ++i)
    {
        StreamTrack* track = &player->tracks[i];
        if (!track->active)
            continue;

        // Streaming setup supplies only the three fields read by 001d48d4.
        nw::snd::internal::WaveInfo info;
        // ORIGINAL BUG: 00153cc4 trusts encoded channel counts and indices
        // when filling the two links. Start follows that same unchecked count.
        info.sampleFormat = static_cast<nw::snd::SampleFormat>(player->format.encoding);
        info.channelCount = track->channel_count;
        info.sampleRate = player->format.sample_rate;
        for (int ch = 0; ch < track->channel_count; ++ch)
        {
            StreamChannel* channel = track->channels[ch];
            if (channel == NULL)
                continue;
            Voice* voice = channel->m_pVoice;
            if (voice != NULL)
            {
                voice->Initialize(info, 0);
                voice->Start();
            }
        }
    }

    update_pause_status(player);
    func_0017e640(func_00185d1c(), &player->manager_entry);
    player->started_flag = true;
}

// Output spelling retained from the retail finalizer match: index the buffer
// member across the release call. Holding a channel reference changes two rows.
static inline void free_buffers(StreamPlayer* player)
{
    for (unsigned i = 0; i < player->channel_count; ++i)
    {
        if (player->channels[i].m_pBufferAddress != NULL)
        {
            func_0017e5f4(player->buffer_pool, player->channels[i].m_pBufferAddress);
            player->channels[i].m_pBufferAddress = NULL;
        }
    }
}

static inline void free_voices(StreamPlayer* player)
{
    for (unsigned i = 0; i < player->channel_count; ++i)
    {
        StreamChannel& channel = player->channels[i];
        if (channel.m_pVoice != NULL)
        {
            channel.m_pVoice->Free();
            channel.m_pVoice = NULL;
        }
    }
}

extern "C" void func_001d81ec(StreamPlayer* player)
{
    if (!player->prepared)
        return;
    player->stopping = true;
    free_buffers(player);
    free_voices(player);
    player->buffer_pool = NULL;
    player->active_flag = false;
    player->prepared = false;
    func_0019ea64(&player->sync);
}
