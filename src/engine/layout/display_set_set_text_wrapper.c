#include "game/screen.h"
/* [INFERENCE] Signature: Callee packet uses r0/r1 as W8DisplaySet/slot index (all callers pass base.display) and forwards r2 as UTF-16 text to func_00170c20. Saved incoming r3 is padding, not a parameter. */

void func_001eafa0(struct W8DisplaySet *display, int index, const unsigned short *text)
{
    func_001eafa4(display, index, text);
}
