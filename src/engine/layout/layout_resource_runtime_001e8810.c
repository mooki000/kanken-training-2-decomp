#include <stddef.h>
#include "game/functions.h"
#include "game/list_controller.h"
#include "game/resource_runtime.h"
#include "game/runtime.h"
#include "game/screen.h"

void func_001e8810(struct W6ListController *screen, int index)
{
    struct W6ListGroup *state = screen->lists[index];
    if (state != 0) {
        state->selected = -1;
        if (state->items != 0) {
            int i;
            for (i = 0; i < state->count; ++i) {
                struct W6ListItem *element = state->items[i];
                if (element != 0) {
                    void *extent;
                    struct WidgetPosition *position;
                    if (element->object != 0) func_00183208(element->object);
                    if (element->hit_bounds != 0) {
                        /* [INFERENCE] callee identity: inlined by armlink */
                        func_001852f4(func_0018f7f0(element->hit_bounds));
                    }
                    element->object = 0;
                    element->table = 0;
                    element->id = -1;
                    element->behavior = 0;
                    element->flags = 0;
                    element->countdown = 0;
                    element->frame = 0;
                    element->saved_frame = 0;
                    element->value = 0;
                    element->base_position.x = 0.0f;
                    element->base_position.y = 0.0f;
                    element->x = 0.0f;
                    element->y = 0.0f;
                    element->float_value = 0.0f;
                    element->parameter = 0;
                    element->hit_bounds = 0;
                    /* [INFERENCE] callee identity: inlined by armlink */
                    extent = func_0018f7f0(&element->x);
                    position = (struct WidgetPosition *)((char *)extent -
                        (offsetof(struct W6ListItem, x) - offsetof(struct W6ListItem, base_position)));
                    /* [INFERENCE] callee identity: inlined by armlink */
                    position = (struct WidgetPosition *)func_0018f7f0(position);
                    element = (struct W6ListItem *)((char *)position - offsetof(struct W6ListItem, base_position));
                    func_001852f4(element);
                }
            }
            func_0019e08c(state->items);
        }
        func_0016f024(&state->motion);
        func_001e9ea4(screen, index);
    }
}
