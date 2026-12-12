/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_SequenceTrack.cpp
 * and sources/libraries/snd/snd_SequenceSoundPlayer.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-13: omit the debug assertion; add the retail transpose and
 *   velocity-range setters. Group the member constants as referenced by the
 *   retail player instead of generating one anonymous constant per expression.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/snd/snd_SequenceTrackSetters.h>

namespace nw {
namespace snd {
namespace internal {
namespace driver {

void SequenceTrack::SetBankIndex(int bankIndex)
{
    m_ParserTrackParam.bankIndex = static_cast<u8>(bankIndex);
}

void SequenceTrack::SetTranspose(s8 transpose)
{
    m_ParserTrackParam.transpose = transpose;
}

void SequenceTrack::SetVelocityRange(u8 range)
{
    m_ParserTrackParam.velocityRange = range;
}

extern "C" const SequenceTrackSetters data_0021df3c =
{
    &SequenceTrack::SetMute,
    &SequenceTrack::SetSilence,
    &SequenceTrack::SetVolume,
    &SequenceTrack::SetPitch,
    &SequenceTrack::SetPan,
    &SequenceTrack::SetSurroundPan,
    &SequenceTrack::SetLpfFreq,
    &SequenceTrack::SetBiquadFilter,
    &SequenceTrack::SetPanRange,
    &SequenceTrack::SetBankIndex,
    &SequenceTrack::SetTranspose,
    &SequenceTrack::SetVelocityRange
};

} // namespace driver
} // namespace internal
} // namespace snd
} // namespace nw
