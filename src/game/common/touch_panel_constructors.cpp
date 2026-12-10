#include "game/character_panel.h"
#include "game/selection_components.h"

/* [INFERENCE] Constructors of the two touch panels published by the screen
 * resource manager: the statistics panel (W19SelectionPanel, getter 001ada1c,
 * +0x88) and the character panel (CharacterPanel, getter 001b50bc, +0x7c).
 * Each panel owns one mask word. A slot allocated by a previous initialization
 * is retained, while the input snapshots are always replaced.
 *
 * Qualifications (output-shaping, both constructors):
 * - the mask/slot initialization is one inline helper and the input allocation
 *   a separate loop; folding them changes the schedule;
 * - the word count is the quotient (bits_per_word + 31) / 32 computed from the
 *   stored width, and only mask word 0 is cleared, as in the image. */
template<typename Panel, typename Slot, int Count>
static inline void prepare_slots(Panel *panel)
{
    panel->controller.bits_per_word = 32;
    panel->controller.word_count = (panel->controller.bits_per_word + 31) / 32;
    panel->controller.masks[0] = 0;
    for (int i = 0; i < Count; ++i) {
        if (!panel->slots[i])
            panel->slots[i] = new (data_002232d5) Slot;
    }
}

/* Statistics slots are four-byte SelectionCell allocations. */
W19SelectionPanel::W19SelectionPanel()
{
    prepare_slots<W19SelectionPanel, SelectionCell, 25>(this);
    for (int i = 0; i < 12; ++i)
        inputs[i] = new (data_002232d5) InputSnapshot;
}

/* Character slots are full 0x34-byte WidgetSlot allocations. */
CharacterPanel::CharacterPanel()
{
    prepare_slots<CharacterPanel, WidgetSlot, 27>(this);
    for (int i = 0; i < 2; ++i)
        inputs[i] = new (data_002232d5) InputSnapshot;
}
