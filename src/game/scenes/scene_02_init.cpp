#include "game/motion_screen.h"
#include <cstring>
#include "game/animation.h"
#include "game/controller_transitions.h"
#include "game/playback_screen.h"
#include "game/scene_lifecycle.h"
#include "game/screen_operations.h"

void UserSelectScene::onInit()
{
    if (func_0019efd0() != 0)
        return;
    func_00176d98();
    state = 0;
    if (func_00174454(3, 3)->count == 99)
        mode = 3;
    else
        mode = 1;
    float z = 0.0f;
    elapsed = z;
    menu_index = -1;
    active = 0;
    enabled = 1;
    flag_ad = 0;
    UserProfileDraft *draft = &profile;
    std::memset(draft->name, 0, sizeof(draft->name));
    draft->code = 0x7141;
    draft->flag34 = 0;
    draft->flag35 = 2;
    entry = -1;
    ranges[0] = -1;
    ranges[1] = -1;
    ranges[2] = -1;
    ranges[3] = -1;
    progress = 0.0f;
    func_001c3218(slots3->handles);
    func_001c3670(slots5->handles);
    /* [INFERENCE] callee identity: inlined by armlink. */
    if (geometry)
        initialize_user_geometry(geometry);
    func_00170f20(4);
    if (buttons)
        func_00176b24(buttons);
    if (navigation)
        func_0017697c(navigation);
    if (controls) {
        func_001e9944(controls);
        func_00179068(controls, 5, 1);
        func_00175a5c(controls, 5, 0.0f, 0.0f, 320.0f, 194.0f);
        func_00179e40(controls, 5, 0.0f, 0.0f, 0.0f, 193.0f);
        if (geometry) {
            float x, y;
            for (int i = 0; i < 5; ++i) {
                /* ORIGINAL BUG: x and y are uninitialized; func_00179030 returns without writing
         * them when the selected group or child is null, leaving indeterminate or stale
         * coordinates passed to func_0016bda4 ([INFERENCE] gameplay reachability unproved). */
        func_00179030(controls, 5, i, &x, &y);
                const wchar_t *name;
                int level;
                if (func_0016d000(i) == 0) {
                    name = 0;
                    level = -1;
                } else {
                    name = func_00172008(i);
                    level = func_001dc318(i);
                }
                func_0016bda4(geometry, i, level, name, x, y);
            }
        }
    }
    if (items)
        func_001758e4(items);
    if (transition) {
        func_001729e4(transition);
        func_00172c04(transition, 1);
        func_00172c28(transition);
        func_00173f9c(transition, 1);
    }
    if (func_00174454(3, 3)->count != 99) {
        MotionKey keys[3];
        func_00192720(keys, data_00218980, sizeof(keys));
        func_0016cf80(controls, 5, keys);
    }
    func_00177b10(this, data_00218950);
    func_00175848();
}
