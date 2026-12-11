/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_WaveSoundFile.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: selected NoteInfo::GetAdshrCurve; the file-local DEFAULT_ADSHR_CURVE is the
 * shared WaveSoundFile::DEFAULT_ADSHR_CURVE (retail object 0x0024380a, also returned by
 * WaveSoundInfo::GetAdshrCurve). Replaces the accepted C provider. GNU GPL v3; see LICENSE.txt.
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


} // namespace

const AdshrCurve& WaveSoundFile::NoteInfo::GetAdshrCurve() const
{
    u32 offsetToReference;
    bool result = optionParameter.GetValue(&offsetToReference, NOTE_INFO_ENVELOPE);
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
