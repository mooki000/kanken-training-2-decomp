#include "game/display_groups.h"
#include "game/functions.h"
#include "game/runtime.h"

extern "C" {
/* Guard word and storage of the function-local static calendar view. */
extern volatile unsigned int data_0023efc8;
extern struct W6DisplayCollection bss_00290d70;
/* [INFERENCE] Registered static destructor of the calendar view (not yet
 * matched); registration passes the object as ObjectDestructor's argument. */
extern void func_001c2c44(void *collection);
}

/* [INFERENCE] Main-menu calendar view singleton: on first use allocates the
 * 63-entry display-object table (31 day cells, 31 icon cells, 1 frame; filled
 * by func_001c2a34) and registers the view's static destructor. */
extern "C" W6DisplayCollection *func_001c21c8(void)
{
    if (!(*(const volatile unsigned char *)&data_0023efc8 & 1) &&
        func_00191c80(&data_0023efc8)) {
        W6DisplayCollection *view = &bss_00290d70;
        for (int i = 0; i < 1; ++i) {
            if (view->objects[i] == 0) {
                ResourceEvent **cells = static_cast<ResourceEvent **>(
                    ::operator new(63 * sizeof(ResourceEvent *), data_002232d5));
                if (cells != 0) {
                    for (int j = 0; j < 63; ++j)
                        cells[j] = 0;
                }
                view->objects[i] = cells;
            }
        }
        /* [INFERENCE] callee identity: inlined by armlink */
        func_00164ebc(view, func_001c2c44, func_00100000);
        /* [INFERENCE] callee identity: inlined by armlink */
        func_00215ec4(&data_0023efc8);
    }
    return &bss_00290d70;
}
