#include "game/service_callbacks.h"
#include "game/service_state.h"
#include "game/applet.h"

/* [INFERENCE] Applet sleep-disable step, the counterpart of func_00195e64:
 * clear the callback status and, when asked to answer a pending sleep query,
 * enter sleep option 3 and reply with mode 0 (the pair func_00115040 uses for
 * mode 0). The reply mode is spelled !reply and computed before the branch:
 * the original keeps that 0 in a callee-saved register across func_00192400
 * (`movne r4, #0`), which a literal 0 after the call does not reproduce. */
void func_0018ee88(int reply)
{
    unsigned char mode;
    data_00242a6c.status = 0;
    mode = !reply;
    if (reply) {
        func_00192400(3);
        func_001923d4(mode);
    }
}
