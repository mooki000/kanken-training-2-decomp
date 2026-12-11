/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_SoundArchiveFile.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: selected WaveArchiveInfo::GetWaveCount; body unchanged. Replaces the
 * accepted C provider. GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundArchiveFile.h>

namespace nw {
namespace snd {
namespace internal {

namespace
{
const u32 DEFAULT_WARC_WAVE_COUNT = 0;
enum WaveArchiveInfoBitFlag
{
    WAVE_ARCHIVE_INFO_STRING_ID = 0x00,
    WAVE_ARCHIVE_INFO_WAVE_COUNT
};
} // namespace


u32 SoundArchiveFile::WaveArchiveInfo::GetWaveCount() const
{
    u32 value;
    bool result = optionParameter.GetValue(&value, WAVE_ARCHIVE_INFO_WAVE_COUNT);
    if(result == false)
    {
        return DEFAULT_WARC_WAVE_COUNT;
    }
    return value;
}

} // namespace internal
} // namespace snd
} // namespace nw
