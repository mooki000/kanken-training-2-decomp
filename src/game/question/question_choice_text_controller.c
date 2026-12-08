/* [INFERENCE] R1 removed-helper identities: tier4_item_hint_id, tier4_item_hint_detail_text, tier4_page_count and tier4_item_name_count.
 * Their separate objects witness the rewrites, not historical source names. */
#include "game/animation.h"
#include "game/character_panel.h"
#include "game/controller.h"
#include "game/item_pages.h"
#include "game/item_text.h"
#include "game/messages.h"
#include "game/scene_classes.h"
#include "game/screen.h"
#include "game/screen_operations.h"
#include "game/selection.h"
#include "game/selection_collections.h"
#include "game/text.h"
#include "game/training_screen.h"
#include "game/w11_control.h"

static struct ItemPage *current_page(const struct QuestionChoiceScene *scene)
{
    struct ItemPageSet *set = data_0023ecf4;
    int page = scene->page;
    return func_0017a4e8(set, page);
}

static struct MenuItem *current_item(const struct QuestionChoiceScene *scene)
{
    return func_0017a49c(current_page(scene), scene->item, 0);
}

/* [INFERENCE] Shows the current item's prompt and, when `reset` is set, rebuilds
 * the counters, the answer characters and the choice list. */
void func_00179ad8(struct QuestionChoiceScene *scene, int reset)
{
    struct ItemPage *page = current_page(scene);
    struct MenuItem *item = current_item(scene);
    int i;

    /* ORIGINAL BUG: failed page/item lookups are used without null checks. */
    if (tier4_item_hint_id(item) != 0 || tier4_item_hint_detail_text(item) != 0)
        func_0017a43c(scene->base.message, tier4_item_hint_id(item),
                      tier4_item_hint_detail_text(item), 0);
    else
        func_0017a43c(scene->base.message, L"\x3000", L"\x3000", 0);

    func_0017a258(scene->base.animation, func_0017a424(scene->base.message), 260.0f);
    func_0017a164(scene->base.indicators, func_0017a210(scene->base.animation));

    if (reset) {
        for (i = 0; i < 20; ++i)
            func_0017a0e0(scene->base.display, i + 4, 0);
        func_0017a034(scene->base.numbers, 1, scene->item + 1);
        func_0017a034(scene->base.numbers, 2, tier4_page_count(page));
        func_00179ed4(scene->base.characters, 0);
        for (i = 0; i < 7; ++i) {
            int character = func_0015f6d0(page, scene->item, i);
            if (character == 0)
                break;
            func_0016e61c(scene->base.characters, i, character);
        }
        func_001b5ddc(scene->base.characters);
        if (func_0015f834(page, scene->item))
            func_00179e5c(scene->base.characters, 0, 0);
        else
            func_00179e5c(scene->base.characters, 1, 0);
        if (scene->audio_mode != 0 && reset != 0) {
            func_00179e40(scene->base.controls, 2, 0.0f, 0.0f, 0.0f,
                          (float)(tier4_item_name_count(item) - 1) * 70.0f);
            func_00179e00(scene->base.controls, 2, 0.0f, 0.0f);
            for (i = 0; i < 20; ++i) {
                if (i < tier4_item_name_count(item))
                    func_00179d48(scene->base.controls, 2, i, 1);
                else
                    func_00179d48(scene->base.controls, 2, i, 0);
            }
            func_0015feb4(scene);
        }
        func_00160014(scene);
    }
}
