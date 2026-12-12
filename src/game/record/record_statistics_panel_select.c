#include "game/selection_components.h"

/* [INFERENCE] Both helpers are called only here. The first receives the
 * interactive category; the second updates the radar from the summary rows. */
extern void func_001adadc(struct W19SelectionPanel *panel, int category);
extern void func_001adcf4(struct W19SelectionPanel *panel, int index,
                          struct CategorySummaryEntry *entries);

/* [INFERENCE] The bulk pass inlines the event dispatch of func_001ae888;
 * the two single-cell reveals below call it out of line. The helper split,
 * argument and case order, and normalization to a boolean before the loop
 * are output-shaping. The one bulk call here always requests hidden. */
static void set_event_active(int active, struct ResourceEvent *event)
{
    if (event == 0)
        return;
    switch (func_0017a9a0(&event->bound.base, 0)) {
    case 3: func_00195a08(&event->bound.base, 0, active); break;
    case 6: func_001826fc(&event->bound.base, active); break;
    case 5: func_0015e948(&event->bound.base, active); break;
    }
}

static void set_cell_active(struct W19SelectionPanel *panel, int index, int active)
{
    struct SelectionCell *cell = panel->slots[index];
    if (cell != 0)
        set_event_active(active, cell->object);
}

static void set_all_active(struct W19SelectionPanel *panel, int active)
{
    int enabled = active != 0;
    int i;
    for (i = 0; i < 25; ++i)
        set_cell_active(panel, i, enabled);
}

static void show_category(struct W19SelectionPanel *panel, int category)
{
    func_001adc0c(panel, category);
    func_001ae888(panel, category, 1);
}

/* [INFERENCE] RecordScene supplies mode 0 (display only), ExamScene mode 1
 * (touch enabled). A cleared selection hides the cells without resetting
 * the previous mode, hover or value. */
void func_001ae75c(struct W19SelectionPanel *panel, int category,
                   struct CategorySummaryEntry *entries, int mode)
{
    set_all_active(panel, 0);
    panel->selected = category;
    if (category == -1)
        return;

    /* ORIGINAL BUG: no range check after the -1 sentinel. If the preceding
     * updates return, a category below -1 or above 24 indexes outside slots
     * in func_001ae888. [INFERENCE] Both scenes expect 0..11; reachability
     * of an invalid selection is unproved. */
    panel->enabled = mode;
    if (mode == 0) {
        panel->hovered = -1;
    } else {
        panel->hovered = 0;
        panel->value = 0;
        func_001adadc(panel, category);
    }
    show_category(panel, category);
    func_001adcf4(panel, 24, entries);
    func_001ae888(panel, 24, 1);
}
