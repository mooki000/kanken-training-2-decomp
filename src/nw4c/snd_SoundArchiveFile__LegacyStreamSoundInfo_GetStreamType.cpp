/* SPDX-License-Identifier: GPL-3.0-only
 * Defines a member this project adds to include/nw/snd/snd_SoundArchiveFile.h (struct SoundArchiveFile::LegacyStreamSoundInfo),
 * a modified copy of the NintendoWare4Ctr upstream header at
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd (which does not declare this member)
 * Written for this project 2026-12-07 from the original's behaviour at 0x001f2374 (option bit
 * STREAM_SOUND_INFO_STREAM_TYPE, default 1), in the form of the upstream SoundArchiveFile option
 * accessors. Replaces the accepted C provider. [INFERENCE] member and bit names. GNU GPL v3; see
 * LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundArchiveFile.h>

namespace nw {
namespace snd {
namespace internal {

namespace
{
// [INFERENCE] option bits of LegacyStreamSoundInfo, from the original accessors.
enum LegacyStreamSoundInfoBitFlag
{
    STREAM_SOUND_INFO_STREAM_TYPE = 0x00,   // byte 0 stream type, byte 1 loop flag
    STREAM_SOUND_INFO_LOOP_START,
    STREAM_SOUND_INFO_LOOP_END
};
const u8 DEFAULT_STREAM_TYPE = 1;
} // namespace

u8 SoundArchiveFile::LegacyStreamSoundInfo::GetStreamType() const
{
    u32 value;
    bool result = optionParameter.GetValue(&value, STREAM_SOUND_INFO_STREAM_TYPE);
    if(result == false)
    {
        return DEFAULT_STREAM_TYPE;
    }
    return Util::DevideBy8bit(value, 0);
}

} // namespace internal
} // namespace snd
} // namespace nw
