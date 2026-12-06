#include "game/controller_transitions.h"
#include "game/screen.h"
#include "game/resource_tables.h"
#include "game/selection_components.h"
#include "game/messages.h"

void func_001dcdd0(struct W11TextResource *list)
{
    if (list->state) {
        if (list->state == -1) {
            list->state = 0;
        } else if (list->state == 1 && !func_0019efd0()) {
            int count;
            const struct W11TextEntry *entry;
            list->entries = (const struct W11TextEntry *)func_001971a0(15, 0);
            count = 0;
            entry = list->entries;
            for (;;) {
                if (!entry->text_offset)
                    break;
                ++count;
                ++entry;
            }
            list->count = count;
            list->state = 2;
        }
    }
}
