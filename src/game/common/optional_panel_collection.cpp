#include "game/resource_runtime.h"
#include "game/selection_collections.h"

/* [INFERENCE] R41169OptionalPanel (selection_collections.h): the destructor
 * releases and resets the ten handles and leaves the descriptor table at +0x34
 * untouched. */

static void release_display(ScalarHandle *handle)
{
    if (handle && handle->object)
        func_00183208(handle->object);
}

static void reset_display(ScalarHandle *handle)
{
    if (handle)
        handle->object = 0;
}

/* Keeping the handle loop in a helper preserves the matching register assignment. */
static void clear_handles(HandleCollection<ScalarHandle, 10> *values)
{
    for (int index = 0; index < 10; ++index) {
        ScalarHandle *allocation = values->entries[index];
        if (allocation) {
            release_display(values->entries[index]);
            reset_display(values->entries[index]);
            func_001852f4(allocation);
            values->entries[index] = 0;
        }
    }
}

R41169OptionalPanel::~R41169OptionalPanel()
{
    clear_handles(this);
}

/* [INFERENCE] Guard release and static-destructor registration were erased by
 * armlink; the native local static keeps the C++ lifetime semantics (same
 * shape as func_001aff94 in dictionary_choice_collection.cpp). */
extern "C" R41169OptionalPanel *func_001b44fc()
{
    static R41169OptionalPanel bss_00246710;
    return &bss_00246710;
}
