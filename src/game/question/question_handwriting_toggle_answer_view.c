/* [INFERENCE] R1 removed-helper identities: r41279_item_category, r41279_item_identifier and tier4_panel_set_answer_id.
 * Their separate objects witness the rewrites, not historical source names. */
#include "game/animation.h"
#include "game/character_panel.h"
#include "game/item_pages.h"
#include "game/item_text.h"
#include "game/scene_classes.h"
#include "game/screen.h"
#include "game/selection.h"
#include "game/selection_collections.h"
#include "game/text.h"
#include "game/training_screen.h"
#include "game/w11_control.h"

static struct ItemPage *current_page(const struct QuestionHandwritingScene *scene)
{
    struct ItemPageSet *set = data_0023ecf4;
    int page = scene->page;
    return func_0017a4e8(set, page);
}

static void set_pair(struct ChoiceCollection *indicators, int enabled, int page, int category)
{
    func_001b7530(indicators, enabled, page, category);
}

static struct MenuItem *current_item(const struct QuestionHandwritingScene *scene)
{
    return func_0017a49c(current_page(scene), scene->item, 0);
}

/* [INFERENCE] Switches the handwriting question between the answer view
 * (show_answer != 0) and the question view. */
void func_001ddfb4(struct QuestionHandwritingScene *scene, int show_answer)
{
    scene->elapsed = 0.0f;
    /* ORIGINAL BUG: failed page/item lookups are used without null checks. */
    if (show_answer != 0) {
        int category;
        func_0017a6f4(scene->base.buttons, 6);
        func_001795cc(scene->base.navigation, 8, -1);
        func_00170e50(scene->base.navigation, 7);
        func_00170e50(scene->base.navigation, 9);
        func_00179600(scene->base.controls, scene->control_index, 0);
        func_00179600(scene->base.controls, 2, 0);
        func_001b54e8(scene->base.characters, 0);
        func_0016de28(scene->base.animation, 0);
        func_0017a164(scene->base.indicators, 0);
        func_001b7598(scene->base.indicators);
        category = r41279_item_category(current_item(scene));
        set_pair(scene->base.indicators, 1, scene->page, category);
        func_0016e1c8(scene->base.indicators, 5, 0);
        func_00169018(scene, 0);
        func_00166f1c(scene->base.numbers, 0, 0);
        func_00166f1c(scene->base.numbers, 1, 0);
        func_00166f1c(scene->base.numbers, 2, 0);
    } else {
        if (scene->mode == 1)
            func_00176ae8(scene->base.buttons, 4, 10);
        else
            func_00176ae8(scene->base.buttons, 4, 8);
        func_001795cc(scene->base.navigation, 7, -1);
        func_00170e50(scene->base.navigation, 8);
        func_00179600(scene->base.controls, scene->control_index, 1);
        func_00179600(scene->base.controls, 2, 1);
        func_001770cc(scene->base.controls, 0, 0);
        func_001770cc(scene->base.controls, 2, 0);
        func_0016de28(scene->base.animation, 1);
        func_0017a164(scene->base.indicators, func_0017a210(scene->base.animation));
        func_001b7424(scene->base.indicators, scene->page);
        if (scene->mode != 0)
            func_0016e1c8(scene->base.indicators, 5, 1);
        func_001b54e8(scene->base.characters, 1);
        if (scene->mode == 3) {
            func_00179398(scene->base.characters, 7, 0);
        } else {
            struct MenuItem *item = current_item(scene);
            int id;
            tier4_panel_set_answer_id(scene->base.characters, r41279_item_identifier(item));
            id = r41279_item_identifier(item);
            func_001794e8(scene->base.characters, func_00169920(func_001795bc(), id, -1));
        }
        func_0016de90(scene->base.scalar, 5);
        func_00173ef4(scene->base.optional_panel);
        func_001b7530(scene->base.indicators, 0, 0, 0);
        if (scene->mode == 0)
            func_00166f1c(scene->base.numbers, 0, 1);
        func_00166f1c(scene->base.numbers, 1, (signed char)scene->free_mode);
        func_00166f1c(scene->base.numbers, 2, (signed char)scene->free_mode);
    }
}
