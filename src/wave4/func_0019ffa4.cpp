#include "game/exp_heap.h"

/* Callers supply size in r0 and an extra pointer in r1: usually data_002232d5,
 * or a stack tag from func_00193110. func_0019ffa8 consumes only size.
 * [INFERENCE] Unused const tag parameter models non-throwing tagged operator new. */
void *operator new(size_t size, const void *tag) throw()
{
    (void)tag;
    return func_0019ffa8(size);
}
