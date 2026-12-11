#include "game/category_progress.h"
#include "game/command_state.h"
#include "game/functions.h"
#include "game/item_text.h"
#include "game/selection.h"
#include "game/sequence.h"
#include "game/training_screen.h"

struct CategorySummaryEntry {
    int category;
    int total;
    int cleared;
};

extern void func_001ae75c(struct W19SelectionPanel *panel, int category,
                          struct CategorySummaryEntry *entries, int mode);

int func_001ed464(struct RecordScene *state)
{
    int selection;
    if (state->category == state->previous_category)
        return 0;
    selection = state->category;

    switch (state->count_phase) {
    case 0:
        state->attempted[0] = 0;
        state->attempted[1] = 0;
        state->attempted[2] = 0;
        state->attempted[3] = 0;
        state->attempted[4] = 0;
        state->attempted[5] = 0;
        state->attempted[6] = 0;
        state->attempted[7] = 0;
        state->attempted[8] = 0;
        state->attempted[9] = 0;
        state->attempted[10] = 0;
        state->attempted[11] = 0;
        state->correct[0] = 0;
        state->correct[1] = 0;
        state->correct[2] = 0;
        state->correct[3] = 0;
        state->correct[4] = 0;
        state->correct[5] = 0;
        state->correct[6] = 0;
        state->correct[7] = 0;
        state->correct[8] = 0;
        state->correct[9] = 0;
        state->correct[10] = 0;
        state->correct[11] = 0;
        func_00171a34(state->base.records, selection, -1, 1);
        func_00172f38(state->base.records);
        state->count_phase = 1;
        break;
    case 1:
        if (!func_00172f28(state->base.records)) {
            int count = func_001698f4(selection, -1);
            int i;
            for (i = 0; i < count; ++i) {
                int member = func_001678c0(state->base.records, i);
                int cat = func_00167590(selection, member);
                if (func_001dc90c(selection, i, -1)) {
                    /* ORIGINAL BUG: cat from func_00167590 is not bounds-checked against [0, 11]. */
                    ++state->attempted[cat];
                    if (func_001dc574(selection, i, -1))
                        ++state->correct[cat];
                }
            }
            state->count_phase = 2;
        }
        break;
    case 2: {
        struct CategorySummaryEntry entries[12];
        int cat_count;
        int i;
        func_00172e60(state->base.records);
        func_0019df08(entries, sizeof(entries));
        cat_count = func_00171d24(selection);
        /* ORIGINAL BUG: cat_count and entries[i].category are not bounds-checked against 12. */
        for (i = 0; i < cat_count; ++i) {
            entries[i].category = func_001dd364(selection, i);
            entries[i].total += state->attempted[entries[i].category];
            entries[i].cleared += state->correct[entries[i].category];
        }
        func_001ae75c(state->base.statistics, selection, entries, 0);
        state->previous_category = state->category;
        state->count_phase = 0;
        return 0;
    }
    }
    return 1;
}
