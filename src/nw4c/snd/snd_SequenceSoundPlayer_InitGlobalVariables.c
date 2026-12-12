/* [INFERENCE] Initializes the 16 shared sequence-sound global variables to -1.
 * Shared header game/sequence.h declares bss_004b8984 as non-volatile short[],
 * while this unit writes through a volatile-qualified pointer (consistent with
 * public NW4C nw/snd/snd_SequenceSoundPlayer.h's volatile s16 global variables;
 * removing volatile changes ARMCC code generation and mismatches). [INFERENCE]
 * Byte equality alone does not prove whether the original declaration was
 * volatile. */
#include "game/sequence.h"

void func_0014744c(void)
{
    volatile short *vars = bss_004b8984;
    int i;
    for (i = 0; i < 16; i++) {
        vars[i] = -1;
    }
}
