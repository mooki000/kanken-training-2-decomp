#include "game/category_progress.h"

/* [INFERENCE] The progress panel owns four separately allocated slots.
 * OUTPUT-SHAPING: the indexed lookup, single-slot reset and whole-panel
 * pass are separate inline candidates. Folding lookup into reset unrolls
 * the loop; moving the pass into the entry changes allocation. */
static struct ProgressSlot *progress_slot(struct ProgressPanel *panel, int index)
{
    return panel->slots[index];
}

static void reset_slot(struct ProgressPanel *panel, int index)
{
    struct ProgressSlot *slot = progress_slot(panel, index);
    if (slot) {
        slot->object = 0;
        slot->table = 0;
        slot->flag = 0xff;
        slot->timer = 0;
    }
}

static void clear_slots(struct ProgressPanel *panel)
{
    int i;
    for (i = 0; i < 4; ++i)
        reset_slot(panel, i);
}

/* The marker and percentage displays are updated by func_001af00c and
 * func_001af154 respectively. The level display is selected separately. */
void func_00170298(struct ProgressPanel *panel)
{
    clear_slots(panel);
    func_001702fc(panel, 1, 5);
    func_001702fc(panel, 3, 10);
}
