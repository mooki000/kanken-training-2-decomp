#include "game/category_progress.h"
#include "game/radar.h"
#include "game/resource_descriptors.h"
#include "game/selection_components.h"


void func_001ae2e4(struct W19SelectionPanel *panel)
{
    int index = 0;
    int word;
    int bit;
    struct SelectionCell *slot;
    struct ResourceEvent *object;
    struct SelectionCell *radar_slot;
    struct RadarWidget *radar;

    for (word = 0; word < panel->controller.word_count; ++word) {
        for (bit = 0; bit < panel->controller.bits_per_word; ++bit) {
            {
                unsigned int mask = 1u << bit;
                if (panel->controller.masks[word] & mask) {
                    slot = panel->slots[index];
                    if (slot != 0 && slot->object == 0) {
                        slot->object = func_0017a818(
                            bss_00247098[index],
                            4, 0, 0.0f, 0.0f, 1.0f);
                    }
                }
            }
            ++index;
            /* The break exits only the inner bit loop. The constructor (func_001ae908)
             * gives the panel one mask word, so the outer loop makes a single pass. */
            if (index >= 12)
                break;
        }
    }

    panel->texture_slot = func_0017fe60(-1, 8, panel->archive_index, 0, 1);

    for (index = 12; index <= 21; ++index) {
        slot = panel->slots[index];
        if (slot != 0 && slot->object == 0) {
            object = func_00170a20(panel->texture_slot, 4, 0, 2, 0.0f, 0.0f, 1.2f);
            if (object != 0)
                slot->object = object;
        }
    }

    radar_slot = panel->slots[24];
    if (radar_slot != 0) {
        radar = func_001e5738(3, 73.0f, 0.0f, 4, 1, 23.0f, 1.1f);
        func_001705a8(radar, 81.0f / 255.0f, 212.0f / 255.0f, 204.0f / 255.0f, 0.0f);
        /* C99 6.7.2.1p13 null-preserving first-member pointer conversion (RadarWidget::event at +0x0). */
        radar_slot->object = (struct ResourceEvent *)radar;
    }

    panel->selected = -1;
    panel->enabled = 0;
}
