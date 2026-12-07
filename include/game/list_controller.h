#ifndef GAME_LIST_CONTROLLER_H
#define GAME_LIST_CONTROLLER_H

#include <stdbool.h>
#include <stdint.h>
#include "game/input.h"
#include "game/runtime.h"
#include "game/screen.h"

struct W6ListVec2 {
    float x;
    float y;
#ifdef __cplusplus
    /* [INFERENCE] callee identity: inlined by armlink; bound to 0x0018f7f0
     * (empty BX LR) in config/names.json to model erased member-destructor NOPs
     * at func_001e8810+0xc8 and +0xd4. Historical destructor identity and call
     * provenance are not independently recoverable from the erased NOP bytes. */
    ~W6ListVec2();
#endif
};

/* Unified component03 (bss_002444c0, getter func_001e8a38, ctor func_001e8b10)
 * item: sizeof == 0x30 (operator new(0x30) in func_001748ec).
 * Merges W6ListItem, AnimationChild, InputItem, and W22UiItem with zero overlap. */
struct W6ListItem {
    struct ResourceEvent *object;       /* +0x00 (initial subobject BoundDisplayObject::base) */
    const struct NameTable *table;      /* +0x04 */
    short label_index;                  /* +0x08 */
    short id;                           /* +0x0a */
    unsigned short flags;               /* +0x0c */
    signed char behavior;               /* +0x0e */
    signed char countdown;              /* +0x0f */
    signed char frame;                  /* +0x10 */
    signed char saved_frame;            /* +0x11 */
    short value;                        /* +0x12 */
    unsigned parameter;                 /* +0x14 */
    float float_value;                  /* +0x18 */
    struct W6ListVec2 base_position;    /* +0x1c..+0x23 */
    struct W6ListVec2 current_position; /* +0x24..+0x2b */
    struct InputRectangle *hit_bounds;  /* +0x2c */
#ifdef __cplusplus
    ~W6ListItem();
    static void operator delete(void *allocation);
#endif
};

/* Unified component03 group: sizeof == 0xb8 (operator new(0xb8) in func_001e8b10).
 * Merges W6ListGroup, Animation, InputGroup, AnimatedWidget, and FlaggedEntry. */
struct W6ListGroup {
    unsigned int flags;                 /* +0x00 */
    int count;                          /* +0x04 */
    struct W6ListItem **items;          /* +0x08 */
    struct PointerState pointer;        /* +0x0c..+0x2f */
    struct InputRectangle clip_rect;    /* +0x30..+0x3f */
    struct InputRectangle bounds;       /* +0x40..+0x4f */
    float position[2];                  /* +0x50..+0x57 */
    float displacement[2];              /* +0x58..+0x5f */
    float effective[2];                 /* +0x60..+0x67 */
    float base[2];                      /* +0x68..+0x6f */
    float velocity[2];                  /* +0x70..+0x77 */
    int mode;                           /* +0x78 */
    int selected;                       /* +0x7c */
    int preserve_selected;              /* +0x80 */
    struct MotionState motion;          /* +0x84..+0xb7 */
};

/* Unified component03 controller: sizeof == 0x78 (bss_002444c0).
 * Merges W6ListController, AnimationOwner, InputOwner, MotionScreen, and FlaggedEntryArray. */
struct W6ListController {
    unsigned reserved00[8];             /* +0x00..+0x1f */
    struct W6ListGroup *lists[20];      /* +0x20..+0x6f */
    unsigned char reserved70[4];        /* +0x70..+0x73 */
    unsigned char refreshing;           /* +0x74 */
};

#ifdef __cplusplus
extern "C" {
#endif
extern void func_001e8810(struct W6ListController *screen, int index);
extern void func_001e9ea4(struct W6ListController *screen, int index);
#ifdef __cplusplus
}
#endif

#endif
