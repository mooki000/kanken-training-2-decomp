#include <preinclude.h>
#include <nw/snd/snd_SoundArchive.h>
#include <nw/snd/snd_SoundArchiveLoader.h>
#include <nw/snd/snd_SoundDataManager.h>

/* [INFERENCE] 0x001d860c is the retail nw::snd::SequenceSound::LoadInfo constructor. It keeps its
 * address name: the native class cannot be defined here (snd_SequenceSound.h does not compile in
 * this project), and the retail record is not the pinned aggregate {arc, mgr, seq, banks}: it keeps
 * one pointer per bank and a fifth pointer whose type is not recovered (SoundWaveInfo, an opaque
 * project tag). SoundPreparationParameters is the inherited project stand-in for that record
 * (listed in known issues); it carries no names.json identity. The function returns the record,
 * as a constructor returns `this`. Its sole caller 0x001d1c94 passes the SoundArchivePlayer's
 * archive and SoundDataManager and LoadItemInfo records. */
struct SoundWaveInfo;

struct SoundPreparationParameters {
    const nw::snd::SoundArchive *arc;
    const nw::snd::SoundDataManager *mgr;
    const nw::snd::internal::LoadItemInfo *seq;
    const nw::snd::internal::LoadItemInfo *banks[4];
    const SoundWaveInfo *wave_info;
};

extern "C" SoundPreparationParameters *func_001d860c(SoundPreparationParameters *params,
    const nw::snd::SoundArchive *arc, const nw::snd::SoundDataManager *mgr,
    const nw::snd::internal::LoadItemInfo *seq, const nw::snd::internal::LoadItemInfo *banks,
    const SoundWaveInfo *wave_info)
{
    params->arc = arc;
    params->mgr = mgr;
    params->seq = seq;
    params->wave_info = wave_info;
    for (unsigned i = 0; i < 4; ++i)
        params->banks[i] = banks + i;
    return params;
}
