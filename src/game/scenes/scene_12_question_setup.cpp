/* ORIGINAL BUG: data_0023ecf4 (allocated via non-throwing startup allocator) is passed
 * unchecked to func_0017a4e8, which dereferences set->count unconditionally, and returned
 * page/item pointers are dereferenced unchecked ([INFERENCE] reachability unproved). */
/* [INFERENCE] R1 removed-callee provenance: tier4_page_count, tier4_panel_set_answer_id, and r41279_item_identifier are armlink-inlined and
 * removed candidate-only helpers under armlink5-inline-branchnop-v20; the
 * original inlined instructions do not independently prove historical helper
 * identities or translation-unit boundaries. */
#include "game/controller.h"
#include "game/character_panel.h"
#include "game/item_pages.h"
#include "game/item_text.h"
#include "game/messages.h"
#include "game/scene_classes.h"
#include "game/screen_operations.h"
#include "game/selection.h"
#include "game/training_screen.h"

static void set_character_panel_state(QuestionChoiceScene *scene, int enabled)
{
    func_001793e4(scene->characters, enabled);
    func_0017939c(scene->characters, enabled);
}

static ItemPage *get_page(ItemPageSet *set, int idx) { return func_0017a4e8(set, idx); }
void func_0015f8f0(QuestionChoiceScene *scene)
{
    ItemPage *page = get_page(data_0023ecf4, scene->page);
    /* ORIGINAL BUG: func_0017a4e8 may return null; page is passed unchecked to tier4_page_count. */
    func_0017a034(scene->numbers, 1, scene->item + 1);
    func_0017a034(scene->numbers, 2, tier4_page_count(page));
    func_001b7424(scene->indicators, scene->page);
    switch (scene->display_mode) {
    case 0:
        func_00170e50(scene->navigation, 9);
        func_00179964(scene->characters);
        func_00179724(scene->characters, 0, 0);
        func_00179600(scene->controls, 2, 0);
        break;
    case 1:
        func_001795cc(scene->navigation, 9, -1);
        func_001b5a34(scene->characters, 1);
        if (scene->audio_mode == 1)
            func_00179724(scene->characters, 1, -1);
        else
            func_00179724(scene->characters, 2, 0);
        func_00179600(scene->controls, 2, 1);
        break;
    }
    if (scene->selection == 3) {
        func_00179398(scene->characters, 7, 0);
    } else {
        /* ORIGINAL BUG: page and item lookups are dereferenced unchecked. */
        MenuItem *item = func_0017a49c(get_page(data_0023ecf4, scene->page),
                                       scene->item, 0);
        tier4_panel_set_answer_id(scene->characters, r41279_item_identifier(item));
        int id = r41279_item_identifier(item);
        int slot = func_00169920(func_001795bc(), id, -1);
        func_001794e8(scene->characters, slot);
    }
    set_character_panel_state(scene, 0);
    func_0017a258(scene->animation, func_0017a424(scene->message), 260.0f);
    func_00179d48(scene->controls, 0, 0, 1);
    func_00179d48(scene->controls, 0, 1, 0);
}
