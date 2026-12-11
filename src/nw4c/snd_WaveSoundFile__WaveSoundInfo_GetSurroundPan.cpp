/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_WaveSoundFile.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: selected WaveSoundInfo::GetSurroundPan; body unchanged except the bit list
 * names the retail bit 2. Replaces the accepted C provider. GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_WaveSoundFile.h>

namespace nw {
namespace snd {
namespace internal {

namespace
{

enum WaveSoundInfoBitFlag
{
    WAVE_SOUND_INFO_PAN = 0x00,
    WAVE_SOUND_INFO_PITCH,
    WAVE_SOUND_INFO_FILTER, // [INFERENCE] retail bit 2 (absent upstream)
    WAVE_SOUND_INFO_SEND = 0x08,
    WAVE_SOUND_INFO_ENVELOPE,
    WAVE_SOUND_INFO_RANDOMIZER
};

const s8 DEFAULT_SURROUND_PAN = 0;
} // namespace

s8 WaveSoundFile::WaveSoundInfo::GetSurroundPan() const
{
    u32 value;
    bool result = optionParameter.GetValue(&value, WAVE_SOUND_INFO_PAN);
    if (result == false)
    {
        return DEFAULT_SURROUND_PAN;
    }
    return static_cast<s8>(Util::DevideBy8bit(value, 1));
}

} // namespace internal
} // namespace snd
} // namespace nw
