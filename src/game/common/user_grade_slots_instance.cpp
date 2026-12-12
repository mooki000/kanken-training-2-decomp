#include "game/runtime.h"
#include "game/scene_enter_decls.h"
#include "game/user_grade_slots.h"

/* The tagged, nonthrowing operator new can leave this entry null. Keep the
 * occupied entries and use the ordinary per-slot helper: adding an inline
 * hint here changes ARMCC's register allocation in the enclosing loop. */
static void ensure_grade(TransformTarget **slots, int index)
{
    if (slots[index])
        return;
    slots[index] = new (data_002232d5) TransformTarget;
}

static inline void initialize_grades(TransformTarget **slots)
{
    for (int i = 0; i < USER_GRADE_SLOT_COUNT; ++i)
        ensure_grade(slots, i);
}

inline UserGradeSlots::UserGradeSlots()
{
    initialize_grades(targets);
}

/* [INFERENCE] Local static at 0x00290fa4; guard at 0x0023f010. The two
 * erased calls are consistent with __aeabi_atexit (complete destructor
 * 0x001c41a0) and __cxa_guard_release, not proof of their identities. */
extern "C" TransformTarget **func_001c3a0c()
{
    static UserGradeSlots bss_00290fa4;
    return bss_00290fa4.targets;
}
