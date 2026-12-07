#include "game/display_groups.h"

/* [INFERENCE] The original registration identity (__aeabi_atexit) was erased.
 * Preserve the concrete destructor type of func_001c2c44 without storing,
 * invoking or adapting it. This source-only helper is uncredited and removed
 * by the selected linker model. */
void register_display_collection_cleanup(struct W6DisplayCollection *object,
    struct W6DisplayCollection *(*destroy)(struct W6DisplayCollection *),
    void (*image_base)(void))
{
}
