#include "game/playback_screen.h"
#include "game/runtime.h"
#include "game/scene_classes.h"
#include "game/scene_enter_decls.h"
#include "game/scene_lifecycle.h"
#include "game/screen.h"
#include "game/screen_operations.h"

/* [INFERENCE] Colour/alpha refresh of the name-edit display object by its display type
 * (func_0017a9a0: 3, 5 or 6); the helper name is descriptive. */
static void set_display_color(struct ResourceEvent *object,
                              unsigned char r, unsigned char g,
                              unsigned char b, unsigned char a)
{
    if (object) {
        int type = func_0017a9a0(&object->bound.base, 0);
        if (type == 3) {
            func_00170088(&object->bound.base, r, g, b, a);
        } else if (type != 5) {
            if (type == 6)
                func_00170030(&object->bound.base, r, g, b, a);
        } else {
            func_00170014(&object->bound, r, g, b, a);
            func_0016fff8(&object->bound, r, g, b, a);
        }
    }
}

void NameEditScene::onUpdate()
{
    onSubUpdate();
    func_0016d038(controller);
    set_display_color(display_object, 79, 79, 79, (unsigned char)func_0016e874(&motion));
    func_0016e924(&motion, -1.0f);
    onFinish();
}
