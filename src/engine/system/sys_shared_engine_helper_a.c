#include "game/runtime.h"
/* [INFERENCE] ThreadStartOps::copy for a void * thread parameter: copies the
 * caller's parameter into the new thread's storage; a null destination
 * suppresses the copy, as a placement construction does. */
void func_001107b4(void *const *source, void **destination)
{
    if (destination)
        *destination = *source;
}
