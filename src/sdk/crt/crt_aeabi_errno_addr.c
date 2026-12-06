#include "game/runtime_library_context.h"

/* [INFERENCE] Only the errno word at +4 is established by this getter. */
struct RuntimeLibraryContext {
    unsigned int reserved00;
    int errno_value;
};

/* [INFERENCE] errno address getter. The original sets flags on the address
 * computation (a null test whose only consequence is a scheduling barrier). */
int *func_001a00a4(void)
{
    int *errno_address = &func_0019f904()->errno_value;
    if (errno_address == 0)
        __schedule_barrier();
    return errno_address;
}
