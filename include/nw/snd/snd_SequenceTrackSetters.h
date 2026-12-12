/* SPDX-License-Identifier: GPL-3.0-only
 * Retail track command member pointers, reconstructed 2026-12-13.
 * GNU GPL version 3; see LICENSE.txt.
 */
#ifndef NW_SND_SEQUENCE_TRACK_SETTERS_H_
#define NW_SND_SEQUENCE_TRACK_SETTERS_H_

#include "snd_SequenceTrack.h"

namespace nw {
namespace snd {
namespace internal {
namespace driver {

// [INFERENCE] Name for the shared group of constants, not a second dispatch
// object. Each command takes one SequenceTrack member pointer from this group.
struct SequenceTrackSetters
{
    void (SequenceTrack::*mute)(SeqMute);
    void (SequenceTrack::*silence)(bool, int);
    void (SequenceTrack::*volume)(float);
    void (SequenceTrack::*pitch)(float);
    void (SequenceTrack::*pan)(float);
    void (SequenceTrack::*surroundPan)(float);
    void (SequenceTrack::*lpfFreq)(float);
    void (SequenceTrack::*biquadFilter)(int, float);
    void (SequenceTrack::*panRange)(float);
    void (SequenceTrack::*bankIndex)(int);
    void (SequenceTrack::*transpose)(s8);
    void (SequenceTrack::*velocityRange)(u8);
};

extern "C" const SequenceTrackSetters data_0021df3c;

} // namespace driver
} // namespace internal
} // namespace snd
} // namespace nw

#endif // NW_SND_SEQUENCE_TRACK_SETTERS_H_
