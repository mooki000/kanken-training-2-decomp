/* SPDX-License-Identifier: GPL-3.0-only
 * Defines a member this project adds to include/nw/snd/snd_WaveSoundFile.h (struct WaveSoundFile::WaveSoundInfo),
 * a modified copy of the NintendoWare4Ctr upstream header at
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd (which does not declare this member)
 * Written for this project 2026-12-07 from the original's behaviour at 0x001f1a80: byte 2 of option
 * bit 2, default 0, in the form of the upstream WaveSoundInfo::GetPan; replaces the accepted C
 * provider. [INFERENCE] member name. GNU GPL v3; see LICENSE.txt.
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

const u8 DEFAULT_BIQUAD_VALUE = 0; // [INFERENCE] name
} // namespace

u8 WaveSoundFile::WaveSoundInfo::GetBiquadValue() const
{
    u32 value;
    bool result = optionParameter.GetValue(&value, WAVE_SOUND_INFO_FILTER);
    if (result == false)
    {
        return DEFAULT_BIQUAD_VALUE;
    }
    return Util::DevideBy8bit(value, 2);
}

} // namespace internal
} // namespace snd
} // namespace nw
