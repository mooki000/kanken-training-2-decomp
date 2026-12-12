/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream include/nw/snd/snd_WaveSoundPlayer.h and
 * sources/libraries/snd/snd_WaveSoundPlayer.cpp:66
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-12: Pause on the same address-only player as 001d603c. ChannelCallbackFunc
 * is project-written to the pinned callback declaration; the upstream file has no body for it.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include "game/wave_player.h"

using nw::snd::internal::driver::Channel;

extern "C" void func_001d5bf4(Channel *channel, Channel::ChannelCallbackStatus status, u32 userData)
{
    // The registration at 001d5864 supplies this player's address in the u32 callback slot.
    W15iWavePlayer *player = reinterpret_cast<W15iWavePlayer *>(userData);
    if (status == Channel::CALLBACK_STATUS_FINISH)
        Channel::FreeChannel(channel);
    player->channel = 0;
}

extern "C" void func_001d5c50(W15iWavePlayer *player, bool paused)
{
    player->base.paused = paused;
    Channel *channel = player->channel;
    if (channel && channel->IsActive() && channel->IsPause() != paused)
        channel->Pause(paused);
}
