#include "game/category_progress.h"
#include "game/pane_descriptors.h"
#include "game/screen.h"
#include "game/functions.h"

void func_001af154(struct ProgressPanel *screen, int current, int total)
{
    /* ORIGINAL BUG: screen->slots[3] is dereferenced before any null check
     * on the slot pointer itself. */
    struct ResourceEvent *event = screen->slots[3]->object;
    struct BoundDisplayObject *bound = event != 0 ? &event->bound : 0;
    if (bound && total != 0) {
        int percentage = (int)((float)current / (float)total * 100.0f);
        /* ORIGINAL BUG: bss_0024716c[10] comes from the non-throwing tagged allocator
         * and is forwarded unchecked to func_0017a968 (which dereferences table->base.kind). */
        func_0017a968(&bound->base, bss_0024716c[10], 0, 0);
        func_0015eac8(&bound->base, 0, (float)percentage);
        func_0015ea60(bound, 0, 0);
        bound->base.position[0] = 1.0f;
        bound->base.position[1] = 21.0f;
        switch (func_0017a9a0(&bound->base, 0)) {
        case 6:
            func_00181700(bound,
                         bound->base.position[0], bound->base.position[1], bound->base.position[2]);
            break;
        case 5:
            func_0015e684(bound, 0,
                         bound->base.position[0], bound->base.position[1], bound->base.position[2]);
            break;
        }
        func_001701b4(screen, 3, 1);
    }
}
