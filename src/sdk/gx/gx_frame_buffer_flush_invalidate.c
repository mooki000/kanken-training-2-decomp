/* [INFERENCE] Queues the PICA frame-buffer flush (register 0x111) and invalidate
 * (register 0x110) commands, each a data word of 1 followed by its register
 * header, whenever the shared GPU command cursor still has room. The register
 * identities follow the public PICA200 register list; the name is a
 * description, not a recovered symbol.
 *
 * Output-shaping spelling, kept as written: each command is open-coded with the
 * cursor advanced after every word, and the room test is repeated for the
 * second command. A shared helper, one eight-byte advance or a local word
 * pointer produces a different schedule under ARMCC 5.04.
 *
 * The shared header declares the cursor as a byte pointer; the word stores
 * below use the same (unsigned *) view of it that accepted callers use
 * (src/checkpoint10/func_001306c8.c passes (unsigned *)data_00242fc8 to
 * func_0018423c). No local word pointer or helper is introduced. */
#include "game/command_buffer.h"

void func_00193a8c(void)
{
    if (data_00242fc8 < data_00242fcc) {
        *(unsigned *)data_00242fc8 = 1;
        data_00242fc8 += 4;
        *(unsigned *)data_00242fc8 = 0xf0111;
        data_00242fc8 += 4;
    }
    if (data_00242fc8 < data_00242fcc) {
        *(unsigned *)data_00242fc8 = 1;
        data_00242fc8 += 4;
        *(unsigned *)data_00242fc8 = 0xf0110;
        data_00242fc8 += 4;
    }
}
