/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream include/nw/snd/snd_BankFileReader.h
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-10-17: public header unchanged except standalone relative include paths
 * Modified 2026-12-07: retail layout (12-byte reader with validity flag; GetWaveIdTable
 *   returns NULL for an unread file), evidenced by 0x00185a6c and LoadBank's stack frame;
 *   Initialize (0x0015276c).
 * GNU GPL version 3; see LICENSE.txt.
 */
#ifndef NW_SND_BANK_FILE_READER_H_
#define NW_SND_BANK_FILE_READER_H_

#include "snd_Global.h"
#include "snd_BankFile.h"
#include "../ut/ut_BinaryFileFormat.h"

namespace nw { 
namespace snd { 
namespace internal {

struct VelocityRegionInfo
{
    u32 waveArchiveId;
    u32 waveIndex;

    f32 pitch;
    AdshrCurve adshrCurve;

    u8 originalKey;
    u8 volume;
    u8 pan;
    bool isIgnoreNoteOff;
    u8 keyGroup;
    u8 interpolationType;
};

class BankFileReader
{
public:
    static const u32 SIGNATURE_FILE = NW_UT_MAKE_SIGWORD('C', 'B', 'N', 'K');

    BankFileReader(const void* bankFile);
    // Retail out-of-line initialisation (0x0015276c). [INFERENCE] name
    void Initialize(const void* bankFile);

    bool ReadVelocityRegionInfo(VelocityRegionInfo* info,int programNo,int key,int velocity) const;

    // Retail: returns NULL while the reader holds no valid bank file (0x00185a6c).
    const Util::WaveIdTable* GetWaveIdTable() const;

    int GetInstrumentCount() const { return m_pInfoBlockBody->GetInstrumentCount(); }
    
private:
    const BankFile::FileHeader*     m_pHeader;
    const BankFile::InfoBlockBody*  m_pInfoBlockBody;
    bool                            m_IsInitialized; // retail +0x08 validity byte [INFERENCE] name
};

} // namespace internal
} // namespace snd
} // namespace nw

#endif // NW_SND_BANK_FILE_READER_H_

