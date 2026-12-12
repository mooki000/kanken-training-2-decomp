/* SPDX-License-Identifier: GPL-3.0-or-later
 * Shared project declarations for the retail sound interfaces, not an SDK header. */
#ifndef NN_SND_AUX_H
#define NN_SND_AUX_H

/* The callback in func_001543b8 receives four planar buffer pointers and a
 * sample count. [INFERENCE] Signedness is not fixed by the routing code. */
typedef void (*AuxCallback)(int **channels, unsigned sample_count, void *context);

struct AuxEffectState;

/* HardwareManager constructs four eight-byte entries at +0x290 (0x001d5570).
 * The element initializer 0x001d5560 clears a word at +0 and a byte at +4.
 * [INFERENCE] Names from the effect cleanup path (0x0018362c). */
struct AuxEffectSlot {
    struct AuxEffectState *effect;
    unsigned char state;
    unsigned char reserved05[3];
};

#endif
