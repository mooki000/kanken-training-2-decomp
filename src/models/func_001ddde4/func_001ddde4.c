/* ORIGINAL BUG: data_0023ecf4 (allocated via non-throwing startup allocator) is passed
 * unchecked to func_0017a4e8, which dereferences set->count unconditionally, and returned
 * page/item pointers are dereferenced unchecked ([INFERENCE] reachability unproved). */
#include "game/selection.h"
#include "game/item_pages.h"
#include "game/item_text.h"
#include "game/text.h"
#include "game/notification.h"
#include "game/character_panel.h"
#include "game/scene_classes.h"
#include "game/screen_operations.h"
/* [INFERENCE] The item identifier/category accessors may have been armlink-inlined
 * and removed; these supplied operations do not establish historical identities. */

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

void func_001ddde4(struct QuestionHandwritingScene *state, int result)
{
    struct ItemPage *page;
    struct MenuItem *item;
    int grade;
    int identifier;
    int count;
    int index;
    int value;
    if (state->mode == 3) {
        struct TransformEntry *record = func_00174454(10, 0);
        if (result == 1)
            record->count++;
        return;
    }
    /* ORIGINAL BUG: the original dereferences page/item lookup results unchecked. */
    page = current_page(state);
    item = current_item(state);
    grade = func_001795bc();
    identifier = r41279_item_identifier(current_item(state));
    func_001dc918(grade, identifier, -1);
    if (result == 1)
        func_001dc744(grade, identifier, -1);
    func_0015f840(page, state->item, result != 0);
    if (state->mode == 1) {
        count = func_001dc150();
        if (count < 999)
            func_001dc170(count + 1);
        if (result == 1) {
            count = func_001dc160();
            if (count < 999)
                func_001dc230(count + 1);
            func_001dbfdc(grade, r41279_item_category(item), identifier);
        } else {
            func_001dbcec(grade, r41279_item_category(item), identifier);
            goto copy_values;
        }
    }
    if (result == 1)
        func_001dbbd4(0);
copy_values:
    if (!state->suppress_results) {
        for (index = 0; index < 7; ++index) {
            value = func_0016e03c(state->base.characters, index);
            if (value == 0)
                break;
            func_0015f724(page, state->item, index, value);
        }
    }
}
