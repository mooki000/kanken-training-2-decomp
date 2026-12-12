#ifndef GAME_OBJECT_MANAGER_H
#define GAME_OBJECT_MANAGER_H

struct PoolLink;
struct PoolList;
struct RegistryEntry;
struct StreamMutex;


#include <stdbool.h>
#include "game/stream_manager.h"
#include "game/frame_time.h"
#ifdef __cplusplus
#include <preinclude.h>
#include <nw/ut/ut_LinkList.h>
#include <stddef.h>
#endif


/* [INFERENCE] C clients of the SoundThread singleton (0x00185d1c). The constructor
 * 0x001807c0 initializes both lists and the performance counters through +0x204.
 * The tick sample buffer at +0x1b8 is separate from the performance data at +0x1f8
 * (0x0014b85c appends ticks; 0x0014ba3c writes performance records). */
struct SoundThreadPerfData;
struct ObjectManager {
    struct FrameTime tick_sum;
    int thread_count, dsp_cycles;
    unsigned char histogram[0x1a4];
    bool begin_calc_perf;
    struct FrameTime *samples;               /* 0x1b8 */
    int capacity, count;
    struct StreamMutex lock;                 /* 0x1c4 */
    struct PoolList frame_callbacks;
    struct PoolList active;                  /* 0x1dc */
    void (*callback)(unsigned int context);
    unsigned int callback_context;
    int core_no;
    bool running;
    bool paused;
    bool frame_sampling_enabled;
    volatile bool stopping;
    struct SoundThreadPerfData *perf_data;   /* 0x1f8 */
    int voice_requests;
    int perf_capacity, perf_count;
};

struct ResourceRecordList;
#ifdef __cplusplus
/* [INFERENCE] Independent resource-list prefix; its link is at +0x50, not
 * RegistryEntry.link and not the manager's own registry. */
struct ResourceAmountEntry {
    unsigned amount;
    unsigned char reserved04[0x4c];
    PoolLink link;
};
struct ResourceRecordList {
    unsigned reserved00;
    nw::ut::LinkList<ResourceAmountEntry, offsetof(ResourceAmountEntry, link)> records;
};
#endif

struct OperationSettings {
    unsigned value;
    unsigned char mode;
    unsigned char reserved05[3];
    unsigned duration;
};
struct OperationTransform {
    float values[6];
};
struct OperationKey {
    unsigned first;
    unsigned second;
    unsigned char mode;
};
struct Operation {
    unsigned char reserved00[0x0c];
    unsigned char active;
    unsigned char running;
    unsigned char reserved0e;
    unsigned char stopping;
    unsigned char reserved10[0x34];
    struct RegistryEntry registry_entry;
    struct RegistryEntry manager_entry;
    unsigned char reserved5c[3];
    unsigned char key_mode;
    unsigned reserved60;
    unsigned key_first;
    unsigned key_second;
    struct OperationSettings settings;
    unsigned char reserved78[0x28];
    unsigned char state;
    unsigned char reserveda1;
    unsigned char linked;
    unsigned char reserveda3[9];
    struct OperationTransform transform;
};
#ifdef __cplusplus
extern "C" {
#endif
extern void func_00150658(struct Operation *operation, const struct OperationSettings *settings,
                          const struct OperationKey *key);
extern void func_001f4e48(struct RegistryEntry *entry, unsigned first, unsigned last);
extern void func_00195ec4(struct StreamMutex *lock);
extern void func_0017e634(struct ObjectManager *manager, struct RegistryEntry *entry);
extern struct PoolLink *func_0017e640(struct ObjectManager *manager,
                                     struct RegistryEntry *entry);
extern unsigned func_0014d7a0(struct ResourceRecordList *list);
/* Exact ServiceWorker.service provider interface; concrete manager is recovered
 * only at this registration boundary. */
extern void func_00149474(void *manager);
#ifdef __cplusplus
}
#endif


#ifdef __cplusplus
extern "C" {
#endif
extern void func_001d5c10(struct Operation *operation);
#ifdef __cplusplus
}
#endif

#endif
