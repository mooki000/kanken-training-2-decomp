/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream include/nw/snd/snd_WaveArchiveFileReader.h
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-10-17: public header unchanged except standalone relative include paths
 * Modified 2026-12-07: retail 16-byte reader with a byte availability flag at +0xc
 *   (m_IsAvailable, [INFERENCE] name), set by the constructor (0x183c84) and tested by
 *   InitializeFileTable (0x140970), GetWaveFile (0x183bfc) and SetWaveFile (0x183bc8);
 *   IsAvailable() reads it (claude-snd overlay, reduced to what credited code uses).
 * Modified 2026-12-07: IsLoaded tests IsAvailable() before GetWaveFile, as inlined in the
 *   retail SoundArchiveLoader::LoadIndividualWave (0x183d3c) (claude-snd overlay).
 * Modified 2026-12-11: a retail default constructor (see the class).
 * GNU GPL version 3; see LICENSE.txt.
 */
#ifndef NW_SND_WAVE_ARCHIVE_FILE_READER_H_
#define NW_SND_WAVE_ARCHIVE_FILE_READER_H_

#include "snd_WaveArchiveFile.h"
#include "../ut/ut_BinaryFileFormat.h"

namespace nw { 
namespace snd { 
namespace internal {

class WaveArchiveFileReader
{
public:
    static const u32 SIGNATURE_FILE = NW_UT_MAKE_SIGWORD('C', 'W', 'A', 'R');
    static const u32 SIGNATURE_WARC_TABLE;

    // Retail: a default constructor that clears the reader. Its out-of-line copy (0x0014ee44) is the
    // element constructor of SequenceSoundPlayer's reader array (SequenceSoundPlayer() 0x0014d690);
    // [INFERENCE] defined in the class, as the copy sits with the other emitted inline constructors.
    WaveArchiveFileReader() : m_pHeader(NULL), m_pInfoBlockBody(NULL), m_pLoadTable(NULL), m_IsAvailable(false) {}
    WaveArchiveFileReader(const void* pWaveArchiveFile, bool isIndividual = false);

    void InitializeFileTable();
    bool IsAvailable() const { return m_IsAvailable; }

    u32 GetWaveFileCount() const;
    u32 GetWaveFileSize(u32 waveIndex) const;
    u32 GetWaveFileOffsetFromFileHead(u32 waveIndex) const;

    const void* GetWaveFile(u32 waveIndex) const;

    const void* SetWaveFile(u32 waveIndex, const void* pWaveFile);
    bool IsLoaded(u32 waveIndex) const
    {
        if (IsAvailable() && GetWaveFile(waveIndex) != NULL)
        {
            return true;
        }
        return false;
    }

    bool HasIndividualLoadTable() const;

private:
    struct IndividualLoadTable
    {
        const void* waveFile[1];
    };


    const void* GetWaveFileForWhole(u32 waveIndex) const
    {
        u32 offset = m_pInfoBlockBody->GetOffsetFromFileBlockBody(waveIndex);
        return ut::AddOffsetToPtr(&m_pHeader->GetFileBlock()->body, offset);
    }
    
    const void* GetWaveFileForIndividual(u32 waveIndex) const
    {
        return m_pLoadTable->waveFile[ waveIndex ];
    }

    const WaveArchiveFile::FileHeader*      m_pHeader;
    const WaveArchiveFile::InfoBlockBody*   m_pInfoBlockBody;
    IndividualLoadTable*                    m_pLoadTable;
    bool                                    m_IsAvailable;  // [INFERENCE] name; retail +0xc
};

} // namespace internal
} // namespace snd
} // namespace nw

#endif // NW_SND_WAVE_ARCHIVE_FILE_READER_H_

