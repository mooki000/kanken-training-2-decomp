/* [INFERENCE] Two-cell twin of func_001af258 (screen_set_four_slots_active.c):
 * toggles the display object of each SelectionSet2 cell by its object type. The helper
 * layering follows the twin and is output-shaping (one flattened loop mismatches). */
#include "game/screen.h"
#include "game/selection.h"
#include "game/selection_collections.h"

static void set_display_active(struct ResourceEvent *object, int enabled)
{
    if (!object) return;
    switch (func_0017a9a0(&object->bound.base, 0)) {
    case 3: func_00195a08(&object->bound.base, 0, enabled); break;
    case 6: func_001826fc(&object->bound.base, enabled); break;
    case 5: func_0015e948(&object->bound.base, enabled); break;
    }
}

static void set_cell_active(struct SelectionCell *cell, int enabled)
{
    if (cell) set_display_active(cell->object, enabled);
}

static void set_index_active(struct SelectionSet2 *panel, int index, int enabled)
{
    set_cell_active(panel->cells[index], enabled);
}

static void set_both_active(struct SelectionSet2 *panel, int enabled)
{
    int i; for (i = 0; i < 2; ++i) set_index_active(panel, i, enabled);
}

void func_00173e48(struct SelectionSet2 *panel, int active)
{
    set_both_active(panel, active);
}
