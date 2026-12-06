#include "game/menu_controller.h"

/* [INFERENCE] Shared text/group accessors and the state-stack setter model
 * repeated operations. Historical TU membership and helper names are unknown. */
static int child_text(const struct W6ListController *owner, int animation, int child);
static struct PairCollection *transition_group(const struct TrainingScene *screen);
static void set_current_stage(struct TrainingScene *screen, int stage);

void ExamScene::onUpdate()
{
    if (func_00171e30()) {
        onSubUpdate();
        func_001c1080(selection_slots);
        /* [INFERENCE] armlink-inlined secondary-member update was removed.
         * The receiver load at the erased site proves +0xe4, not its identity. */
        tu441_update_secondary(footer_slots);
        func_0016337c(this, 1);
        onFinish();
        if (controls && func_00174324(controls, 2)) {
            float x, y;
            for (int i = 0; i < 12; ++i) {
                /* ORIGINAL BUG: func_00179030 returns without writing x and y
                 * when child i is null, leaving them uninitialized on i == 0 or
                 * stale on subsequent iterations. */
                func_00179030(controls, 2, i, &x, &y);
                func_00171db8(controls, 3, i, x, y);
                func_00171db8(controls, 4, i, x + 25.0f, y + 40.0f);
                func_00171db8(controls, 5, i, x, y - 41.0f);
                func_001ea6d8(numbers, i + 4, x + 34.0f, y - 41.0f);
                int text = child_text(controls, 2, i);
                if (child_text(controls, 3, i) != text)
                    func_00171d40(controls, 3, i, text);
                if (child_text(controls, 4, i) != text)
                    func_00171d40(controls, 4, i, text);
                if (child_text(controls, 5, i) != text)
                    func_00171d40(controls, 5, i, text);
            }
        }
    }
}

void func_001a3ee0(struct TrainingScene *screen)
{
    switch (screen->phases[screen->mode]) {
    case 13:
        func_00172c04(transition_group(screen), 0);
        func_001770cc(screen->controls, 14, 0);
        func_001770cc(screen->controls, 1, 0);
        func_001770cc(screen->controls, 2, 0);
        func_001770cc(screen->controls, 3, 0);
        func_001770cc(screen->controls, 4, 0);
        func_001770cc(screen->controls, 5, 0);
        func_001770cc(screen->controls, 6, 0);
        func_001770cc(screen->controls, 7, 0);
        func_001770cc(screen->controls, 8, 0);
        func_001770cc(screen->controls, 9, 0);
        func_001770cc(screen->controls, 10, 0);
        func_001770cc(screen->controls, 11, 0);
        func_001770cc(screen->controls, 12, 0);
        func_001770cc(screen->controls, 13, 0);
        set_current_stage(screen, 14);
        break;
    case 14:
        /* [INFERENCE] The result/receiver contract is evidenced, but the
         * identity of this armlink-inlined, removed accessor is unknown. */
        if (tu441_transition_active(transition_group(screen)) == 0) {
            func_00172c28(transition_group(screen));
            func_001770cc(screen->controls, 14, 1);
            switch (screen->phases[0]) {
            case 2:
                func_001770cc(screen->controls, 1, 1);
                break;
            case 3:
                func_001770cc(screen->controls, func_00171c7c(screen), 1);
                break;
            }
            screen->mode = 0;
        }
        break;
    }
}

static int child_text(const struct W6ListController *owner, int animation, int child)
{
    return func_00171d88(owner, animation, child);
}

static struct PairCollection *transition_group(const struct TrainingScene *screen)
{
    return screen->transition;
}

static void set_current_stage(struct TrainingScene *screen, int stage)
{
    screen->phases[screen->mode] = stage;
}
