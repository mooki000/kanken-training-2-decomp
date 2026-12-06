/* [INFERENCE] Initializes the 16 shared sequence-sound global variables to -1. */
#include "game/sequence.h"

void func_0014744c(void)
{
    volatile short *vars = bss_004b8984;
    int i;
    for (i = 0; i < 16; i++) {
        vars[i] = -1;
    }
}
