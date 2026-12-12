#ifndef GAME_USER_GRADE_SLOTS_H
#define GAME_USER_GRADE_SLOTS_H

#include <stddef.h>
#include "game/screen.h"

enum { USER_GRADE_SLOT_COUNT = 5, USER_GRADE_EVENT_COUNT = 3 };

/* [INFERENCE] One heap allocation per occupied grade slot. The first live
 * event at +0x1ec bounds the formatter's storage, not its actual usage.
 * Only the MotionPair and the three event pointers are constructed here. */
struct TransformTarget {
    struct MotionPair position;             /* +0x000, MotionPair::MotionPair */
    unsigned value;                         /* +0x008 */
    unsigned char reserved0c[0xf0];
    unsigned short text[24];                /* +0x0fc */
    unsigned short output[0x60];            /* +0x12c .. +0x1eb */
    struct ResourceEvent *events[USER_GRADE_EVENT_COUNT]; /* +0x1ec, badge +0x1f0, label +0x1f4 */
#ifdef __cplusplus
    TransformTarget() {
        events[0] = 0;
        events[1] = 0;
        events[2] = 0;
    }
#endif
};

#ifdef __cplusplus
/* [INFERENCE] UserSelectScene::geometry borrows targets, not the owner.
 * The complete destructor referenced by the getter is still unmatched. */
struct UserGradeSlots {
    TransformTarget *targets[USER_GRADE_SLOT_COUNT];
    inline UserGradeSlots();
    ~UserGradeSlots();
};

typedef char assert_grade_value_offset[offsetof(TransformTarget, value) == 0x08 ? 1 : -1];
typedef char assert_grade_text_offset[offsetof(TransformTarget, text) == 0xfc ? 1 : -1];
typedef char assert_grade_output_offset[offsetof(TransformTarget, output) == 0x12c ? 1 : -1];
typedef char assert_grade_events_offset[offsetof(TransformTarget, events) == 0x1ec ? 1 : -1];
typedef char assert_grade_target_size[sizeof(TransformTarget) == 0x1f8 ? 1 : -1];
typedef char assert_grade_slots_size[sizeof(UserGradeSlots) == 0x14 ? 1 : -1];
#endif

#endif
