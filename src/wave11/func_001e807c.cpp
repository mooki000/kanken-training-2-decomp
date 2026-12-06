#include "game/playback_screen.h"
#include "game/deferred_callback.h"
#include "game/selection.h"
#include "game/screen.h"
#include "game/runtime.h"

void TitleScreenScene::onInit()
{
    if (func_0019efd0())
        return;
    func_00176d98();
    elapsed = 0.0f;
    mode = 0;
    selected = -1;
    count = 0;
    func_001b6c90(first_options);
    func_001b7e9c(second_options);
    if (buttons)
        func_00176b24(buttons);
    if (navigation)
        func_0017697c(navigation);
    if (controls) {
        func_001e9944(controls);
        func_00179600(controls, 0, 1);
    }
    if (statistics)
        func_001adabc(statistics);
    if (display) {
        struct MotionKey keys[4];
        func_00175b8c(display);
        func_00179160(&display->base, 0, 0.45f, 0.55f);
        func_00175ab8(display, 0, 79, 79, 79, 0);
        func_00166eac(&display->base, 0, 134.0f, -96.0f);
        func_00192720(keys, data_002188e8, sizeof(keys));
        func_0016ee38(&animation);
        if (func_0016ece8(&animation, keys, 1)) {
            func_0016ec84(&animation, 0, -1);
            func_0016ec6c(&animation, 0);
            func_0016ec28(&animation, -1);
        }
    }
    /* [INFERENCE] The callback receiver is this scene; the member-function
     * identity is retained in its named original descriptor. */
    func_00177b10(this, data_002188d8);
    func_00175848();
}
