#include "game/command_state.h"
#include "game/pane_descriptors.h"
#include "game/screen.h"

struct MountainSlot {
    struct ResourceEvent *object;
    const struct NameTable *table;
};

struct MountainSlotPanel {
    unsigned char reserved00[0x0c];
    struct MountainSlot *slots[4];
};

void func_001702fc(struct MountainSlotPanel *panel, int index, int table_index)
{
    struct MountainSlot *slot = panel->slots[index];
    if (slot != 0 && slot->object == 0) {
        const struct NameTable *table = bss_0024716c[table_index];
        int layer = 3;
        float z;
        int flag = 0;

        slot->table = table;
        if (index == 0) {
            z = 0.5f;
        } else if (index == 1) {
            z = 0.7f;
        } else if (index != 2) {
            z = 1.3f;
            layer = 4;
        } else {
            z = 1.0f;
        }
        slot->object = func_0017a818(table, layer, flag, 0.0f, 0.0f, z);
    }
}
