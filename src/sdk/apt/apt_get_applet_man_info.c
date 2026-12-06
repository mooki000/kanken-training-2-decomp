#include <stdbool.h>
#include "ctr/svc.h"
#include "game/applet.h"


static __forceinline bool result_failed(unsigned result)
{
    return result >> 31;
}

void func_00115354(unsigned char selector, unsigned char *enabled,
                   unsigned int *first, unsigned int *second,
                   unsigned int *third)
{
    unsigned char *out_enabled = enabled;
    unsigned int *out_first = first;
    unsigned int *out_second = second;
    unsigned int *out_third = third;
    unsigned char local_enabled;
    unsigned int local_first;
    unsigned int local_second;
    unsigned int local_third;
    CtrResult result;
    unsigned address;

    (void)func_0019ecf8();
    {
        unsigned char s = selector;
        result = func_00123538(s, &local_enabled, &local_first, &local_second, &local_third);
    }
    address = __current_pc();
    if (result_failed((unsigned)result))
        func_00192afc(result, (const void *)address);
    func_0019ec88();
    /* ORIGINAL BUG: if func_00123538 returns a negative transport error whose
     * result level allows func_00192afc to return without halting, the four
     * uninitialized stack locals below are still copied to non-null outputs. */
    if (out_enabled != 0) *out_enabled = local_enabled;
    if (out_first != 0) *out_first = local_first;
    if (out_second != 0) *out_second = local_second;
    if (out_third != 0) *out_third = local_third;
}
