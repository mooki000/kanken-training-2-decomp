#include "game/input_runtime.h"
#include "game/service_runtime.h"

/* [INFERENCE] AUX bus enable under the session mutex: remembers the requested
 * state and keeps the bus enabled while a callback is installed. Output-shaping:
 * the body sits in a static helper called by func_0017e858 (written directly in
 * func_0017e858 it mismatches). */
static void set_aux_enable(InputSessionContext *context, unsigned index, unsigned char enabled)
{
    StreamLockGuard guard(&context->mutex);
    /* ORIGINAL BUG: index is not validated (two buses); an index above 1 writes past
     * fallback[] and, when disabling, reads past callbacks[]. */
    context->fallback[index] = (signed char)enabled;
    if (enabled != 0)
        func_00180d10(&bss_004b5284, (int)index, 1);
    else
        func_00180d10(&bss_004b5284, (int)index, context->callbacks[index] != 0);
}

extern "C" void func_0017e858(InputSessionContext *context, unsigned index, unsigned char enabled)
{
    set_aux_enable(context, index, enabled);
}
