#include "game/runtime.h"
/* [INFERENCE] ThreadStartOps::invoke: calls the thread function with the stored
 * parameter; storage remains in r1 and is the (unused) context argument. */
void func_001107c4(void (*function)(void *argument, void *context), void **storage)
{
    function(*storage, storage);
}
