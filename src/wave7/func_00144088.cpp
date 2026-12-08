#include <preinclude.h>
#include <nw/snd/snd_SoundArchive.h>

struct SoundRuntime;


extern "C" unsigned func_00144088(const SoundRuntime *runtime, const nw::snd::SoundArchive *archive)
{
    nw::snd::SoundArchive::SoundArchivePlayerInfo info;
    unsigned count = 0;
    if (archive->ReadSoundArchivePlayerInfo(&info))
        count = info.streamChannelMax;
    return count * 0xa000;
}
