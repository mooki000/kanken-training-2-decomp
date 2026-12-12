/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_Channel.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-11 (fable-lane2, round 4): Channel::Start (0x001d94a0) alone, upstream statements with
 *   the retail differences marked "retail"; it replaces the C view src/wave18/func_001d94a0.c.
 * Modified 2026-12-12: carry the retail WaveInfo and interpolation arguments.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/snd/snd_Channel.h>

namespace nw {
namespace snd {
namespace internal {
namespace driver {

// retail: a third parameter, the start offset in samples; four LFOs
void Channel::Start(const WaveInfo& waveInfo, int length, u32 startOffset)
{
    m_Length = length;
    for (int i = 0; i < MOD_COUNT; i++)
    {
        m_Lfo[i].Reset();
    }
    m_CurveAdshr.Reset();
    m_SweepCounter = 0;

    m_pVoice->Initialize(waveInfo, startOffset);

    AppendWaveBuffer(waveInfo, startOffset);

    // retail: no pan mode / pan curve calls
    m_pVoice->SetInterpolationType(m_InterpolationType);

    m_pVoice->Start();
    m_ActiveFlag = true;
}

} // namespace driver
} // namespace internal
} // namespace snd
} // namespace nw
