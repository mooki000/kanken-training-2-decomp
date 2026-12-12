#include "game/date_time.h"
#include "game/notification.h"
#include "game/object_pool.h"

/* [INFERENCE] Pack today's date as YYYYMMDD from a single clock sample.
 * The helper boundary is inferred; the calendar stores a day number, not
 * this packed value. */
static int current_date_packed(void)
{
    struct DateTime current = func_001910d4();
    int year = func_0019107c(&current);
    int month = func_00191024(&current);
    return year * 10000 + month * 100 + func_00190fcc(&current);
}

/* [INFERENCE] UserSave_FindCalendarDay: find or claim today's index in the
 * working profile's study calendar. */
int func_001699b8(void)
{
    int oldest_idx = 0;
    int i;
    int today;
    int oldest_day;

    if (bss_00280af0.payload.storage.fields.history_enabled <= 0) {
        /* Slot selection only caches this index. If a marker runs in this
         * state, it still marks days[0], whatever its key. */
        return 0;
    } else {
        int packed = current_date_packed();
        int year = (packed / 10000) % 10000;
        int month = (packed / 100) % 100;
        int day = packed % 100;
        today = func_00183070(year, month, day);
    }

    for (i = 0; i < 180; ++i) {
        if (bss_00280af0.payload.storage.fields.days[i].day == today)
            return i;
    }
    /* ORIGINAL BUG: both claim paths change only the key. Evicting a marked
     * day makes its flags readable for the new date via func_001dc100; the
     * five markers only OR in bits. A zero-key slot likewise carries over
     * any flags it already has. */
    for (i = 0; i < 180; ++i) {
        if (bss_00280af0.payload.storage.fields.days[i].day == 0) {
            bss_00280af0.payload.storage.fields.days[i].day = today;
            return i;
        }
    }
    oldest_day = 999999999;
    for (i = 0; i < 180; ++i) {
        if (bss_00280af0.payload.storage.fields.days[i].day < oldest_day) {
            oldest_idx = i;
            oldest_day = bss_00280af0.payload.storage.fields.days[i].day;
        }
    }
    bss_00280af0.payload.storage.fields.days[oldest_idx].day = today;
    return oldest_idx;
}
