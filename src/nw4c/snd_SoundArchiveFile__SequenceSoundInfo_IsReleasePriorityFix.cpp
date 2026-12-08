/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_SoundArchiveFile.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: selected SequenceSoundInfo::IsReleasePriorityFix; body unchanged. Replaces
 * the accepted C provider. GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundArchiveFile.h>

namespace nw {
namespace snd {
namespace internal {

namespace
{
const u8 DEFAULT_CHANNEL_PRIORITY = 64;
enum SequenceSoundInfoBitFlag
{
    SEQ_SOUND_INFO_START_OFFSET = 0x00,
    SEQ_SOUND_INFO_PRIORITY
};
} // namespace


bool SoundArchiveFile::SequenceSoundInfo::IsReleasePriorityFix() const
{
    u32 value;
    bool result = optionParameter.GetValue(&value, SEQ_SOUND_INFO_PRIORITY);
    if(result == false)
    {
        // ORIGINAL BUG: the absent-option default is the channel-priority default (64), which
        // converts to true.
        return DEFAULT_CHANNEL_PRIORITY;
    }
    if(Util::DevideBy8bit(value, 1) > 0) return true;
    return false;
}

} // namespace internal
} // namespace snd
} // namespace nw
