/* ORIGINAL BUG: data_0023ecf4 (allocated via non-throwing startup allocator) is passed
 * unchecked to func_0017a4e8, which dereferences set->count unconditionally, and returned
 * page/item pointers are dereferenced unchecked ([INFERENCE] reachability unproved). */
/* [INFERENCE] R1 removed-callee provenance: tier4_page_count, tier4_item_hint_id, tier4_panel_set_answer_id, and r41279_item_identifier are armlink-inlined and
 * removed candidate-only helpers under armlink5-inline-branchnop-v20; the
 * original inlined instructions do not independently prove historical helper
 * identities or translation-unit boundaries. */
#include "game/character_panel.h"
#include "game/item_pages.h"
#include "game/item_text.h"
#include "game/scene_classes.h"
#include "game/screen_operations.h"
#include "game/selection.h"
#include "game/training_screen.h"

static ItemPage *get_page(ItemPageSet *set, int idx) { return func_0017a4e8(set, idx); }
void func_001686dc(QuestionHandwritingScene *scene, int reset)
{
    ItemPage *page = get_page(data_0023ecf4, scene->page);
    int idx = 0;
    scene->score = 100;
    scene->answer_index = idx;
    if (reset != 0) {
        func_00177c58(scene, idx);
        func_00177c58(scene, -7);
    }
    /* ORIGINAL BUG: func_0017a4e8 may return null; page is passed unchecked to tier4_page_count. */
    if (scene->free_mode == 1) {
        func_0017a034(scene->numbers, 1, scene->item + 1);
        func_0017a034(scene->numbers, 2, tier4_page_count(page));
    }
    switch (scene->display_mode) {
    case 0:
        func_00170e50(scene->navigation, 9);
        func_00179964(scene->characters);
        func_00179724(scene->characters, 0, 0);
        func_00179600(scene->controls, 8, 0);
        func_00168f40(scene->characters, 0);
        func_00168f10(scene->characters, 0);
        break;
    case 1:
        func_001795cc(scene->navigation, 9, -1);
        func_001b5a34(scene->characters, 0);
        if (scene->audio_mode == 1) {
            func_00179724(scene->characters, 1, -1);
            func_00177c58(scene, -4);
        } else {
            func_00179724(scene->characters, 2, 0);
            func_00177c58(scene, -5);
        }
        func_00179600(scene->controls, 8, 1);
        func_00168f40(scene->characters, 0);
        func_00168f10(scene->characters, 0);
        break;
    case 2: {
        func_00168f40(scene->characters, tier4_item_hint_id(func_0017a49c(get_page(data_0023ecf4, scene->page), scene->item, 0)));
        func_00168f10(scene->characters, 1);
        func_00170e50(scene->navigation, 9);
        func_00179964(scene->characters);
        func_00179724(scene->characters, 0, 0);
        func_00179600(scene->controls, 8, 0);
        break;
    }
    }
    func_0016dc50(scene->characters, scene->answer_index);
    if (scene->mode == 3) {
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
    func_001793e4(scene->characters, 0);
    func_00179d48(scene->controls, scene->control_index, 0, 1);
    func_00179d48(scene->controls, scene->control_index, 1, 0);
}
