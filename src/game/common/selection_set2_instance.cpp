#include "game/resource_runtime.h"
#include "game/selection_collections.h"

/* The constructor/registration evidence identifies two four-byte cells, not
 * the larger canonical WidgetSlot. The object pointer follows the real
 * ResourceEvent cleanup endpoint; no DisplayObject cast or shadow is used. */
static void release_slot(SelectionCell *slot)
{
    if (slot && slot->object)
        func_00183208(slot->object);
}

static void reset_slot(SelectionCell *slot)
{
    if (slot)
        slot->object = 0;
}

static void clear_owned_cells(SelectionSet2 *state)
{
    for (int i = 0; i < 2; ++i) {
        if (state->cells[i]) {
            SelectionCell *cell = state->cells[i];
            release_slot(state->cells[i]);
            reset_slot(state->cells[i]);
            func_001852f4(cell);
            state->cells[i] = 0;
        }
    }
}

SelectionSet2::~SelectionSet2()
{
    clear_owned_cells(this);
}

/* [INFERENCE] Guard release and static-destructor registration were erased by
 * armlink; the native local static keeps the C++ lifetime semantics (same
 * shape as the accepted func_001b6400 and func_001b44fc). */
extern "C" SelectionSet2 *func_001acc88()
{
    static SelectionSet2 bss_002466e4;
    return &bss_002466e4;
}
