#include "game/screen_actions.h"
#include "game/scene_classes.h"

static void update_action_state(UserSetupScene *scene, int index, bool disabled)
{
    func_001c3988(scene->slots19->handles, index, disabled ^ 1);
}

void func_0016c0f8(UserSetupScene *scene, const ScreenAction *action)
{
    for (;;) {
        if (action->index == -1)
            return;
        func_0016c358(scene->slots19->handles, action->index, 1, action->position);
        if (action->index == 15)
            update_action_state(scene, action->index, (scene->profile.code & 1) != 0);
        ++action;
    }
}
