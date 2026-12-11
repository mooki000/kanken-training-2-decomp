#include "game/resource_runtime.h"
#include "game/selection_collections.h"

/* [INFERENCE] Guard release and static-destructor registration were erased by
 * armlink; the native local static keeps the C++ lifetime semantics (same
 * shape as the accepted func_001b6400 and func_001b695c). */
extern "C" ChoiceCollection *func_001b7360()
{
    static ChoiceCollection bss_00246b54;
    return &bss_00246b54;
}
