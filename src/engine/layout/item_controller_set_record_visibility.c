#include "game/w11_control.h"

/* [INFERENCE] Each component owns one bit in two flag groups of the record
 * (0x10/0x20/0x40 and 0x02/0x04/0x08); a nonzero `enabled` clears both bits,
 * zero sets them. Records without a bound display object are left untouched. */
static unsigned component_mask_high(int kind)
{
    unsigned mask = 0;
    switch (kind) {
    case 0: mask = 0x10; break;
    case 1: mask = 0x20; break;
    case 2: mask = 0x40; break;
    }
    return mask;
}

static unsigned component_mask_low(int kind)
{
    unsigned mask = 0;
    switch (kind) {
    case 0: mask = 0x2; break;
    case 1: mask = 0x4; break;
    case 2: mask = 0x8; break;
    }
    return mask;
}

static void apply_mask(struct W11jListRecord *record, unsigned mask, int enabled)
{
    if (enabled)
        record->flags &= ~mask;
    else
        record->flags |= mask;
}

void func_001779ec(struct W11jItemController *views, int index, int kind, int enabled)
{
    struct W11jListRecord *record = &views->records[index];
    if (record->object == 0)
        return;
    apply_mask(record, component_mask_high(kind), enabled);
    apply_mask(&views->records[index], component_mask_low(kind), enabled);
}
