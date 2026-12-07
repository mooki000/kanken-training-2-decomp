#include "game/screen.h"
#include "game/selection.h"
#include "game/runtime.h"
#include "game/deferred_callback.h"
#include "game/w11_control.h"
#include "game/scene_classes.h"
#include "game/scene_enter_decls.h"
#include "game/training_screen.h"
#include <string.h>

static void set_display_color(struct ResourceEvent *object,
                              unsigned char r, unsigned char g,
                              unsigned char b, unsigned char a);

static inline void init_motion(UserSetupScene *scene)
{
    struct MotionKey keys[4];
    func_00192720(keys, data_00218b64, sizeof(keys));
    func_0016ee38(&scene->motion);
    if (func_0016ece8(&scene->motion, keys, 1) != 0) {
        func_0016ec84(&scene->motion, 0, -1);
        func_0016ec6c(&scene->motion, 1);
        func_0016ec28(&scene->motion, -1);
    }
}

void UserSetupScene::onInit()
{
    if (func_0019efd0() != 0)
        return;
    func_00176d98();

    state = 0;
    if (option != 0)
        mode = 1;
    else
        mode = 5;
    elapsed = 0.0f;
    previous_state = -1;
    flag_a4 = 1;
    field_a8 = 0;
    field_ac = 2;
    UserProfileDraft *draft = &profile;
    memset(draft->name, 0, sizeof(draft->name));
    draft->code = 0x7141;
    draft->flag34 = 0;
    draft->flag35 = 2;
    field_218 = -1;
    field_21c = -1;
    field_21e = -1;
    field_220 = -1;
    field_222 = -1;
    field_224 = 0.0f;

    func_001c38ac(slots19);
    func_001c4340(slots18);

    if (buttons != 0)
        func_00176b24(buttons);
    if (navigation != 0)
        func_0017697c(navigation);
    if (controls != 0)
        func_001e9944(controls);
    if (items != 0) {
        func_001758e4(items);
        func_0016f930(controls, 1);
        func_0016f930(controls, 2);
        func_0016f930(controls, 4);
        func_0016f930(controls, 5);
        func_0016f930(controls, 6);
        func_0016f930(controls, 7);
        func_0016f930(controls, 8);
    }

    {
        struct ResourceEvent *obj = func_0017060c(
            draft->name, name_text_buf,
            0xa0, 0xa0, 0xa0, 0xff,
            0, 1, 3, 0, 0,
            24.0f, 24.0f, 0.0f, 0.0f, -69.0f, -61.0f, 2.0f);
        if (obj != 0)
            set_display_color(obj, 79, 79, 79, 255);
        first_asset = obj;
    }
    {
        const unsigned short *cursor_str = (const unsigned short *)L"_";
        struct ResourceEvent *obj = func_0017060c(
            cursor_str, cursor_text_buf,
            0xa0, 0xa0, 0xa0, 0xff,
            0, 1, 3, 0, 0,
            24.0f, 24.0f, 0.0f, 0.0f, -69.0f, -44.0f, 2.0f);
        if (obj != 0)
            set_display_color(obj, 79, 79, 79, 255);
        second_asset = obj;
    }

    init_motion(this);

    if (subpanel != 0)
        func_001729bc(subpanel);
    if (func_00172994(0) != 0x01000002)
        func_0017abf8(0, 0x01000002);

    func_00177b10(this, data_00218ae4);
    func_00175848();
}

static void set_display_color(struct ResourceEvent *object,
                              unsigned char r, unsigned char g,
                              unsigned char b, unsigned char a)
{
    switch (func_0017a9a0(&object->bound.base, 0)) {
    case 3:
        func_00170088(&object->bound.base, r, g, b, a);
        break;
    case 6:
        func_00170030(&object->bound.base, r, g, b, a);
        break;
    case 5:
        func_00170014(&object->bound, r, g, b, a);
        func_0016fff8(&object->bound, r, g, b, a);
        break;
    }
}
