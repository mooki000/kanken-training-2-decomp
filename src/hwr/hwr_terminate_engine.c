#include "game/functions.h"
#include "game/hwr_runtime.h"

unsigned func_0014dae0(unsigned unused)
{
    unsigned ret;
    (void)unused;
    if (bss_004bfce0.state != 1)
        return ~0u;
    /* [INFERENCE] Four terminate hooks whose bodies are `return 0;` (inlined by armlink). */
    func_001c7a1c();
    func_001c7a1c();
    func_001c7a1c();
    ret = (unsigned)func_001c7a1c();
    bss_004bfce0.state = 0;
    return ret;
}
