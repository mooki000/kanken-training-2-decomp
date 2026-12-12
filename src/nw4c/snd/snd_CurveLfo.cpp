/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_CurveLfo.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-11: CurveLfoParam::Initialize and CurveLfo::Update with the retail differences marked
 *   "retail"; debug assertions omitted.
 * Modified 2026-12-12: include Reset (001d98f4) with the three retail fields.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/snd/snd_CurveLfo.h>

namespace nw {
namespace snd {
namespace internal {

void CurveLfoParam::Initialize()
{
    depth  = 0.0f;
    speed  = 6.25f;
    delay  = 0;
    range  = 1;     // Output shaping: delayed until after speed and delay (upstream: after depth).
    curve  = 0;     // retail
    phase  = 0;     // retail
}

void CurveLfo::Reset()
{
    m_Counter = 0.0f;
    m_RandomValue = 1.0f;       // retail
    m_DelayCounter = 0;
    m_IsStart = false;          // retail
    m_IsNext = false;           // retail
}

void CurveLfo::Update(int msec)
{
    if (m_DelayCounter < m_Param.delay)
    {
        if (m_DelayCounter + msec <= m_Param.delay)
        {
            m_DelayCounter += msec;
            return;
        }
        else
        {
            msec -= m_Param.delay - m_DelayCounter;
            m_DelayCounter = m_Param.delay;
        }
    }

    // retail: the counter runs only for a positive speed; the first update starts it at the phase, and
    // m_IsNext records whether this update passed the end of a period
    if (m_Param.speed > 0.0f)
    {
        if (!m_IsStart)
        {
            m_IsStart = true;
            m_Counter = m_Param.phase / 127.0f;
        }

        m_Counter += m_Param.speed * msec / 1000.0f;
        /* Output-shaping: an if/else of two stores (`m_IsNext = (m_Counter >= 1.0f);` keeps the constant 1
         * out of a register and MISMATCHes from +0x41). */
        if (m_Counter >= 1.0f)
        {
            m_IsNext = true;
        }
        else
        {
            m_IsNext = false;
        }
        m_Counter -= static_cast<int>(m_Counter);
    }
}

} // namespace internal
} // namespace snd
} // namespace nw
