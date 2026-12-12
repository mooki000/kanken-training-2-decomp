/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_Voice.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-11: Voice::SetLpfFreq and Voice::SetMainSend with the retail differences marked
 *   "retail"; Voice::SetBiquadFilter (declared in the pinned snd_Voice.h, not defined in the pinned
 *   snd_Voice.cpp) is written for this project from the original's behaviour (0x001500bc).
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/snd/snd_Voice.h>
#include <nw/ut/ut_Inlines.h>
#include <nn/math.h>

namespace nw {
namespace snd {
namespace internal {
namespace driver {

void Voice::SetLpfFreq(f32 freq)
{
    if (freq == m_LpfFreq)
    {
        return;
    }

    m_LpfFreq = freq;
    m_SyncFlag |= UPDATE_LPF;       // retail (3.7.4: UPDATE_MIX)
}

void Voice::SetMainSend(f32 send)
{
    send += 1.0f;
    // retail: only the lower bound (3.7.4: ut::Clamp(send, 0.0f, 1.0f))
    if (send < 0.0f)
    {
        send = 0.0f;
    }

    if (send == m_MainSend)
    {
        return;
    }

    m_MainSend = send;
    m_SyncFlag |= UPDATE_MIX;
}

void Voice::SetBiquadFilter(int type, f32 value)
{
    /* Output-shaping: nn::math::Clamp (include/nn/math.h, a plain template), as in the accepted
     * RenderContext::ActivateFog (src/nw4c/gfx/gfx_RenderContext_ActivateFog.cpp); nw::ut::Clamp (inline) compares the float with 1.0f as an integer and
     * MISMATCHes from +0x0. */
    value = nn::math::Clamp(value, 0.0f, 1.0f);

    bool isUpdate = false;
    if (type != m_BiquadType)
    {
        m_BiquadType = static_cast<u8>(type);
        isUpdate = true;
    }
    if (value != m_BiquadValue)
    {
        m_BiquadValue = value;
        isUpdate = true;
    }

    if (isUpdate)
    {
        m_SyncFlag |= UPDATE_BIQUAD;
    }
}

} // namespace driver
} // namespace internal
} // namespace snd
} // namespace nw
