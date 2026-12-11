#include "game/resource_runtime.h"
#include "game/selection.h"

/* [INFERENCE] Guard release and static-destructor registration were erased by
 * armlink; the native local static keeps the C++ lifetime semantics (same
 * shape as the accepted func_001b6400 and func_001b44fc). */
extern "C" W6Selector *func_001af370()
{
    static W6Selector bss_00247230;
    return &bss_00247230;
}
