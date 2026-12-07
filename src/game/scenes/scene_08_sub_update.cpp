#include "game/menu_controller.h"
#include "game/playback_screen.h"

static void set_phase(MyKankenScene *scene, int phase)
{
    scene->phases[scene->mode] = phase;
}

static void update_transition(MyKankenScene *scene)
{
    switch (scene->phases[scene->mode]) {
    case 10:
        func_00181b68(7, 1, 1);
        set_phase(scene, 11);
        break;
    case 11:
        if (func_00177124(7))
            return;
        scene->selection = -1;
        func_00171268(scene, 0);
        func_00181b68(7, 0, 1);
        set_phase(scene, 12);
        break;
    case 12: {
        int busy = func_00177124(7);
        if (busy == 0)
            scene->mode = busy;
        break;
    }
    }
}

void MyKankenScene::onSubUpdate()
{
    switch (mode) {
    case 0: func_001a7b54(this); break;
    case 1: update_transition(this); break;
    case 2: func_001a8048(this); break;
    }
}
