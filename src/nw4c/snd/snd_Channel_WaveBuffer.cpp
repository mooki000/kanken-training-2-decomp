/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_Channel.cpp:374
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-12: SetBiquadFilter and a project-written retail loop-mode setter;
 * no matching name for the latter in the pinned source.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/snd/snd_Channel.h>

namespace nw { namespace snd { namespace internal { namespace driver {

void Channel::SetBiquadFilter(int type, f32 value)
{
    m_BiquadType = static_cast<u8>(type);
    m_BiquadValue = value;
}

// [INFERENCE] WaveSoundPlayer::UpdateChannel (001d59c0) passes the player's loop mode.
// Only the first descriptor of each channel is changed, not the full pair.
extern "C" void func_001d911c(Channel* channel, s8 mode)
{
    if (channel->m_pVoice != NULL)
    {
        int count = channel->m_pVoice->GetChannelCount();
        for (int i = 0; i < count; ++i)
        {
            nn::snd::CTR::WaveBuffer& buffer = channel->m_WaveBuffer[i][0];
            if (buffer.loopFlag != mode)
            {
                buffer.loopFlag = mode;
                func_001d49e8(channel->m_pVoice, i, &buffer);
            }
        }
    }
}

} } } } // namespace nw::snd::internal::driver
