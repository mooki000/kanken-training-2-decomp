/* ORIGINAL BUG: data_0023ecf4 (allocated with the non-throwing tagged startup allocator) is
 * passed unchecked to func_0017a4e8, which reads set->count unconditionally; the page it returns
 * (null for an empty set or a missing page table) is passed unchecked to func_0017a49c, which
 * dereferences it, and the returned item is read unchecked by the inlined accessors
 * ([INFERENCE] reachability of the null cases unproved). */
/* [INFERENCE] R1 removed-callee provenance: tier4_item_hint_id,
 * tier4_item_hint_detail_text and tier4_item_name_count are armlink-inlined and removed
 * candidate-only helpers under armlink5-inline-branchnop-v20; the original inlined
 * instructions do not independently prove historical helper identities. */
#include "game/controller.h"
#include "game/item_pages.h"
#include "game/item_text.h"
#include "game/messages.h"
#include "game/motion_screen.h"
#include "game/runtime.h"
#include "game/scene_classes.h"
#include "game/screen_operations.h"
#include "game/selection.h"
#include "game/selection_collections.h"
#include "game/training_screen.h"

/* [INFERENCE] Scene-11 follow-up refreshes; not yet decompiled. */
extern void func_001696b8(struct QuestionHandwritingScene *scene);
extern void func_001ddc98(struct QuestionHandwritingScene *scene);
/* [INFERENCE] Four-key slide-in template for the answer-row panel. */
extern const struct MotionKey data_00218788[4];

static struct ItemPage *current_page(const struct QuestionHandwritingScene *state)
{
    struct ItemPageSet *set = data_0023ecf4;
    int page = state->page;
    return func_0017a4e8(set, page);
}

static struct MenuItem *current_item(const struct QuestionHandwritingScene *state)
{
    return func_0017a49c(current_page(state), state->item, 0);
}

/* [INFERENCE] QuestionHandwritingScene: show the current item's two-line hint and,
 * when enabled, lay out one answer row per name entry (row height 70). */
void func_001690a8(struct QuestionHandwritingScene *scene, int enabled)
{
    struct MenuItem *item;
    float top;
    float bottom;
    int i;

    item = current_item(scene);
    if (tier4_item_hint_id(item) != 0 || tier4_item_hint_detail_text(item) != 0) {
        func_0017a43c(scene->base.message, tier4_item_hint_id(item),
                      tier4_item_hint_detail_text(item), 0);
    } else {
        func_0017a43c(scene->base.message, L"\x3000", L"\x3000", 0);
    }
    func_0017a258(scene->base.animation, func_0017a424(scene->base.message), 260.0f);
    func_0017a164(scene->base.indicators, func_0017a210(scene->base.animation));
    if (enabled == 0)
        return;
    if (scene->free_mode == 1)
        func_0017a034(scene->base.numbers, 1, scene->item + 1);
    if (scene->audio_mode != 0) {
        top = (float)(tier4_item_name_count(item) - 1) * 70.0f;
        bottom = (float)(tier4_item_name_count(item) + 2) * 70.0f;
        func_00179e40(scene->base.controls, 8, 0.0f, 0.0f, 0.0f, top);
        for (i = 0; i < 20; i++) {
            if (i < tier4_item_name_count(item))
                func_00179d48(scene->base.controls, 8, i, 1);
            else
                func_00179d48(scene->base.controls, 8, i, 0);
        }
        if (scene->item == 0 && scene->first_flag == 1) {
            struct MotionKey keys[4];
            func_00179e00(scene->base.controls, 8, 0.0f, bottom);
            func_00192720(keys, data_00218788, sizeof(keys));
            keys[0].value = bottom;
            func_0016cf80(scene->base.controls, 8, keys);
        } else {
            func_00179e00(scene->base.controls, 8, 0.0f, 0.0f);
        }
        func_001ddc98(scene);
    } else {
        func_001696b8(scene);
    }
}
