#include "game/audio_voice.h"
#include "game/sequence.h"
#include "game/wave2_pure_c_decls.h"

extern const struct AnimationTrackVTable data_002248a4;

static __inline void close_track(struct AnimationTrack *track)
{
    struct AudioVoice *voice;
    func_0017db3c(track);
    for (voice = track->activity.voices; voice; voice = voice->next) {
        if (voice->flag139)
            func_0017daf8(voice);
    }
    for (voice = track->activity.voices; voice; voice = voice->next)
        func_0017dae0(voice);
    track->activity.voices = 0;
    track->active = 0;
}

void *func_001d54b0(void *object)
{
    struct AnimationTrack *track = object;
    track->vtable = &data_002248a4;
    close_track(track);
    return track;
}
