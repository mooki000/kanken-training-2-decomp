/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_WaveSoundFile.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: selected WaveSoundInfo::GetAdshrCurve; the file-local DEFAULT_ADSHR_CURVE is
 * the shared WaveSoundFile::DEFAULT_ADSHR_CURVE (retail object 0x0024380a). Replaces the accepted C
 * provider. GNU GPL v3; see LICENSE.txt.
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


} // namespace

const AdshrCurve& WaveSoundFile::WaveSoundInfo::GetAdshrCurve() const
{
    u32 offsetToReference;
    bool result = optionParameter.GetValue(&offsetToReference, WAVE_SOUND_INFO_ENVELOPE);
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
