/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_SoundArchiveFile.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: selected SequenceSoundInfo::GetStartOffset; body unchanged. Replaces the
 * accepted C provider. GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundArchiveFile.h>

namespace nw {
namespace snd {
namespace internal {

namespace
{
const u32 DEFAULT_SEQ_START_OFFSET = 0;
enum SequenceSoundInfoBitFlag
{
    SEQ_SOUND_INFO_START_OFFSET = 0x00,
    SEQ_SOUND_INFO_PRIORITY
};
} // namespace


u32 SoundArchiveFile::SequenceSoundInfo::GetStartOffset() const
{
    u32 value;
    bool result = optionParameter.GetValue(&value, SEQ_SOUND_INFO_START_OFFSET);
    if(result == false)
    {
        return DEFAULT_SEQ_START_OFFSET;
    }
    return value;
}

} // namespace internal
} // namespace snd
} // namespace nw
