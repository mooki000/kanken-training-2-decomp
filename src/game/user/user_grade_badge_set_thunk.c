/* [INFERENCE] Signature: Callee packet forwards geometry table, index, value and
 * UTF-16 text pointer (null selects a default string; review c004 F03). All four are forwarded. */

#include "game/wave2_pure_c_decls.h"

void func_001c3abc(struct TransformTarget *const *screen, int index,
                   unsigned value, const unsigned short *text)
{
    func_001c3ac0(screen, index, value, text);
}
