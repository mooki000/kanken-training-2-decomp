#ifndef GAME_AUDIO_VOICE_H
#define GAME_AUDIO_VOICE_H

struct ObjectPool;
struct AudioBiquadCoefficients;
struct HandleManager;
struct AudioCounter;
struct AudioLinearRamp;
struct AudioVoice;
struct PackedPointer001f15fc;
struct PoolLink;
struct ResetState001d4850;
struct ResourceState001d0164;
struct SequenceEnabledState;
struct ServiceCoordinator;
struct StreamCriticalSection;
struct StreamEvent;
struct StreamQueue;

#include "game/audio_channel.h"
#include "game/pool_list.h"
#include "game/task_pool.h"
#include "game/stream_manager.h"

#include <stdbool.h>
#include "game/functions.h"

struct AdpcmLoopState;
struct AdpcmCoefficients {
    short pairs[8][2];
};

struct AudioChannelState {
    unsigned int channel;
    unsigned short generation;
    unsigned short value06;
    unsigned int value08;
    unsigned char active;
    unsigned char mode;
    unsigned char flag0e;
    unsigned char flag0f;
    unsigned int value10;
    struct AudioBiquadCoefficients biquad;
    unsigned short flags1e;
    unsigned int sample_rate;
    float value24;
    unsigned char reserved28[4];
    unsigned int value2c;
#ifdef __cplusplus
    nn::snd::CTR::WaveBuffer *pending;
#else
    struct AudioWaveBuffer *pending;
#endif
    unsigned short value34;
    unsigned short value36;
    float value38;
    float value3c;
    float values40[10];
    float value68;
    unsigned short flags;
    unsigned char flag6e;
    unsigned char dirty;
    struct StreamMutex mutex;
    struct AdpcmCoefficients coefficients;
};

/* C address clients of driver::Voice. Only the native Voice declaration
 * owns the callable, its context and the last WaveBuffer. */
struct AudioVoiceGroup {
    AudioChannel *channels[2];
    int count;
    unsigned char reserved0c[8];
    unsigned char active;
    unsigned char flag15;
    unsigned char flag16;
    bool flag17;
    unsigned char flag18;
    unsigned char reserved19[7];
    unsigned short dirty;
    unsigned char reserved22;
    signed char mode23;
    float value24, value28;
    unsigned char option2c;
    unsigned char option2d;
    unsigned char reserved2e[2];
    float value30;
    float value34;
    float value38;
    float value3c;
    int priority;
    float value44;
    float sends[2];
    unsigned char format;
    unsigned char reserved51[7];
    struct PoolLink link;
};


struct AudioEnvelope {
    unsigned char state;
    unsigned char reserved01[3];
    float sweep;
    float attack;
    float release;
    float sustain;
    unsigned short decay;
    unsigned char reserved16[2];
    unsigned char hold;
};

struct AudioControlBase {
    unsigned char reserved00[0x14];
    float value14;
    float value18;
    float value1c;
    float value20;
    float value24;
    float value28;
    signed char mode2c;
    unsigned char reserved2d[3];
    float value30;
    unsigned char option34;
    unsigned char option35;
    unsigned char reserved36[2];
    float sends[2];
    unsigned char reserved40[0x1c];
    unsigned char flag5c;
    unsigned char reserved5d[3];
    float value60;
};

struct TaskPool;
#ifdef __cplusplus
extern "C" {
#endif

extern void func_0014e20c(struct AudioChannelState *state);
extern void func_0014e218(struct AudioChannelState *state);
extern unsigned func_001efcd8(const struct AudioChannelState *state);
extern void func_001545ec(AudioChannel *channel, int mode);
extern void func_001545f4(struct AudioChannelState *state, int mode);
extern void func_00154608(AudioChannel *channel, unsigned int value);
extern void func_00154610(struct AudioChannelState *state, unsigned int value);
extern void func_001550e0(AudioChannel *channel, const struct AdpcmCoefficients *coefficients);
extern struct TaskPool *func_00185c58(void);
extern void func_0017e764(struct TaskPool *pool, struct AudioVoiceGroup *group);
extern void func_001550e8(struct AudioChannelState *state,
                         const struct AdpcmCoefficients *coefficients);
extern const unsigned short data_0021dfcc[];
extern unsigned func_0014fe14(float value);
#ifdef __cplusplus
}
#endif


/* [INFERENCE] Match nn::os::Tick. The default constructor establishes
 * the extent and initial zero, not the signedness of a tick delta. */
struct AudioCounter {
    signed long long value;
};

struct AudioLinearRamp {
    unsigned char active, output_mode;
    /* HardwareManager +2: Channel::InitParam uses the one-byte source mode. */
    unsigned char src_type, reserved03;
    float start;
    float end;
    int duration;
    int elapsed;
};


struct SequenceEnabledState {
    unsigned char reserved00[0x34];
    unsigned char disabled;
};



struct ResourceState001d0164 {
    const void *vtable;
    unsigned field04;
    unsigned reserved08;
    unsigned char mask;
    unsigned char flags;
};



struct PackedPointer001f15fc {
    unsigned char reserved00[0x2c];
    unsigned char selector;
    unsigned char reserved2d[7];
    unsigned char *address;
};

#ifdef __cplusplus
extern "C" {
#endif
/* [INFERENCE] Converter role names. The original 0017e6c8 dispatcher supplies
 * its phase in s0 and consumes the float result for the selected slot,
 * including the identity and uncached random cases. The trailing storage is
 * retained from the initializer's observed 0x200-byte clear. */
struct GraphicsConverters {
    float (*wrap)(float phase);
    float (*curve)(float phase);
    float (*identity)(float phase);
    float (*step)(float phase);
    float (*random)(float phase);
    unsigned char reserved14[0x1ec];
};
extern struct GraphicsConverters bss_004b8440;
extern void *func_00156dac(void *storage);
extern unsigned int func_00180418(void);
extern void func_0015268c(struct AudioChannelState *state, float volume);
extern void func_00152758(struct AudioChannelState *state, float gain);
extern void func_0015510c(struct AudioChannelState *state);
extern void func_00155b24(struct AudioChannelState *state);
extern unsigned int data_00243748;
extern int func_001524ec(struct ServiceCoordinator *context, unsigned int channel);
extern int func_00152560(struct ServiceCoordinator *context, unsigned int channel);
extern void func_00145da8(struct StreamCriticalSection *critical);
extern void func_00145d3c(struct StreamCriticalSection *critical);
extern void func_00183900(struct StreamQueue *queue, struct StreamEvent *event);
extern int func_001dc390(int format);
extern unsigned func_001efcd0(const AudioChannel *channel);
extern void func_001d4850(struct ResetState001d4850 *state);
extern void func_001d0164(struct ResourceState001d0164 *state);
extern int func_00148a3c(struct ServiceCoordinator *context, unsigned value);
extern int func_001549d8(struct ServiceCoordinator *context);
extern float func_00149388(float phase);
extern void func_0014fc78(AudioChannel *channel, float volume);
extern float func_00151a1c(const struct AudioLinearRamp *ramp);
extern void func_00152610(struct AudioChannelState *state, unsigned char value);
extern void func_0014fbcc(AudioChannel *channel, int enabled);
extern void func_001525f0(AudioChannel *channel, int enabled);
extern void func_0015274c(AudioChannel *channel, float gain);
extern void func_00150124(struct AudioVoiceGroup *group);
extern unsigned func_0014fe14(float value);
extern void func_0014fbec(AudioChannel *channel, unsigned frequency);
extern void func_0015263c(AudioChannel *channel,
                          const struct AudioBiquadCoefficients *parameters);
extern void func_0014eec8(struct AudioVoiceGroup *group);
extern void func_0014f114(struct AudioVoiceGroup *group);
extern void func_00154224(struct HandleManager *array);
extern void func_0014603c(struct HandleManager *owner);
extern void func_00168cd8(struct SequenceEnabledState *state, int enabled);
extern void func_00148800(struct ServiceCoordinator *context, unsigned int value);
extern int func_00148854(struct ServiceCoordinator *context, unsigned int value);
extern int func_001488bc(struct ServiceCoordinator *context, unsigned int value);
extern int func_0014891c(struct ServiceCoordinator *context, unsigned int value);
extern int func_00148988(struct ServiceCoordinator *context, unsigned int value);
extern void func_001489e8(struct ServiceCoordinator *context, unsigned int value);
extern void func_001526e0(struct AudioChannelState *state, int mode);
extern void func_0014fc98(struct AudioChannelState *state);
extern void func_00155dec(AudioChannel *channel, int priority);
extern void func_00156484(struct HandleManager *manager,
                        AudioChannel *channel, int priority);
extern unsigned int func_00155d24(unsigned int bits);
extern void *func_001f15fc(const struct PackedPointer001f15fc *state);
extern unsigned func_001f2ef8(const struct AudioVoiceGroup *group);
#ifdef __cplusplus
}
#endif

#endif
