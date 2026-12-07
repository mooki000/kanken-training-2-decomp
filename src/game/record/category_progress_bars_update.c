#include "game/category_progress.h"
#include "game/widget_slots.h"

/* [INFERENCE] Update category progress bar slots (positions and scaled widths). */
static __inline void update_bar_slot(struct L044TrainingFrame *frame, int slot_index,
                                     int value, float height)
{
    if (frame->slots[slot_index] != 0) {
        float width = 2.23f;
        width *= (float)value;
        /* C99 6.7.2.1p13 null-preserving first-member pointer conversion (ResourceEvent::bound at +0x0). */
        func_001e5718((struct BoundDisplayObject *)frame->slots[slot_index]->object,
                      width, height);
    }
}

void func_001c134c(struct L044TrainingFrame *frame, const int *values, int count, float height)
{
    int i;
    /* ORIGINAL BUG: count is not bounds-checked against slots[5..16] (12 bar slots). */
    for (i = 0; i < count; ++i) {
        if (count != 12) {
            float step = 62.0f;
            func_0016c020(frame->slots, i + 5, -step, 71.0f - (float)i * step);
        }
        update_bar_slot(frame, i + 5, values[i], height);
    }
}
