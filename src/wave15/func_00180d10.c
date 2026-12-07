#include "game/audio_dsp.h"
#include "game/input_runtime.h"
#include "game/service_runtime.h"

/* [INFERENCE] AUX-bus enable command: func_0017e858 passes bss_004b5284 and 1, or whether
 * a callback is installed for the bus. The parameter block is the current
 * voice_parameters entry, as in the sibling commands (func_00180d9c). Output-shaping:
 * the store sits in a static helper over the settings subobject (written inline the
 * function is 4 B short). */
static void set_aux_bus_enable(struct AudioDspSettings *settings, int bus, short enabled)
{
    /* ORIGINAL BUG: the two-entry array is indexed without validation; only the
     * flag update below is limited to buses 0 and 1. */
    settings->aux_bus_enable[bus] = enabled;
}

int func_00180d10(struct ServiceCoordinator *coordinator, int bus, short enabled)
{
    struct AudioDspParameterBlock *parameters;
    func_00182210();
    if (!func_0018f018()) {
        func_00182204();
        return 0;
    }
    parameters = coordinator->storage.audio.voice_parameters[coordinator->completion_slot];
    set_aux_bus_enable(&parameters->settings, bus, enabled);
    switch (bus) {
    case 0:
        parameters->flags |= 0x100;
        break;
    case 1:
        parameters->flags |= 0x200;
        break;
    }
    func_00182204();
    return 1;
}
