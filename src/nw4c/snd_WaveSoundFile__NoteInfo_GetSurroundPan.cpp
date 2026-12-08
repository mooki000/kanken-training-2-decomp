/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_WaveSoundFile.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: selected NoteInfo::GetSurroundPan; body unchanged. Replaces the accepted C
 * provider. GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_WaveSoundFile.h>

namespace nw {
namespace snd {
namespace internal {

namespace
{

enum NoteInfoBitFlag
{
    NOTE_INFO_KEY = 0x00,
    NOTE_INFO_VOLUME,
    NOTE_INFO_PAN,
    NOTE_INFO_PITCH,
    NOTE_INFO_SEND = 0x08,
    NOTE_INFO_ENVELOPE,
    NOTE_INFO_RANDOMIZER,
    NOTE_INFO_LFO
};

const s8 DEFAULT_SURROUND_PAN = 0;
} // namespace

u8 WaveSoundFile::NoteInfo::GetSurroundPan() const
{
    u32 value;
    bool result = optionParameter.GetValue(&value, NOTE_INFO_PAN);
    if (result == false)
    {
        return DEFAULT_SURROUND_PAN;
    }
    return static_cast<s8>(Util::DevideBy8bit(value, 1));
}

} // namespace internal
} // namespace snd
} // namespace nw
