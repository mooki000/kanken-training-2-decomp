#include "game/command_state.h"
#include "game/resource_runtime.h"
#include "game/user_grade_slots.h"

/* [INFERENCE] The scene borrows the heap targets. Keep the original target
 * while releasing its events; the current slot can change during release. */
static void release_events(struct TransformTarget *target)
{
    int i;
    for (i = 0; i < USER_GRADE_EVENT_COUNT; ++i) {
        if (target->events[i])
            func_00183208(target->events[i]);
    }
}

static void reset_grade(struct TransformTarget *target)
{
    if (target) {
        target->position.x = 0.0f;
        target->position.y = 0.0f;
        target->events[0] = 0;
        target->events[1] = 0;
        target->events[2] = 0;
    }
}

/* The C89 __inline hint on this per-slot operation preserves ARMCC's
 * register allocation. The second read must not reuse the old target. */
static __inline void release_at(struct TransformTarget **slots, int index)
{
    if (slots[index]) {
        release_events(slots[index]);
        reset_grade(slots[index]);
    }
}

static void clear_grades(struct TransformTarget **slots)
{
    int i;
    for (i = 0; i < USER_GRADE_SLOT_COUNT; ++i)
        release_at(slots, i);
}

/* Both UserSelectScene::onExit and its destructor guard geometry. */
void func_001c3c50(struct TransformTarget **slots)
{
    clear_grades(slots);
    func_0017a938(data_0023f014, -1, 0);
}
