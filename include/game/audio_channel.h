/* SPDX-License-Identifier: GPL-3.0-or-later
 * Project-owned declaration from retail accesses and NintendoWare4Ctr usage
 * (15ddb5632db5a6f0d2f46e3827fc78df468684bd, sources/libraries/snd/snd_Voice.cpp).
 * No SDK header consulted. This prefix ends at the state pointer; not an allocation size.
 */
#ifndef GAME_AUDIO_CHANNEL_H
#define GAME_AUDIO_CHANNEL_H

#include "game/audio_filter.h"

struct AudioChannelState;

#ifdef __cplusplus
namespace nn { namespace snd { namespace CTR {
struct WaveBuffer;
struct Voice {
    // [INFERENCE] Update (0014f114) requests run, stop and pause; Stop (001835b8) requests stop.
    enum State { STATE_PLAY, STATE_STOP, STATE_PAUSE };
#else
typedef struct AudioChannel AudioChannel;
struct AudioChannel {
#endif
    unsigned char reserved00[4];
    unsigned char mode;
    unsigned char alignment;
    unsigned char reserved06;
    unsigned char flags;
    unsigned char reserved08[4];
    struct AudioBiquadCoefficients filter;
    unsigned char reserved16[2];
    int extent;
    float volume;
    int priority;
    unsigned char reserved24[0x40];
    float gain;
    struct AudioChannelState *state;
};
#ifdef __cplusplus
} } }
typedef nn::snd::CTR::Voice AudioChannel;
#endif

/* Voice::Alloc (00153960) registers the single- and multi-channel callbacks
 * with its own address as a pointer-sized unsigned SDK cookie, not as an
 * extra Voice* parameter. In this ABI uptr is unsigned int. */
typedef void (*AudioChannelDropCallback)(AudioChannel *channel, unsigned int userArg);
#ifdef __cplusplus
extern "C" {
/* Queued-buffer notification, distinct from appending a new block. */
void func_001c5994(AudioChannel *channel, const nn::snd::CTR::WaveBuffer *buffer);
void func_001c599c(AudioChannelState *state, const nn::snd::CTR::WaveBuffer *buffer);
#endif
AudioChannel *func_00153fec(int priority, AudioChannelDropCallback callback, unsigned int userArg);
void func_001526b4(AudioChannel *channel, int mode);
void func_001829d0(AudioChannel *channel);
void func_001c59fc(AudioChannel *channel, unsigned alignment);

#ifdef __cplusplus
}
#endif
#endif
