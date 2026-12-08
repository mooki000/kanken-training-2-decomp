/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_WaveSoundFileReader.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: selected ReadWaveSoundInfo with the retail additions: from file version
 * 0x01000100 the three option-bit-2 fields (lpfFreq, biquadType, biquadValue) are read, else they
 * default to 64, 0 and 0 (written with the jumps of the accepted C provider, which reproduce the
 * original block layout). ORIGINAL BUG: as upstream, a failed GetWaveSoundData lookup is not
 * checked before use. Replaces the accepted C provider. GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_WaveSoundFileReader.h>

namespace nw {
namespace snd {
namespace internal {

bool WaveSoundFileReader::ReadWaveSoundInfo(WaveSoundInfo* dst, u32 index) const
{
    NW_NULL_ASSERT(m_pInfoBlockBody)
    NW_NULL_ASSERT(dst);

    // ORIGINAL BUG: GetWaveSoundData yields a null reference for an index out of range,
    // which is used unchecked.
    const WaveSoundFile::WaveSoundInfo& src = m_pInfoBlockBody->GetWaveSoundData(index).GetWaveSoundInfo();

    dst->pitch = src.GetPitch();
    dst->pan = src.GetPan();
    dst->surroundPan = src.GetSurroundPan();
    src.GetSendValue(&dst->mainSend, dst->fxSend, AUX_BUS_NUM);
    dst->adshr = src.GetAdshrCurve();
    // The original places the defaults after the return and shares the final store; this
    // control flow reproduces that layout.
    u8 biquadValue;
    if (m_pHeader->header.version < 0x01000100)
    {
        goto useDefaults;
    }
    dst->lpfFreq = src.GetLpfFreq();
    dst->biquadType = src.GetBiquadType();
    biquadValue = src.GetBiquadValue();
store:
    dst->biquadValue = biquadValue;
    return true;
useDefaults:
    biquadValue = 0;
    dst->lpfFreq = 64;
    dst->biquadType = biquadValue;
    goto store;
}

} // namespace internal
} // namespace snd
} // namespace nw
