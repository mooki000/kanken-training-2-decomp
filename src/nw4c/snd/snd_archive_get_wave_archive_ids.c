#include "game/archive.h"
#include "game/sound_format.h"

/* ARMCC extension (docs/rulings/2026-10-17-armcc-extensions.md): __forceinline. */
static __forceinline const struct ArchiveIdList *get_group_wave_archives(
    const struct SoundRangeRecord *range)
{
    /* ORIGINAL BUG: range (from func_00182760) and detail (when range->type != 0x2205)
     * are dereferenced without null checks. */
    const struct SoundType1Details *detail = (range->type != 0x2205)
        ? 0
        : (const struct SoundType1Details *)((const unsigned char *)range + range->detail_offset);
    return (const struct ArchiveIdList *)((const unsigned char *)detail + detail->indices_offset);
}

const struct ArchiveIdList *func_00140ecc(const struct ArchiveIndex *index,
                                          unsigned resource_id)
{
    switch (resource_id >> 24) {
    case 1: {
        const struct SoundRecord *record = func_0018341c(
            (const struct SoundArchiveInfo *)index->table, resource_id);
        if (func_001833ec(record) == 3) {
            unsigned i = 0;
            goto check_group;
            do {
                /* ORIGINAL BUG: func_00182760 return value is dereferenced without a null check. */
                const struct SoundRangeRecord *range = func_00182760(
                    (const struct SoundArchiveInfo *)index->table, i | 0x02000000);
                if (range->first_id <= resource_id && resource_id <= range->last_id)
                    return get_group_wave_archives(range);
                ++i;
            check_group:
                ;
            } while (i < func_0014417c((const struct SoundArchiveInfo *)index->table)->count);
        }
        return 0;
    }
    case 2: {
        const struct SoundRangeRecord *range = func_00182760(
            (const struct SoundArchiveInfo *)index->table, resource_id);
        return get_group_wave_archives(range);
    }
    case 3: {
        const struct SoundBankArchiveInfo *bank = func_001409cc(
            (const struct SoundArchiveInfo *)index->table, resource_id);
        /* ORIGINAL BUG: func_001409cc return value is dereferenced without a null check. */
        return (const struct ArchiveIdList *)((const unsigned char *)bank + bank->wave_archive_ids.offset);
    }
    default:
        return 0;
    }
}
