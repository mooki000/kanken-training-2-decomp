#include "game/functions.h"
#include "game/list_controller.h"
#include "game/resource_runtime.h"
#include "game/runtime.h"
#include "game/screen.h"

inline void InputRectangle::operator delete(void *allocation)
{
    func_001852f4(allocation);
}

inline void W6ListItem::operator delete(void *allocation)
{
    func_001852f4(allocation);
}

/* [INFERENCE] callee identity: inlined by armlink. The `delete hit_bounds`
 * statement (+0x74) and the implicit member-destructor teardown of
 * `current_position` (+0xc8) and `base_position` (+0xd4) emit three calls
 * bound to 0x0018f7f0 (empty BX LR) that armlink5-inline-branchnop-v20 rewrites
 * via inline_nop. Original erased bytes (NOPs) do not independently prove those
 * historical C++ destructor identities or calls. */
inline W6ListItem::~W6ListItem()
{
    if (object != 0)
        func_00183208(object);
    delete hit_bounds;
    object = 0;
    table = 0;
    id = -1;
    behavior = 0;
    flags = 0;
    countdown = 0;
    frame = 0;
    saved_frame = 0;
    value = 0;
    base_position.x = 0.0f;
    base_position.y = 0.0f;
    current_position.x = 0.0f;
    current_position.y = 0.0f;
    float_value = 0.0f;
    parameter = 0;
    hit_bounds = 0;
}

extern "C" void func_001e8810(W6ListController *screen, int index)
{
    W6ListGroup *state = screen->lists[index];
    if (state != 0) {
        state->selected = -1;
        if (state->items != 0) {
            for (int i = 0; i < state->count; ++i) {
                if (state->items[i] != 0)
                    delete state->items[i];
            }
            func_0019e08c(state->items);
        }
        func_0016f024(&state->motion);
        func_001e9ea4(screen, index);
    }
}

/* [INFERENCE] Releases every list group's items (func_001e8810 for each of the
 * 20 slots); the groups themselves stay allocated. */
extern "C" void func_001e958c(W6ListController *screen)
{
    for (int index = 0; index < 20; ++index)
        func_001e8810(screen, index);
}
