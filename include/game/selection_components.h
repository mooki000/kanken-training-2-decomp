#ifndef GAME_SELECTION_COMPONENTS_H
#define GAME_SELECTION_COMPONENTS_H
#include <stddef.h>

#include "game/screen.h"
#include "game/input.h"
#include "game/resource_tables.h"
#include "game/selection_collections.h"

struct W11TextResource;
struct PackedRecordSet;
struct W11jItemController;
struct W6ListController;
struct AbilityIntroScene;
struct TransformTarget;

/* Published component at ScreenResourceManager +0x88. The tail wrapper also
 * supplies its reached count even though the input updater ignores that word. */
struct W19SelectionPanel {
    struct WidgetController controller;
    struct SelectionCell *slots[25];
    struct InputSnapshot *inputs[12];
    int selected, hovered, previous_hovered, value;
    int archive_index;
    int texture_slot;
    int enabled;
    int active;
#ifdef __cplusplus
    W19SelectionPanel();
    /* [INFERENCE] 0x001ae9e4: registered for the function-local static of func_001ada1c. */
    ~W19SelectionPanel();
#endif
};
struct DeferredResourceEntry16 {
    unsigned key;
    unsigned fields[3];
};
/* One row of the category summary func_001ae75c shows on the statistics panel:
 * category id, item total and cleared count (record and exam scenes). */
struct CategorySummaryEntry {
    int category;
    int total;
    int cleared;
};

#ifdef __cplusplus
extern "C" {
#endif
/* Accessors of the statistics panel (ScreenResourceManager +0x88). They were
 * declared on SelectionOwner, a 0xc0-byte shadow of this panel in
 * game/sound_track.h (selection = selected +0xa0, identifier = value +0xac,
 * flags = active +0xbc), retired in c051. */
extern int func_001ada74(const struct W19SelectionPanel *panel);
extern int func_001ada88(struct W19SelectionPanel *panel);
extern void func_001adac8(struct W19SelectionPanel *panel, int selected_index);
/* [INFERENCE] Not yet credited; the body uses all four arguments and walks
 * panel->slots. Callers: func_001ed464 (mode 0), func_00178154 (mode 1). */
extern void func_001ae75c(struct W19SelectionPanel *panel, int category,
                          struct CategorySummaryEntry *entries, int mode);
extern void func_001adc0c(struct W19SelectionPanel *panel, int index);
/* [INFERENCE] The category summary activates its selected cell and the common
 * cell at index 24. Both calls use the panel itself, not a menu Screen. */
extern void func_001ae888(struct W19SelectionPanel *panel, int index, int active);
extern void func_0016bde0(struct TransformTarget *const *objects, int index,
    int mode, float x, float y);
extern void func_001c3d14(struct TransformTarget *const *objects, int index,
    int selection, const wchar_t *detail);
extern int func_0016d160(struct TransformTarget *target);
extern void func_0016d1b0(struct TransformTarget *target);
extern void func_001adff8(struct W19SelectionPanel *panel);
extern void func_001ae00c(struct W19SelectionPanel *panel, int count);
extern void func_001ab590(struct AbilityIntroScene *scene, int target);
extern void func_001abf24(struct AbilityIntroScene *screen);
extern void func_001acb38(struct AbilityIntroScene *screen);
extern void func_001ab680(struct AbilityIntroScene *screen);
extern void func_001737c0(struct AbilityIntroScene *screen, int enabled);
extern void func_001dcdd0(struct W11TextResource *list);
extern void func_001dcf4c(struct PackedRecordSet *list);
extern void func_001b3564(struct W11jItemController *controller);
extern void func_001b38c4(struct W11jItemController *controller, int index);
extern void func_001e9e7c(struct W6ListController *collection);
extern void func_001e8c74(struct W6ListController *collection, int index);
#ifdef __cplusplus
}
#endif

#endif
