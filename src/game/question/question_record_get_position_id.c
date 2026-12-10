#include "game/selection.h"

/* QuestionRecord_GetPositionId (config/names.json): packs record `index`'s bytes +0x20
 * (exam set), +0x21 (section, 1-based) and +0x22 (number, 1-based) as
 * number-1 | (section-1) << 6 | set << 11, or 0xffff when no record table is bound. */
unsigned func_001e3420(const struct RecordSet *set, int index)
{
    const struct GlyphRecord *record;
    unsigned section, number;

    if (set->records == 0)
        return 0xffff;
    record = &set->records[index];
    /* Output-shaping: the named unsigned locals before the OR set the register allocation;
     * one combined expression mismatches at +0x18. */
    section = (record->reserved1e[3] - 1) & 0x1f;
    number = (record->reserved1e[4] - 1) & 0x3f;
    return number | (section << 6) | ((record->reserved1e[2] & 0x1f) << 11);
}
