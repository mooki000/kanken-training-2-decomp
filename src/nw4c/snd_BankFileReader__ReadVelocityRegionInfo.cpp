/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_BankFileReader.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: selected ReadVelocityRegionInfo with the retail checks: a reader without a
 * valid bank file (m_IsInitialized) fails, and so does a missing wave id. GNU GPL v3; see
 * LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_BankFileReader.h>

namespace nw {
namespace snd {
namespace internal {

bool BankFileReader::ReadVelocityRegionInfo(VelocityRegionInfo* info, int programNo, int key, int velocity) const
{
    if (!m_IsInitialized)
    {
        return false;
    }

    if (programNo < 0 || programNo >= m_pInfoBlockBody->GetInstrumentCount())
    {
        return false;
    }

    const BankFile::Instrument* pInstrument = m_pInfoBlockBody->GetInstrument(programNo);
    if (pInstrument == NULL)
    {
        return false;
    }

    const BankFile::KeyRegion* pKeyRegion = pInstrument->GetKeyRegion(key);
    if (pKeyRegion == NULL)
    {
        return false;
    }

    const BankFile::VelocityRegion* pVelRegion = pKeyRegion->GetVelocityRegion(velocity);
    if (pVelRegion == NULL)
    {
        return false;
    }

    const Util::WaveId* waveId = m_pInfoBlockBody->GetWaveId(pVelRegion->waveIdTableIndex);

    if (waveId == NULL || waveId->waveIndex == 0xffffffff)
    {
        return false;
    }

    info->waveArchiveId  = waveId->waveArchiveId;
    info->waveIndex  = waveId->waveIndex;

    const BankFile::RegionParameter* pRegParameter = pVelRegion->GetRegionParameter();
    if (pRegParameter == NULL)
    {
        info->originalKey = pVelRegion->GetOriginalKey();
        info->volume = pVelRegion->GetVolume();
        info->pan = pVelRegion->GetPan();
        info->pitch = pVelRegion->GetPitch();
        info->isIgnoreNoteOff = pVelRegion->IsIgnoreNoteOff();
        info->keyGroup = pVelRegion->GetKeyGroup();
        info->interpolationType = pVelRegion->GetInterpolationType();
        info->adshrCurve = pVelRegion->GetAdshrCurve();
    }
    else
    {
        info->originalKey = pRegParameter->originalKey;
        info->volume = pRegParameter->volume;
        info->pan = pRegParameter->pan;
        info->pitch= pRegParameter->pitch;
        info->isIgnoreNoteOff = pRegParameter->isIgnoreNoteOff;
        info->keyGroup = pRegParameter->keyGroup;
        info->interpolationType = pRegParameter->interpolationType;
        info->adshrCurve = pRegParameter->adshrCurve;
    }

    return true;
}

} // namespace internal
} // namespace snd
} // namespace nw
