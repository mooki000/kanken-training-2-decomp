/* SPDX-License-Identifier: GPL-3.0-only
 * Adapted from NintendoWare4Ctr (commit 15ddb5632db5a6f0d2f46e3827fc78df468684bd).
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#define NW_RELEASE
#include <preinclude.h>
#include <nw/snd/snd_FxReverb.h>

namespace nw {
namespace snd {

FxReverb::FxReverb()
    : m_Param()
    , m_pBuffer(0)
    , m_FilterSize(*m_Param.m_pFilterSize)
    , m_EarlyGain(0)
    , m_FusedGain(0)
    , m_LpfCoef1(0)
    , m_LpfCoef2(0)
    , m_FilterSizeAtInitialize()
    , m_ProcessChannelCount(4)
    , m_IsActive(false)
{
    m_EarlyLength = NN_SND_SAMPLES_PER_FRAME;
    m_EarlyPos = 0;
    m_PreDelayLength = NN_SND_SAMPLES_PER_FRAME;
    m_PreDelayPos = 0;
    for (int i = 0; i < 2; ++i)
    {
        m_CombFilterLength[i] = NN_SND_SAMPLES_PER_FRAME;
        m_CombFilterPos[i] = 0;
        m_CombFilterCoef[i] = 0;
    }
    m_AllPassFilterLength = NN_SND_SAMPLES_PER_FRAME;
    m_AllPassFilterPos = 0;
    m_AllPassFilterCoef = 0;

    for (int ch = 0; ch < 4; ++ch)
    {
        m_WorkBuffer.m_EarlyReflection[ch] = NULL;
        m_WorkBuffer.m_PreDelay[ch] = NULL;
        m_WorkBuffer.m_CombFilter[ch][0] = NULL;
        m_WorkBuffer.m_CombFilter[ch][1] = NULL;
        m_WorkBuffer.m_AllPassFilter[ch] = NULL;
        m_WorkBuffer.m_Lpf[ch] = 0;
        m_LastLpfOut[ch] = 0;
    }
}

} // namespace snd
} // namespace nw
