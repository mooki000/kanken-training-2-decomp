#ifndef GAME_SOUND_CACHE_REGISTRATION_H
#define GAME_SOUND_CACHE_REGISTRATION_H
#include "game/functions.h"
#include "game/input.h"
#include "game/screen.h"

/* [INFERENCE] One slot of the component: an eight-byte allocation (the
 * constructor 0x001b4f58 requests 8 bytes and clears the event pointer under
 * the allocation's null test, a constructor as WidgetSlot's). The accepted
 * readers use only the event pointer; the second word is not witnessed. */
struct SoundCacheSlot {
    struct ResourceEvent *object;
    unsigned reserved04;
#ifdef __cplusplus
    SoundCacheSlot() : object(0) {}
#endif
};

struct SoundResourceCache {
    struct WidgetController controller;
    struct SoundCacheSlot *slots[10];
    /* [INFERENCE] Built by the constructor with TouchSample's construction
     * (pointer state and zero rectangle only; game/input.h), not with
     * InputSnapshot's. */
    struct TouchSample *inputs[7];
    unsigned enabled;
    int current;
    int count;
    int previous;
};
#ifdef __cplusplus
extern "C" {
#endif
extern struct SoundResourceCache bss_00246ae8;
extern volatile unsigned data_0023ecec;
extern struct SoundResourceCache *func_001b4f58(struct SoundResourceCache *cache);
extern void func_001b501c(struct SoundResourceCache *cache);
/* Erased registration: this exact destructor type is neither stored nor invoked. */
extern void register_sound_resource_cache_cleanup(struct SoundResourceCache *cache,
    void (*destroy)(struct SoundResourceCache *), void (*image_base)(void));
#ifdef __cplusplus
}
#endif
#endif
