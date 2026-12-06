#include "game/menu_controller.h"
#include "game/playback_screen.h"

static int current_phase(const TrainingScene *scene);
static void set_current_phase(TrainingScene *scene, int phase);

static void update_transition(TrainingScene *scene)
{
    switch (current_phase(scene)) {
    case 10:
        func_00181b68(7, 1, 1);
        set_current_phase(scene, 11);
        break;
    case 11:
        if (func_00177124(7))
            return;
        scene->selection = -1;
        func_001a2fc4(scene, 0);
        func_00181b68(7, 0, 1);
        set_current_phase(scene, 12);
        break;
    case 12: {
        const int pending = func_00177124(7);
        if (!pending)
            scene->mode = pending;
        return;
    }
    default:
        return;
    }
}

void TrainingScene::onSubUpdate()
{
    switch (mode) {
    case 0: func_001a3978(this); break;
    case 1: update_transition(this); break;
    case 2: func_001a3ee0(this); break;
    }
}

static int current_phase(const TrainingScene *scene)
{
    return scene->phases[scene->mode];
}

static void set_current_phase(TrainingScene *scene, int phase)
{
    scene->phases[scene->mode] = phase;
}
