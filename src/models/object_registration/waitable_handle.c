#include "game/waitable_handle.h"

/* [INFERENCE] The original registration identity (__aeabi_atexit) was erased.
 * Preserve the concrete destructor type without storing, invoking or adapting
 * it. This source-only helper is uncredited and removed by the selected linker
 * model. */
void register_waitable_handle_cleanup(struct WaitableHandle *object,
    struct WaitableHandle *(*destroy)(struct WaitableHandle *), void (*image_base)(void))
{
}
