/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_WaveSoundPlayer.cpp:17
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-12: retail initialization using the address-only player of 001d603c.
 * Retail has separate file addresses, different pan defaults, and a loader state.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include "game/wave_player.h"

extern "C" void func_001d57e4(W15iWavePlayer *player)
{
    func_0016a068(&player->base);
    player->release_priority_fix = false;
    player->pan_range = 1.0f;
    player->priority = 64;
    player->wave_sound_data = NULL;
    player->wave_file = NULL;
    player->index = -1;
    player->info.pitch = 1.0f;
    player->info.pan = 64;
    player->info.surroundPan = 0;
    for (int i = 0; i < nw::snd::AUX_BUS_NUM; ++i)
        player->info.fxSend[i] = 0;
    player->info.mainSend = 0x7f;
    player->lfo.Initialize();
    player->wave_play = false;
    player->channel = NULL;
    player->wave_type = nw::snd::WAVE_TYPE_INVALID;
    player->resource_state = 0;
    player->managed = false;
    player->loop_mode = 0;
    player->event_active = true;
}
