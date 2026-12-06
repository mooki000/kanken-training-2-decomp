#ifndef GAME_ITEM_ENTRIES_H
#define GAME_ITEM_ENTRIES_H

#include "game/runtime.h"

#include "game/item_pages.h"


struct W8EntryList {
    unsigned char reserved00[0x10];
    int count;
    struct ItemPage **entries;
};

#ifdef __cplusplus
extern "C" {
#endif
extern void *func_0019d788(unsigned size);
extern struct ItemPage *func_0015f84c(struct ItemPage *entry);
/* [INFERENCE] Candidate-only field accessors; historical identities unknown. */
int w19_item_category(const struct ItemPage *entry);
unsigned w19_item_value(const struct ItemPage *entry);
extern int func_001e5d38(const struct W8EntryList *list, int category);
extern void func_00167860(struct ItemPageSet *set, int count);
extern void func_001676bc(struct ItemPageSet *set, struct ItemPage *page,
                          int index, int extra, int kind, int mode);
extern void func_001e6df8(struct ItemPageSet *set);
extern void func_001e6f40(struct ItemPageSet *set);
extern void func_001e612c(struct ItemPageSet *set);
extern void func_001e6624(struct ItemPageSet *set);
extern void func_001e6a14(struct ItemPageSet *set);
/* [INFERENCE] armlink-inlined ItemPage::limit setter removed by --remove;
 * identity is inferred from the byte store at ItemPage+0x14. */
extern void set_item_page_limit(struct ItemPage *page, int limit);
#ifdef __cplusplus
}
#endif

#endif
