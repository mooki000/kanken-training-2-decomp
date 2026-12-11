/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_Util.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-08: selected Util::IsLoadedWaveArchive(bankFile, arc, mgr) (upstream
 *   snd_Util.cpp:656) in the retail form of 0x0016a708. Retail differences, all evidenced by the
 *   matched bytes: two leading out parameters, the archive's LoadItemInfo (reset to its defaults,
 *   then set to the wave archive id and address) and its isLoadIndividual flag; an int status
 *   instead of bool (-2 no wave id table or no first wave id, 1 empty table, -1 wave archive not
 *   loaded, 2 an individual wave not loaded, 0 loaded); BankFileReader::GetWaveIdTable returns a
 *   pointer that is tested for NULL, and an empty table is tested before GetWaveId(0). The
 *   assertion on ReadWaveArchiveInfo is empty in this build. [INFERENCE] out-parameter names.
 *   GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_Util.h>
#include <nw/snd/snd_SoundArchive.h>
#include <nw/snd/snd_SoundArchiveLoader.h>
#include <nw/snd/snd_BankFileReader.h>
#include <nw/snd/snd_WaveArchiveFileReader.h>

namespace nw {
namespace snd {
namespace internal {

int Util::IsLoadedWaveArchive(LoadItemInfo* loadedWarc, bool* isLoadIndividual,
    const void* bankFile, const SoundArchive& arc, const SoundArchiveLoader& mgr)
{
    *loadedWarc = LoadItemInfo();
    *isLoadIndividual = false;

    BankFileReader bankFileReader(bankFile);
    const Util::WaveIdTable* table = bankFileReader.GetWaveIdTable();
    if(table == NULL)
    {
        return -2;
    }
    if(table->GetCount() == 0)
    {
        return 1;
    }

    const Util::WaveId* pWaveId = table->GetWaveId(0);
    if(pWaveId == NULL)
    {
        return -2;
    }
    const void* waveArchiveFile = mgr.detail_GetFileAddressByItemId(pWaveId->waveArchiveId);
    if(waveArchiveFile == NULL)
    {
        return -1;
    }

    // The result is not tested; upstream only asserts it (empty NW_ASSERTMSG in this build).
    // On a failed read the file reader writes nothing, so warcInfo keeps its constructor
    // defaults (isLoadIndividual false) unless the parameters hook writes it.
    // Not marked ORIGINAL BUG: [INFERENCE] both callers pass the archive through which mgr
    // has just resolved the same id above, so a failed read is not expected here.
    SoundArchive::WaveArchiveInfo warcInfo;
    bool isReadWarcInfo = arc.ReadWaveArchiveInfo(pWaveId->waveArchiveId, &warcInfo);
    NW_ASSERTMSG(isReadWarcInfo, "WARC(%08x) is invalid.", pWaveId->waveArchiveId);
    loadedWarc->itemId = pWaveId->waveArchiveId;
    loadedWarc->address = waveArchiveFile;
    *isLoadIndividual = warcInfo.isLoadIndividual;

    if(warcInfo.isLoadIndividual)
    {
        WaveArchiveFileReader reader(waveArchiveFile, true);
        // ORIGINAL BUG: as upstream, every pass tests the first table entry's wave
        // (pWaveId is not advanced), so a bank whose first wave is loaded is reported as
        // loaded even when one of its other waves in an individually loaded archive is not.
        for (u32 i = 0; i < table->GetCount(); i++)
        {
            if(!reader.IsLoaded(pWaveId->waveIndex))
            {
                return 2;
            }
        }
    }
    return 0;
}

} // namespace internal
} // namespace snd
} // namespace nw
