#include "game/controller.h"
#include "game/messages.h"
#include "game/w11_control.h"
#include "game/screen.h"
#include "game/drawing_screen.h"

void func_0016cb00(struct IdiomDictionaryScene *controller)
{
    if (!controller->item_count)
        return;
    /* ORIGINAL BUG: item_index is not checked for < 0 and item_count is not
     * capped at the 495-element extent of controller->indices before indexing. */
    if (controller->item_index < controller->item_count) {
        float height;
        func_00177198(controller->base.message, controller->base.primary, controller->indices[controller->item_index]);
        height = func_0017a424(controller->base.message);
        func_0017a258(controller->base.animation, height, 260.0f);
        func_0016d554(controller->rows, func_0017a210(controller->base.animation));
    }
}
