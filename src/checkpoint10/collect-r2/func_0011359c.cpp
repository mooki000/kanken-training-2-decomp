/* Recursive-mutex try-lock word update through the shared ExclusiveWord of
 * include/game/exclusive_access.h. The signed state and scalar success
 * contract follow the recursive-mutex client in src/sdk/os/os_mutex_try_lock.c.
 * The `(unsigned *)` view of the `int *` parameter (game/synchronization.h
 * prototype) is this accepted unit's own spelling; the header's helpers
 * themselves convert values, not pointers. */
#include "game/exclusive_access.h"
#include "game/synchronization.h"

int func_0011359c(int *state)
{
    ExclusiveWord word((unsigned *)state);
    for (;;) {
        int value = word.load();
        if (value > 0) {
            if (word.store(-value))
                return 1;
        } else {
            __clrex();
            return 0;
        }
    }
}
