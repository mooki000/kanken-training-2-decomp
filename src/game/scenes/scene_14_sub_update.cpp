#include "game/choice_screen.h"
#include "game/playback_screen.h"
#include "game/scene_lifecycle.h"
#include "game/screen_operations.h"
static inline void update_primary(NameEditScene *scene) {
    switch (scene->phases[0]) {
    case 1:
        if (scene->initialized == 0) {
            scene->initialized = 1;
            func_001770cc(scene->controls, 4, 1);
            func_001770cc(scene->controls, 5, 1);
            scene->phase = 0;
        }
        switch (func_00178f84(scene->controls, 4)) {
        case 0: func_0016dc94(scene->controller, 1); break;
        case 1: func_0016dc94(scene->controller, 2); break;
        case 2: func_0016dc94(scene->controller, 0); break;
        }
        func_001e52a8(scene);
        break;
    case 0:
        func_00181b68(7, 1, 1);
        func_00177b10(scene, data_00218690);
        break;
    }
}
void NameEditScene::onSubUpdate() {
    if (mode == 0) update_primary(this);
    else if (mode == 1) func_001e42fc(this);
}
