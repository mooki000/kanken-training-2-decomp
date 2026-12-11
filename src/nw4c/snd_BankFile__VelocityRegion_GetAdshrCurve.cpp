/* SPDX-License-Identifier: GPL-3.0-only
 * Defines a member declared in NintendoWare4Ctr upstream include/nw/snd/snd_BankFile.h (struct BankFile::VelocityRegion)
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * The pinned commit has no definition of this member. Written for this project 2026-12-07 from the
 * original's behaviour at 0x001f4538 (option bit 9 holds the offset of a reference to the envelope,
 * default BankFile::DEFAULT_ADSHR_CURVE, retail object 0x002437f8), in the form of the upstream
 * WaveSoundFile::NoteInfo::GetAdshrCurve; replaces the accepted C provider. [INFERENCE] option-bit
 * name. GNU GPL v3; see LICENSE.txt.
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


} // namespace

const AdshrCurve& BankFile::VelocityRegion::GetAdshrCurve() const
{
    u32 offsetToReference;
    bool result = optionParameter.GetValue(&offsetToReference, VELOCITY_REGION_ENVELOPE);
    if (result == false)
    {
        return DEFAULT_ADSHR_CURVE;
    }

    const Util::Reference& ref = *reinterpret_cast<const Util::Reference*>(ut::AddOffsetToPtr(this, offsetToReference));
    return *reinterpret_cast<const AdshrCurve*>(ut::AddOffsetToPtr(&ref, ref.offset));
}

} // namespace internal
} // namespace snd
} // namespace nw
