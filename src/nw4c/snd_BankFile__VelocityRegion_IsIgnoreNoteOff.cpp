/* SPDX-License-Identifier: GPL-3.0-only
 * Defines a member declared in NintendoWare4Ctr upstream include/nw/snd/snd_BankFile.h (struct BankFile::VelocityRegion)
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * The pinned commit has no definition of this member. Written for this project 2026-12-07 from the
 * original's behaviour at 0x001f459c (option bit VELOCITY_REGION_INSTRUMENT_NOTE_PARAM, default
 * false), in the form of the upstream WaveSoundFile::NoteInfo accessors; replaces the accepted C
 * provider. [INFERENCE] option-bit names. GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_BankFile.h>

namespace nw {
namespace snd {
namespace internal {

namespace
{

// [INFERENCE] option bit numbers and defaults, from the original accessors.
enum VelocityRegionBitFlag
{
    VELOCITY_REGION_KEY = 0x00,
    VELOCITY_REGION_VOLUME,
    VELOCITY_REGION_PAN,
    VELOCITY_REGION_PITCH,
    VELOCITY_REGION_INSTRUMENT_NOTE_PARAM,
    VELOCITY_REGION_SEND = 0x08,
    VELOCITY_REGION_ENVELOPE,
    VELOCITY_REGION_RANDOMIZER,
    VELOCITY_REGION_LFO
};

const bool DEFAULT_IS_IGNORE_NOTE_OFF = false;
} // namespace

bool BankFile::VelocityRegion::IsIgnoreNoteOff() const
{
    u32 value;
    bool result = optionParameter.GetValue(&value, VELOCITY_REGION_INSTRUMENT_NOTE_PARAM);
    if (result == false)
    {
        return DEFAULT_IS_IGNORE_NOTE_OFF;
    }
    return (Util::DevideBy8bit(value, 0) != 0);
}

} // namespace internal
} // namespace snd
} // namespace nw
