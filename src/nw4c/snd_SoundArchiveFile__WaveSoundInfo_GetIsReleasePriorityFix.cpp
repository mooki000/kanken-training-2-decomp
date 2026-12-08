/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_SoundArchiveFile.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: selected WaveSoundInfo::GetIsReleasePriorityFix; body unchanged. Replaces
 * the accepted C provider. GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundArchiveFile.h>

namespace nw {
namespace snd {
namespace internal {

namespace
{
const u8 DEFAULT_IS_RELEASE_PRIORITY_FIX = 0;
enum WaveSoundInfoBitFlag
{
    WAVE_SOUND_INFO_PRIORITY = 0x00
};
} // namespace


u8 SoundArchiveFile::WaveSoundInfo::GetIsReleasePriorityFix() const
{
    u32 value;
    bool result = optionParameter.GetValue(&value, WAVE_SOUND_INFO_PRIORITY);
    if(result == false)
    {
        return DEFAULT_IS_RELEASE_PRIORITY_FIX;
    }
    return Util::DevideBy8bit(value, 1);
}

} // namespace internal
} // namespace snd
} // namespace nw
