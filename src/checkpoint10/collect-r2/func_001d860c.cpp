#include <preinclude.h>
#include <nw/snd/snd_SoundArchive.h>
#include <nw/snd/snd_SoundArchiveLoader.h>
#include <nw/snd/snd_SoundDataManager.h>

/* [INFERENCE] Project stand-in for the retail nw::snd::SequenceSound::LoadInfo constructor
 * (upstream snd_SequenceSound.h declares LoadInfo as an aggregate {arc, mgr, seq, banks}; the
 * class cannot be defined here because snd_SequenceSound.h does not compile in this project).
 * The retail record keeps one pointer per bank and a fifth pointer whose type is not recovered
 * (SoundWaveInfo, an opaque project tag). Its sole caller 0x001d1c94 passes the
 * SoundArchivePlayer's archive and SoundDataManager and LoadItemInfo records. */
struct SoundWaveInfo;

struct SoundPreparationParameters {
    SoundPreparationParameters(const nw::snd::SoundArchive *arc,
        const nw::snd::SoundDataManager *mgr, const nw::snd::internal::LoadItemInfo *seq,
        const nw::snd::internal::LoadItemInfo *banks, const SoundWaveInfo *wave_info);
    const nw::snd::SoundArchive *arc;
    const nw::snd::SoundDataManager *mgr;
    const nw::snd::internal::LoadItemInfo *seq;
    const nw::snd::internal::LoadItemInfo *banks[4];
    const SoundWaveInfo *wave_info;
};

SoundPreparationParameters::SoundPreparationParameters(
    const nw::snd::SoundArchive *arc, const nw::snd::SoundDataManager *mgr,
    const nw::snd::internal::LoadItemInfo *seq, const nw::snd::internal::LoadItemInfo *banks,
    const SoundWaveInfo *wave_info)
    : arc(arc), mgr(mgr), seq(seq), wave_info(wave_info)
{
    for (unsigned i = 0; i < 4; ++i)
        this->banks[i] = banks + i;
}
