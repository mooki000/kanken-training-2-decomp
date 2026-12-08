#include <preinclude.h>
#include <nw/snd/snd_SoundArchive.h>
#include <nw/snd/snd_SoundArchiveLoader.h>
#include <nw/snd/snd_BankFileReader.h>
#include <nw/snd/snd_WaveArchiveFileReader.h>

/* [INFERENCE] Result of resolving the first wave archive a bank file uses. */
struct WaveArchiveLoadOut {
    unsigned int id;
    const void *file;
};

extern "C" int func_0016a708(WaveArchiveLoadOut *out,
                             bool *out_individual,
                             const void *bank_file,
                             const nw::snd::SoundArchive *archive,
                             const nw::snd::internal::SoundArchiveLoader *loader)
{
    out->file = 0;
    out->id = 0xffffffffu;
    *out_individual = false;

    nw::snd::internal::BankFileReader bank_reader(bank_file);
    const nw::snd::internal::Util::WaveIdTable *table = bank_reader.GetWaveIdTable();
    if (table == 0)
        return -2;
    if (table->GetCount() == 0)
        return 1;
    const nw::snd::internal::Util::WaveId *wave_id = table->GetWaveId(0);
    if (wave_id == 0)
        return -2;

    const void *loaded = loader->detail_GetFileAddressByItemId(wave_id->waveArchiveId);
    if (loaded == 0)
        return -1;

    /* ORIGINAL BUG: ReadWaveArchiveInfo's result is not checked; if it fails,
     * isLoadIndividual keeps its constructor value. */
    nw::snd::SoundArchive::WaveArchiveInfo info;
    archive->ReadWaveArchiveInfo(wave_id->waveArchiveId, &info);
    out->id = wave_id->waveArchiveId;
    out->file = loaded;
    *out_individual = info.isLoadIndividual;

    if (info.isLoadIndividual) {
        nw::snd::internal::WaveArchiveFileReader reader(loaded, true);
        /* ORIGINAL BUG: every iteration checks the first table entry's wave
         * instead of advancing across the table. */
        for (unsigned int i = 0; i < table->GetCount(); ++i) {
            unsigned int wave_index = wave_id->waveIndex;
            if (!reader.IsLoaded(wave_index))
                return 2;
        }
    }
    return 0;
}
