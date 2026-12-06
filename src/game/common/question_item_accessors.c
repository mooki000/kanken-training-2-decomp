#include "game/character_panel.h"
#include "game/item_pages.h"
#include "game/text.h"

/* [INFERENCE] Tiny question-item/panel accessors inlined and removed by armlink. */
int tier4_page_count(const struct ItemPage *page)
{
    return page->count;
}

int tier4_item_identifier(const struct MenuItem *item)
{
    return (int)item->text.reserved00[3];
}

void tier4_panel_set_answer_id(struct CharacterPanel *panel, int id)
{
    panel->answer_id = id;
}
