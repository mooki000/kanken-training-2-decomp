#include "game/deferred_callback.h"
#include "game/input.h"
#include "game/playback_screen.h"

void DevStub05Scene::onUpdate()
{
    switch (phase) {
    case 0:
        func_00181b68(7, 0, 1);
        phase = 1;
        break;
    case 1:
        if (func_00177124(7) == 0 && (bss_004972d8.buttons & 0x10))
            phase = 2;
        break;
    case 2:
        index = 1;
        func_00181b68(7, 1, 1);
        func_00177b10(this, &CallbackTarget::onExit);
        return;
    }
    onFinish();
}
