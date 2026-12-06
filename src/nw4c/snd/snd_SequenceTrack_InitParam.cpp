/* SPDX-License-Identifier: GPL-3.0-only
 * Adapted from ctrdecomp/NintendoWare4Ctr at
 * 15ddb5632db5a6f0d2f46e3827fc78df468684bd.
 * See src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/snd/snd_MoveValue.h>
#include "game/functions.h"

namespace {

struct SequenceTrackParamState {
    unsigned int pad00[2];
    float ext_volume;
    float ext_pitch;
    float ext_pan;
    float ext_surround_pan;
    float pan_range;
    unsigned int field1c;
    unsigned int field20;
    bool flag24;
    bool flag25;
    bool flag26;
    bool flag27;
    unsigned char pad28[0x50];
    bool flag78;
    unsigned char pad79;
    bool flag7a;
    bool flag7b;
    int field7c;
    bool flag80;
    bool flag81;
    bool flag82;
    bool flag83;
    int field84;
    float sweep_pitch;
    nw::snd::internal::MoveValue<u8, s16> volume;
    nw::snd::internal::MoveValue<u8, s16> expression;
    nw::snd::internal::MoveValue<s8, s16> pan;
    nw::snd::internal::MoveValue<s8, s16> surround_pan;
    nw::snd::internal::MoveValue<s8, s16> pitch_bend;
    unsigned short padaa;
    TimingState lfo_params[4];
    u8 lfo_targets[4];
    u8 velocity_range;
    u8 bend_range;
    s8 init_pan;
    unsigned char padf3;
    s8 transpose;
    u8 priority;
    u8 porta_key;
    u8 porta_time;
    u8 attack;
    u8 decay;
    u8 sustain;
    u8 release;
    s16 env_hold;
    u8 biquad_type;
    u8 main_send;
    u8 fx_send[2];
    unsigned char pad102[2];
    float lpf_freq;
    float biquad_value;
    vs16 track_variables[16];
};

} // namespace

extern "C" void func_001d528c(SequenceTrackParamState *track)
{
    track->ext_volume = 1.0f;
    track->ext_pitch = 1.0f;
    track->ext_pan = 0.0f;
    track->ext_surround_pan = 0.0f;
    track->pan_range = 1.0f;
    track->field1c = 0;
    track->field20 = 0;
    track->flag24 = true;
    track->flag25 = true;
    track->flag26 = false;
    track->flag27 = false;
    track->flag78 = false;
    track->field7c = 0;
    track->flag7a = false;
    track->flag7b = false;
    track->flag80 = false;
    track->flag81 = false;
    track->flag82 = false;
    track->flag83 = false;
    track->field84 = 0;

    for (int i = 0; i < 4; ++i) {
        func_0017e818(&track->lfo_params[i]);
        track->lfo_targets[i] = 0;
    }

    track->sweep_pitch = 0.0f;
    track->volume.InitValue(127);
    track->expression.InitValue(127);
    track->pan.InitValue(0);
    track->surround_pan.InitValue(0);
    track->velocity_range = 127;
    track->pitch_bend.InitValue(0);
    track->bend_range = 2;
    track->init_pan = 0;
    track->transpose = 0;
    track->priority = 64;
    track->porta_key = 60;
    track->porta_time = 0;
    track->attack = 0xff;
    track->decay = 0xff;
    track->sustain = 0xff;
    track->release = 0xff;
    track->env_hold = 0xff;
    track->main_send = 127;
    for (int i = 0; i < 2; ++i) {
        track->fx_send[i] = 0;
    }
    track->lpf_freq = 0.0f;
    track->biquad_type = 0;
    track->biquad_value = 0.0f;

    for (int i = 0; i < 16; ++i) {
        track->track_variables[i] = -1;
    }
}
