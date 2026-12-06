#include "game/playback_screen.h"
#include "game/screen_operations.h"

static inline void set_colour(DisplayObject *object, unsigned char red, unsigned char green,
                              unsigned char blue, unsigned char alpha)
{
    if (object) {
        int type = func_0017a9a0(object, 0);
        if (type == 3) {
            func_00170088(static_cast<DisplayData *>(static_cast<void *>(object)), red, green, blue, alpha);
        } else if (type != 5) {
            if (type == 6)
                func_00170030(static_cast<BoundDisplayObject *>(static_cast<void *>(object)), red, green, blue, alpha);
        } else {
            func_00170014(static_cast<DisplayData *>(static_cast<void *>(object)), red, green, blue, alpha);
            func_0016fff8(static_cast<DisplayData *>(static_cast<void *>(object)), red, green, blue, alpha);
        }
    }
}

void NameEditScene::onUpdate()
{
    onSubUpdate();
    func_0016d038(controller);
    set_colour(display_object ? &display_object->base : 0, 79, 79, 79,
               (unsigned char)(unsigned)func_0016e874(&motion));
    func_0016e924(&motion, -1.0f);
    onFinish();
}
