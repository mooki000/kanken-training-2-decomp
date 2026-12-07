#ifndef GAME_TASK_RUNTIME_H
#define GAME_TASK_RUNTIME_H
#include "game/synchronization.h"
#include "game/waitable_handle.h"

/* [INFERENCE] One address-rooted runtime; activity slots and submission words
 * are independently used by the all-slots query and task submission routine. */
struct AnimatedObject;
struct SoundStarter;
struct SoundTrack;
struct PlaybackHandle {
    struct AnimatedObject *object;
};
struct S10e664 {
    char pad[0x1c];
    int x1c;
};
struct S10e670 {
    unsigned char reserved00[0x30];
    unsigned state;
};
struct RuntimeActiveSlot {
    int identifier;
    struct SoundTrack **track;
};
struct W24eSoundLoadContext;
struct RegionHeapOwner;
/* [INFERENCE] Four independent playback records occupy the previously
 * unrecovered +0x2f680 region, before the prepared sound/heap fields. */
struct RuntimePlaybackChannel {
    int resource;
    struct PlaybackHandle *handle;
};
struct RuntimeBgmControl {
    int bgm_id;
    struct PlaybackHandle *bgm_handle;
    struct S10e670 bgm_worker_a;
    unsigned char reserved3c[0x13c - 0x3c];
    int bgm_flag_a;
    unsigned char reserved140[0x1b960 - 0x140];
    struct S10e664 bgm_worker_b;
    unsigned char reserved1b980[0x1b9d0 - 0x1b980];
    int bgm_flag_b;
};
struct TaskRuntime {
    unsigned active;
    unsigned reserved04;
    int tag_count;
    int tags[64];
    struct RuntimeBgmControl bgm;
    unsigned char reserved1bae0[0x2f600 - 0x1bae0];
    struct RuntimeActiveSlot slots[16];
    struct RuntimePlaybackChannel channels[4];
    unsigned reserved2f6a0;
    struct SoundStarter *starter;
    struct W24eSoundLoadContext *sound;
    struct RegionHeapOwner *heap;
    unsigned char reserved2f6b0[0x2f6c8 - 0x2f6b0];
    unsigned worker0_ready, worker0_pending;       /* +0x2f6c8 */
    int worker0_exiting;                           /* +0x2f6d0 */
    unsigned char reserved2f6d4[0x306e8 - 0x2f6d4];
    unsigned init_ready, init_pending;             /* +0x306e8 */
    int init_exiting;                              /* +0x306f0 */
    unsigned char reserved306f4[0x31708 - 0x306f4];
    unsigned ready, pending;
    int exiting;
    struct WaitableHandle loader_thread;           /* +0x31714 */
    unsigned reserved3171c;
    unsigned char loader_stack[0x1000];            /* +0x31720 */
    struct SignalState signal;
    unsigned values[48];
    int write_index;
    int read_index;
    int release_marker;
};
#ifdef __cplusplus
extern "C" {
#endif
extern struct TaskRuntime bss_0029f540;
extern void func_0010a704(void *argument, void *context);
extern int func_0015e2b8(int index);
extern void func_00138cdc(struct RegionHeapOwner *owner);
extern void func_00138d30(struct RegionHeapOwner *owner, int count);
extern int func_0015e320(unsigned slot, unsigned resource);
extern void func_0010e664(struct S10e664 *s);
extern void func_0010e670(struct S10e670 *object);
extern void func_0010e3a0(struct SoundStarter *starter);
#ifdef __cplusplus
}
#endif

#endif
