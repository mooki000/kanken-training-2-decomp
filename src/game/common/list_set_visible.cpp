#include "game/selection.h"
static inline void set_display_visible(ResourceEvent *object, int active) {
    if (!object) return;
    switch (func_0017a9a0(&object->bound.base, 0)) {
    case 3: func_00195a08(&object->bound.base, 0, active); break;
    case 6: func_001826fc(&object->bound.base, active); break;
    case 5: func_0015e948(&object->bound.base, active); break;
    }
}
static inline void set_group_visible(W6ListGroup *group, int active) {
    if (active) group->flags |= 1; else group->flags &= ~1;
    for (int i = 0; i < group->count; ++i) {
        W6ListItem *item = group->items[i];
        if (!item) continue;
        int visible = active;
        if (item->flags & 8) visible = 0;
        set_display_visible(item->object, visible);
    }
}
static inline void set_group_interactive(W6ListController *controller, int index, int active) {
    W6ListGroup *group = controller->lists[index];
    if (!group) return;
    if (active) { group->flags |= 2; group->selected = -1; }
    else { group->flags &= ~2; }
    group->base[1] = 0.0f;
    group->base[0] = 0.0f;
}
extern "C" void func_00179600(W6ListController *controller, int index, int active) {
    if (controller->lists[index] != 0) {
        set_group_visible(controller->lists[index], active);
        set_group_interactive(controller, index, active);
    }
}
