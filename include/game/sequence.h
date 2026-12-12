#ifndef GAME_SEQUENCE_H
#define GAME_SEQUENCE_H

#include "game/audio_voice.h"

/* [INFERENCE] The wave player's callback context keeps its voice at +0x9c.
 * Sequence players and sequence tracks use the native nw::snd declarations. */
struct VoiceCallbackState {
    unsigned char reserved00[0x9c];
    struct AudioVoice *voice;
};

#ifdef __cplusplus
extern "C" {
#endif
extern void func_00155148(struct AudioVoiceGroup *group, int mode);
extern void func_0017daf8(struct AudioVoice *voice);
extern void func_0017dae0(struct AudioVoice *voice);
extern void func_00141594(const unsigned int *handle, unsigned int *out);
extern void func_00144960(void *const *value, void **out);
extern void func_0014f7d8(const unsigned int *value, unsigned int *out);
extern void func_001d5bf4(struct AudioVoice *voice, int event, void *context);
#ifdef __cplusplus
}
#endif

#endif
