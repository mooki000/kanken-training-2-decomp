/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream include/nw/snd/snd_Voice.h
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-12: [INFERENCE] retail body for this declaration.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_Voice.h>

namespace nw { namespace snd { namespace internal { namespace driver {

void Voice::AppendWaveBuffer(int channelIndex, nn::snd::CTR::WaveBuffer* buffer, bool lastFlag)
{
    func_00156398(m_pHardwareChannel[channelIndex], buffer);
    if (lastFlag)
        m_pLastWaveBuffer = buffer;
}

} } } }
