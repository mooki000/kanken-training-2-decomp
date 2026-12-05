#include "game/runtime.h"

struct W8AllocationTag { unsigned char reserved; };

/* [INFERENCE] The unused stack object serves as a nothrow-style allocation tag. */

extern "C" void *func_00193110(unsigned size, const char *tag)
{
    W8AllocationTag context;
    (void)tag;
    return ::operator new(size, &context);
}
