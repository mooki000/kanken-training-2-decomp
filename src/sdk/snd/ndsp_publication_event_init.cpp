#include "game/service_runtime.h"
#include "game/wave2_pure_c_decls.h"
#include <new>

static void register_cleanup(SignalState *event)
{
    func_00164ebc(event, func_001c5198, func_00100000);
}

static void initialize_event(SignalState &event)
{
    new (&event) SignalState();
}

/* [INFERENCE] Static initializer for the event embedded in the NDSP publication
 * state. The shutdown callback is shared with the APT signal initializer.
 * Output-shaping: initialization and registration sit in separate static helpers; the same
 * statements written inline in the initializer compile to 0x2c bytes against 0x28. */
extern "C" void func_001f5944(void)
{
    initialize_event(data_00242d90.event);
    /* Keep both initialization stores before publishing the cleanup registration,
     * as in the neighboring signal initialization in apt_static_init.c. */
    __schedule_barrier();
    register_cleanup(&data_00242d90.event);
}
