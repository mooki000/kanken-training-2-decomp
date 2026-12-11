#include "game/resource_runtime.h"
#include "game/selection_components.h"

/* [INFERENCE] Guard release and static-destructor registration were erased by
 * armlink; the native local static keeps the C++ lifetime semantics (same
 * shape as the accepted func_001b6400 and func_001b44fc). */
extern "C" W19SelectionPanel *func_001ada1c()
{
    static W19SelectionPanel bss_00246fd8;
    return &bss_00246fd8;
}
