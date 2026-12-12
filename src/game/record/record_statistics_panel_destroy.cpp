#include <stddef.h>
#include "game/selection_components.h"

static void release_cell(SelectionCell *cell)
{
    if (cell != 0 && cell->object != 0)
        func_00183208(cell->object);
}

static void reset_cell(SelectionCell *cell)
{
    if (cell != 0)
        cell->object = 0;
}

/* [INFERENCE] The two erased calls at +0x68 and +0x74 follow reverse
 * InputSnapshot member order. Use the pointer-preserving entry bound to
 * InputRectangle::~InputRectangle(), then the empty element cleanup for
 * PointerState at offset zero. Their original identities are not recoverable.
 * The ARM destructor return chain is output-shaping: start from the whole
 * allocation and undo the rectangle displacement on the returned pointer. */
static inline void destroy_input(InputSnapshot *input)
{
    if (input != 0) {
        char *storage = reinterpret_cast<char *>(input);
        char *rectangle = static_cast<char *>(
            func_0018f7f0(storage + offsetof(InputSnapshot, rectangle)));
        func_001852f4(func_001ef884(rectangle - offsetof(InputSnapshot, rectangle)));
    }
}

/* [INFERENCE] Complete-object destructor registered by the statistics panel
 * singleton (func_001ada1c). The cell helpers and bottom-tested loops are
 * output-shaping. */
W19SelectionPanel::~W19SelectionPanel()
{
    int i = 0;
    do {
        SelectionCell *cell = slots[i];
        if (cell != 0) {
            release_cell(cell);
            /* Release can affect the slot. Clear the reloaded cell but free
             * the allocation saved before the call. */
            reset_cell(slots[i]);
            func_001852f4(cell);
            slots[i] = 0;
        }
    } while (++i < 25);

    i = 0;
    do {
        destroy_input(inputs[i]);
        inputs[i] = 0;
    } while (++i < 12);
}
