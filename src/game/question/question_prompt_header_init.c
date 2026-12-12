/* [INFERENCE] R1 removed-helper identities: tier4_page_count and r41279_item_category.
 * Their separate objects witness the rewrites, not historical source names. */
#include "game/item_pages.h"
#include "game/item_text.h"
#include "game/messages.h"
#include "game/scene_classes.h"
#include "game/selection.h"
#include "game/selection_collections.h"
#include "game/text.h"
#include "game/text_choices.h"
#include "game/training_screen.h"
#include "game/w11_control.h"

/* [INFERENCE] The ten kanji digit strings (0x00218830). */
struct KanjiDigitTable {
    const unsigned short *entries[10];
};
extern const struct KanjiDigitTable data_00218830;

/* The output parameter preserves the matching register choice for the quotient. */
static void extract_tens_digit(int total, int *out)
{
    *out = total / 10;
}

static struct ItemPage *current_page(struct QuestionHandwritingScene *scene)
{
    struct ItemPageSet *set = data_0023ecf4;
    int page = scene->page;
    return func_0017a4e8(set, page);
}

/* [INFERENCE] Builds the question-count subtitle ("CBL※全" + kanji count +
 * "問") and selects the prompt header text before configuring the message
 * layout and its scroll bar. */
void func_001de2c0(struct QuestionHandwritingScene *scene)
{
    unsigned short text[128];
    struct KanjiDigitTable digits = data_00218830;
    /* ORIGINAL BUG: the page lookup can return null; the count accessor
     * assumes a page exists. No failing game input is known. */
    int total = tier4_page_count(func_0017a4e8(data_0023ecf4, scene->page));
    int tens;
    int ones;
    const unsigned short *title;
    float width;

    func_00178f28(text, 0x80, L"CBL\x203b\x5168");
    extract_tens_digit(total, &tens);
    if (tens >= 2) {
        /* ORIGINAL BUG: totals of 100 or more index beyond the ten digits. */
        func_00177bf4(text, 0x80, digits.entries[tens], 1);
    }
    if (tens >= 1) {
        func_00177bf4(text, 0x80, L"\x5341", 1);
    }
    ones = total % 10;
    if (ones >= 1) {
        func_00177bf4(text, 0x80, digits.entries[ones], 1);
    }
    func_00177bf4(text, 0x80, L"\x554f", 1);

    switch (scene->mode) {
    case 3:
        title = func_001ebe04(scene->prompts, 11, (unsigned)(func_00171d24(11) - 1));
        break;
    case 2:
        if (func_00178144() == 31) {
            struct MenuItem *item = func_0017a49c(current_page(scene), scene->item, 0);
            int category = r41279_item_category(item);
            title = func_00177bcc(scene->prompts, func_001795bc(), category);
            break;
        }
        /* fall through */
    case 1:
        title = func_00177bcc(scene->prompts, func_001795bc(), func_00178144());
        break;
    default:
        title = func_001ebe04(scene->prompts, (unsigned)func_001795bc(), (unsigned)scene->page);
        break;
    }

    func_0017a43c(scene->base.message, title, scene->mode != 1 ? text : 0, 0);
    width = func_0017a424(scene->base.message);
    func_0017a258(scene->base.animation, width, 260.0f);
    func_0016f174(scene->base.animation, 1);
    func_0017a164(scene->base.indicators, func_0017a210(scene->base.animation));
}
