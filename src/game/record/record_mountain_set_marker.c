#include "game/functions.h"
#include "game/pane_descriptors.h"
#include "game/screen.h"

struct MountainPoint {
    short x;
    short y;
};

extern const struct MountainPoint data_0023ed14[];
extern const struct MountainPoint data_0023ed60[];
extern const struct MountainPoint data_0023ede0[];

void func_001af00c(struct ProgressPanel *screen, int mode, int current, int total)
{
    /* ORIGINAL BUG: screen->slots[1] is dereferenced without a null check. */
    struct ResourceEvent *event = screen->slots[1]->object;
    struct BoundDisplayObject *bound = event != 0 ? &event->bound : 0;
    if (bound != 0 && total != 0) {
        const struct MountainPoint *point;
        float ratio = (float)current / (float)total;
        int x, y;
        /* ORIGINAL BUG: ratio is not clamped to [0, 1] before indexing the mountain point tables. */
        switch (mode) {
        case 0:
        case 1:
            point = &data_0023ed14[(int)(ratio * 18.0f)];
            break;
        case 2:
        case 3:
            point = &data_0023ed60[(int)(ratio * 31.0f)];
            break;
        default:
            point = &data_0023ede0[(int)(ratio * 41.0f)];
            break;
        }
        /* ORIGINAL BUG: bss_0024716c[5] comes from the non-throwing tagged allocator
         * and is forwarded unchecked to func_0017a968 (which dereferences table->base.kind). */
        func_0017a968(&bound->base, bss_0024716c[5], 0, 0);
        x = point->x;
        y = point->y;
        bound->base.position[0] = (float)x;
        bound->base.position[1] = (float)y;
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
        func_001701b4(screen, 1, 1);
    }
}
