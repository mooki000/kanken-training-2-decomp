#include "game/character_panel.h"
#include "game/w11_control.h"
#include "game/messages.h"
#include "game/resource_runtime.h"
#include "game/screen_operations.h"
#include "game/controller.h"
/* [INFERENCE] The minimum setter may have been armlink-inlined and removed;
 * the inferred field operation does not establish historical helper identity. */

void func_00168d14(struct ScreenResourceManager *controller)
{
    int i;
    float height;
    func_0017a43c(controller->message, (const unsigned short *)L"\x3000", (const unsigned short *)L"\x3000", 0);
    for (i = 0; i < 20; ++i)
        func_0017a0e0(controller->display, i + 8, 0);
    height = func_0017a424(controller->message);
    func_0017a258(controller->animation, height, 260.0f);
    func_0017a164(controller->indicators, func_0017a210(controller->animation));
    func_00179ed4(controller->characters, 0);
    func_001b5ddc(&controller->characters->controller);
    set_character_panel_minimum(controller->characters, 0);
    func_0016dc50(controller->characters, 0);
}
