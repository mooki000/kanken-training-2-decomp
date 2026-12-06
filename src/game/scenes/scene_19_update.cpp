#include "game/deferred_callback.h"
#include "game/playback_screen.h"

void DevStub19Scene::onUpdate()
{
    onSubUpdate();
    if (selection != -1) {
        func_00181b68(7, 1, 1);
        func_00177b10(this, &CallbackTarget::onExit);
    } else {
        onFinish();
    }
}
