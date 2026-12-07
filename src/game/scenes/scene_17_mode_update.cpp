#include "game/animation.h"
#include "game/playback_screen.h"
#include "game/scene_lifecycle.h"
#include "game/screen_operations.h"
static inline void enter_mode(AbilityDetourScene *scene, int mode) {
    scene->previous_modes[scene->stack_index] = scene->modes[scene->stack_index];
    scene->modes[scene->stack_index] = mode;
}
void func_001bda14(AbilityDetourScene *scene) {
    switch (scene->modes[scene->stack_index]) {
    case 0: break;
    case 1:
        scene->elapsed += 1.0f;
        if (scene->elapsed == 45.0f) func_00170fc4(scene->objects, 8, 1);
        if (func_0017710c(scene->controls, 0) == 0) {
            enter_mode(scene, 2);
            func_0016c55c(scene);
            scene->elapsed = 0.0f;
        }
        break;
    case 2:
        scene->elapsed += 1.0f;
        if (scene->elapsed == 45.0f) func_00170fc4(scene->objects, 9, 1);
        if (func_0017710c(scene->controls, 0) == 0) {
            short next = (short)func_00174454(17, 0)->count;
            scene->index = next;
            enter_mode(scene, 0);
            func_00181b68(7, 1, 1);
            func_00172d48(-1);
            func_00177b10(scene, data_00218678);
        }
        break;
    }
}
