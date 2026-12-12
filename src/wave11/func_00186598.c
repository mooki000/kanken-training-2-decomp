#include "game/command_state.h"
#include "game/service_state.h"
#include "game/synchronization.h"

void func_00186598(void)
{
    /* Access the queue directly: a local pointer changes ARMCC's base selection. */
    bss_004990d0.paused = 0;
    if (bss_004990d0.enabled && bss_004990d0.writeIndex != bss_004990d0.readIndex &&
        !bss_004990d0.active) {
        bss_004990d0.active = 1;
        func_0019ea6c(&bss_004990d0.signal);
    }
}
